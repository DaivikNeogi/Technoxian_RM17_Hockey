// Zebro car receiver — phone-relay architecture.
// Reads gamepad state relayed over classic Bluetooth SPP from the
// ZebroBTBridge Android app (which reads the wired Zebronics Max Fury
// via USB-OTG on the phone — the ESP32 has no USB host, so it cannot
// read the wired controller directly. This is why the phone sits in the middle).
//
// Control math (deadzone, speed ramp, differential mix, turn sensitivity,
// PWM setup, e-stop) ported unchanged in *behavior* from the user's
// Bluepad32-based direct-controller firmware. Only the input source changed.
//
// DO NOT run this alongside Bluepad32 firmware on the same board/image —
// they use conflicting Bluetooth stacks (classic SPP vs Bluepad32's BLE/HID).
//
// IMPORTANT: keep GPIO1 (TX0) / GPIO3 (RX0) untouched — reserved for USB/serial
// debug. Motor pins below (33,32,26,25) are already safe, matches prior fix.

#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

// —————— PIN DEFINITIONS (unchanged from user's firmware) ——————
// NOTE: Verify GPIO pin configurations here! Spent ~2 days debugging before realizing GPIO pins weren't configured correctly.
int rmdpwm = 33;   // Right motor PWM
int rmddir = 32;   // Right motor DIR
int lmdpwm = 26;   // Left  motor PWM
int lmddir = 25;   // Left  motor DIR

// —————— PWM CONFIG ——————
int freq     = 16000;
int res      = 8;
int channelR = 0;
int channelL = 1;
int max_pwm  = 255;

// —————— SPEED CONTROL ——————
int maxSpeed         = 255;
int baseSpeed        = 90;
int currentSpeed     = baseSpeed;
int speedChangeRate  = 6;
int joystickDeadzone = 17;   // rescaled from original 70 (was tuned for -512..512 range,
                              // frame now sends -128..127, so 70 * (127/512) ≈ 17.
                              // Re-tune empirically once sticks are confirmed working.
float turnSensitivity = 0.55;

// —————— WIRE PROTOCOL ——————
const uint8_t SYNC_BYTE = 0xAA;
const size_t FRAME_LEN = 9;
uint8_t frame[FRAME_LEN];
size_t frameIdx = 0;
bool syncing = true;

int8_t rawLX = 0, rawLY = 0, rawRX = 0, rawRY = 0;
uint8_t rawLT = 0, rawRT = 0; // analog triggers, 0..255
uint8_t buttons = 0;

// bit positions - must match Android app's buttonMask layout
#define BTN_L1 0
#define BTN_R1 1
#define BTN_A  2
#define BTN_B  3
#define BTN_X  4
#define BTN_Y  5

bool btnBit(uint8_t mask, int bit) { return (mask & (1 << bit)) != 0; }

void setMotorSpeeds(int leftSpeed, int rightSpeed);

// —————— MOTOR CONTROL (ported unchanged from user's firmware) ——————
void setMotorSpeeds(int leftSpeed, int rightSpeed) {
    leftSpeed = constrain(leftSpeed, -max_pwm, max_pwm);
    rightSpeed = constrain(rightSpeed, -max_pwm, max_pwm);

    int pwmR = map(abs(rightSpeed), 0, 255, 0, 255);
    int pwmL = map(abs(leftSpeed), 0, 255, 0, 255);

#if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcWrite(lmdpwm, (leftSpeed == 0) ? 0 : pwmL);
    ledcWrite(rmdpwm, (rightSpeed == 0) ? 0 : pwmR);
#else
    ledcWrite(channelL, (leftSpeed == 0) ? 0 : pwmL);
    ledcWrite(channelR, (rightSpeed == 0) ? 0 : pwmR);
#endif

    digitalWrite(lmddir, leftSpeed >= 0 ? LOW : HIGH);
    digitalWrite(rmddir, rightSpeed >= 0 ? LOW : HIGH);

    Serial.printf("Left: %d, Right: %d\n", leftSpeed, rightSpeed);
}

// —————— CONTROL LOGIC (ported from processGamepad, same math + naming) ——————
void processControlState() {
    // NOTE (xAxis/yAxis): If bot moves left/right when pushing joystick forward/back (or vice versa), check these two lines first!
    // NOTE ON NAMING: preserved from original code even though it reads oddly -
    // "xAxis" is actually driven by the LY value (left stick Y / forward-back),
    // "yAxis" is actually driven by RX (right stick X / turning).
    float xAxis = (float)rawLY;
    float yAxis = (float)rawRX;

    int accel = map(rawRT, 0, 255, 0, 1023); // rescaled to preserve original thresholds
    int brake = map(rawLT, 0, 255, 0, 1023);

    bool ccwpturn = btnBit(buttons, BTN_X);
    bool cwpturn  = btnBit(buttons, BTN_B);
    // bool fakeShot = btnBit(buttons, BTN_Y); // unused, matches original (commented out)

    if (brake > 150) {
        accel = 0;
        Serial.printf("Brakes activated  brake : %d      accel : %d   ", brake, accel);
    }

    // Emergency stop: L1 + R1
    if (btnBit(buttons, BTN_L1) && btnBit(buttons, BTN_R1)) {
        setMotorSpeeds(0, 0);
        Serial.println("EMERGENCY STOP ACTIVATED");
        return;
    }

    if (ccwpturn) {
        int target = min(int(maxSpeed), currentSpeed + speedChangeRate);
        currentSpeed += (currentSpeed < target) ? speedChangeRate : -speedChangeRate;
        setMotorSpeeds(currentSpeed, -currentSpeed);
    } else if (cwpturn) {
        int target = min(int(maxSpeed), currentSpeed + speedChangeRate);
        currentSpeed += (currentSpeed < target) ? speedChangeRate : -speedChangeRate;
        setMotorSpeeds(-currentSpeed, currentSpeed);
    } else {
        if (abs(yAxis) < joystickDeadzone) yAxis = 0;
        if (abs(xAxis) < joystickDeadzone) xAxis = 0;

        // Normalized to -1.0..1.0 - divisor is 127 now (int8 range), was 512 originally.
        yAxis = yAxis / 127.0;
        xAxis = xAxis / 127.0;

        yAxis = constrain(yAxis, -1.0, 1.0);
        xAxis = constrain(xAxis, -1.0, 1.0);

        xAxis *= turnSensitivity;
        yAxis = -yAxis;

        if (accel > 50) {
            int tgt = map(accel, 0, 1023, baseSpeed, maxSpeed);
            currentSpeed = min(currentSpeed + speedChangeRate, tgt);
        } else if (brake > 50) {
            int brk = map(brake, 0, 1023, 0, baseSpeed);
            int tgt = max(baseSpeed - brk, 0);
            currentSpeed = max(int((currentSpeed - speedChangeRate) * 1.6), tgt);
        } else {
            if (currentSpeed < baseSpeed) currentSpeed = min(currentSpeed + speedChangeRate, baseSpeed);
            else if (currentSpeed > baseSpeed) currentSpeed = max(currentSpeed - speedChangeRate, baseSpeed);
        }

        float scale = (float)currentSpeed / (float)maxSpeed;
        int forward = (int)(yAxis * scale * maxSpeed);
        int turn = (int)(xAxis * scale * maxSpeed);

        int leftSp  = constrain(forward - turn, -max_pwm, max_pwm);
        int rightSp = constrain(forward + turn, -max_pwm, max_pwm);
        setMotorSpeeds(leftSp, rightSp * 0.955);
    }
}

void setup() {
    Serial.begin(115200);
    Serial.println("Zebro car - phone relay receiver starting");

    SerialBT.begin("ESP32_ZebroCar");
    Serial.println("BT receiver ready, waiting for pairing...");

#if ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcAttach(lmdpwm, freq, res);
    ledcAttach(rmdpwm, freq, res);
#else
    ledcSetup(channelL, freq, res);
    ledcSetup(channelR, freq, res);
    ledcAttachPin(lmdpwm, channelL);
    ledcAttachPin(rmdpwm, channelR);
#endif

    pinMode(lmddir, OUTPUT);
    pinMode(rmddir, OUTPUT);

    setMotorSpeeds(0, 0);
}

unsigned long lastFrameMs = 0;
const unsigned long LINK_TIMEOUT_MS = 500; // stop motors if no frame in this window

void loop() {
    while (SerialBT.available()) {
        uint8_t b = SerialBT.read();

        if (syncing) {
            if (b == SYNC_BYTE) {
                frame[0] = b;
                frameIdx = 1;
                syncing = false;
            }
            continue;
        }

        frame[frameIdx++] = b;

        if (frameIdx == FRAME_LEN) {
            uint8_t chk = 0;
            for (int i = 1; i <= 7; i++) chk ^= frame[i];

            Serial.print("RAW: ");
            for (int i = 0; i < FRAME_LEN; i++) {
                if (frame[i] < 0x10) Serial.print("0");
                Serial.print(frame[i], HEX);
                Serial.print(" ");
            }

            if (chk == frame[8]) {
                rawLX = (int8_t)frame[1];
                rawLY = (int8_t)frame[2];
                rawRX = (int8_t)frame[3];
                rawRY = (int8_t)frame[4];
                rawLT = frame[5];
                rawRT = frame[6];
                buttons = frame[7];

                Serial.printf("| OK LX:%d LY:%d RX:%d RY:%d LT:%u RT:%u BTN:",
                              rawLX, rawLY, rawRX, rawRY, rawLT, rawRT);
                for (int b2 = 5; b2 >= 0; b2--) Serial.print(btnBit(buttons, b2) ? "1" : "0");
                Serial.println();

                lastFrameMs = millis();
                processControlState();
            } else {
                Serial.print("| CHECKSUM FAIL expected:");
                Serial.print(chk, HEX);
                Serial.print(" got:");
                Serial.println(frame[8], HEX);
            }
            syncing = true;
            frameIdx = 0;
        }
    }

    // Link-loss safety: if no valid frame recently, stop motors rather than
    // continuing to drive on stale state.
    if (millis() - lastFrameMs > LINK_TIMEOUT_MS && lastFrameMs != 0) {
        setMotorSpeeds(0, 0);
    }
}
