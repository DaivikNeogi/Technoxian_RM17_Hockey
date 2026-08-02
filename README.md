# 🏆 Technoxian Zonals 2026 — RoboManipal (RM17)

Hardware (CAD designs, Schematics), software/code, and comprehensive DFM (Design for Manufacturing), Electronics, and Firmware documentation for **RoboManipal's** bot lineup at **Technoxian Zonals 2026**.

---

## 📌 Executive Summary & Abstract

This repository documents the mechanical design choices, manufacturing trade-offs, electronics integration, firmware control, and competition reviews of **RoboManipal (RM17)** for the **Robo Hockey** event at **Technoxian Zonals 2026**.

The document highlights critical post-competition **DFM (Design for Manufacturing)** and **Electronics / Control System** feedback across the 3 Hockey Bots (Shooter, Midfielder, and Goalkeeper).

---

## 🏒 1. Mechanical & DFM Review

### 🔑 Critical DFM Takeaways
> [!IMPORTANT]
> 1. **No Castor Wheels**: Castor wheels are unsuitable for Robo Hockey arenas due to unpredictable surface dynamics and traction loss. All wheels must be directly driven or chain-driven.
> 2. **Minimize Welding**: Welding should be minimized for structural frames because heat distortion leads to inconsistent 90-degree angles.
> 3. **Testing Window**: A minimum of **10 days** of dedicated testing and control practice is required prior to competition.
> 4. **Cross-Department Discourse**: Tighter communication is required between Mechanical (DFM) and Electronics regarding mounting requirements, clearance, and electronics box design.

---

### 🤖 Bot 1: Two-Motor Shooting Mechanism Bot

![Two-Motor Shooting Mechanism Bot](assets/images/image1.png)

#### 🟢 Positives
- **Puck Control**: Main front plate features a center bend (V-shape design) that naturally captures and stabilizes the puck during motion.
- **Accessibility & Aesthetics**: Aesthetically superior design with excellent accessibility to internal cavities and drive motors.
- **Motor Setup**: Powered by **two 24V DC geared motors** for differential drive movement and **one 12V DC high-torque motor** for the active shooting mechanism.

#### 🔴 Negatives & Limitations
- **Shooting Mechanism**: The custom shooting mechanism added mechanical complexity without practical gain. Arena surface friction, puck weight, and grip constraints rendered active shooting ineffective during gameplay.
- **Stabilization**: Used passive castor wheels for stabilization, causing maneuverability issues.

---

### 🏎️ Bot 2: Chain-Driven Midfielder

![Chain-Driven Midfielder](assets/images/image2.png)

#### 🟢 Positives
- **Speed & Handling**: Chain drive provided exceptional speed, acceleration, and crisp handling on the arena floor.
- **Weight Optimization**: Lightest hockey bot in the team's fleet.
- **Motor Setup**: Driven by **two 12V DC geared motors** coupled to the wheels via chain transmission.

#### 🔴 Negatives & Limitations
- **Chain Slippage**: Lack of an active chain tensioning mechanism led to repeated chain disengagement from sprockets under high torque.
- **Assembly Friction**: Tight internal packaging made assembly and disassembly difficult.

> [!TIP]
> **Key Recommendation**: Any future chain-driven system must use commercial off-the-shelf (COTS) precision sprockets rather than in-house fabricated sprockets.

---

### 🛡️ Bot 3: 4-Motor Goalkeeper

![4-Motor Goalkeeper](assets/images/image3.png)

#### 🟢 Positives
- **Reliability & Power**: The undisputed MVP of the hockey fleet. Powered by a direct 4-motor drive system utilizing **four 24V DC geared motors**.
- **Material Efficiency**: Fabricated using **2.0 mm sheet metal** (vs. 2.5 mm steel on other bots), optimizing structural strength while keeping weight down.
- **Match Impact**: Single-handedly carried defensive play throughout the tournament.

#### 🔴 Negatives & Limitations
- **Mounting Design**: Motors were mounted directly onto the internal cavity walls rather than the baseplate or outer frame, making motor replacement and maintenance labor-intensive.

---

## ⚡ 2. Electronics, Power & Firmware Takeaways

### 🔌 Wiring & Harnessing (Wire Flexibility)
- **Problem**: Standard insulated copper wire was used for power routing. The stiff wires resisted bending inside tight cavities, placing mechanical stress on internal components, preventing electronics boxes from closing flush, and causing connections to work loose under competition vibration.
- **Solution & Future Guideline**: All high-current power distribution lines **must use highly flexible silicone-insulated stranded wire** instead of stiff copper wire to ensure tight radius routing and strain-free connections.

---

### ⚡ Motor Driver (MDD10A) & 24V PWM Tuning
- **Problem**: Firmware featured a remote **"Boost Mode"**, boosting motor PWM duty cycle from the normal **43% "walk mode"** to **100% duty cycle**. While functional at 12V, switching to a **24V battery supply** caused back-EMF spikes and excessive heat, blowing out 2 **MDD10A motor driver boards** (specifically destroying the onboard voltage regulator IC in the center of the board).
- **Solution**:
  - Capped Boost Mode PWM duty cycle to **55% – 75%** max when running on 24V.
  - Reduced PWM switching frequency from **16 kHz down to 8 kHz**.
  - *Result*: The motor drivers operated stably at 24V without thermal overload or regulator failure.

---

### ⚙️ Comprehensive Motor Specifications & Fleet Configuration

#### 🤖 Fleet Motor Allocation
- **Bot 1 (Shooter Bot)**: **2x 24V DC Geared Motors** (Drive) + **1x 12V DC High-Torque Motor** (Shooting Mechanism).
- **Bot 2 (Chain-Drive Midfielder)**: **2x 12V DC Geared Motors** (Chain Drive).
- **Bot 3 (Goalkeeper Bot)**: **4x 24V DC Geared Motors** (Direct 4WD).

#### 📊 Fleet Motor Specifications

| Robot / System | Drive Motors Config | Nominal Drive Voltage | Auxiliary Actuator Motors | Operating Power Rail | Motor Driver Board |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Bot 1: Shooter Bot** | 2x DC Geared Motors | **24V DC** | 1x 12V DC High-Torque Shooter Motor | 24V Main Rail | Cytron MDD10A (Dual Channel) |
| **Bot 2: Chain-Drive Midfielder** | 2x DC Geared Motors | **12V DC** | None | 12V / 24V Rail (Tuned Duty Cycle) | SmartElex 15D / Cytron MDD10A |
| **Bot 3: 4-Wheel Goalkeeper** | 4x DC Geared Motors | **24V DC** | None | 24V Main Rail | Cytron MDD10A (2x Channels Parallel) |

#### ⚡ Motor Operating Parameters & Control Limits

| Specification / Parameter | 24V Drive Motors (Goalkeeper & Shooter Bot) | 12V Drive Motors (Chain-Drive Midfielder) | 12V High-Torque Shooter Motor (Shooter Bot) |
| :--- | :--- | :--- | :--- |
| **Nominal Voltage Rating** | 24V DC nominal | 12V DC nominal | 12V DC nominal |
| **System Power Rail** | 24V DC Main LiPo/Li-ion Pack | 12V Supply / 24V Rail (Duty-Capped) | 24V DC Main Rail (Firmware Duty-Capped) |
| **Motor Driver Board** | Cytron MDD10A / SmartElex 15D | SmartElex 15D / Cytron MDD10A | Cytron MDD10A (Channel 2) |
| **PWM Switching Frequency** | **8 kHz** (Suppresses back-EMF spikes) | **8 kHz** | **8 kHz** |
| **Cruising / Walk Mode PWM** | **43% – 55% PWM** (`baseSpeed` = 90–140 / 255) | **50% – 60% PWM** | N/A |
| **Boost / Peak Duty Cycle** | **55% – 75% Max PWM** (`max_pwm` = 190 / 255 @ 24V) | **100% PWM** (@ 12V nominal) | **50% Max PWM** (Limits effective RMS voltage to ~12V) |
| **ESP32 Firmware Control Pins**| `D5`/`D4` (Right), `D16`/`D17` (Left) [2-Motor] <br> `D5`/`D16`/`D18`/`D17` (Right), `D33`/`D26`/`D32`/`D25` (Left) [4-Motor] | `D5`/`D4` (Right), `D16`/`D17` (Left) | `D25` (`SHOOT_DIR`), `D26` (`SHOOT_PWM`), `D27` (`LIMIT_SW`) |

---


### 🎮 Wireless Controller (Xbox + ESP Microcontroller) Conflict
- **Problem**: Each bot used an onboard **ESP controller** paired with an **Xbox Wireless Controller**. During competition setup, powering on multiple bots simultaneously caused signal cross-talk, where Xbox controllers would inadvertently pair with the wrong bot. The team had to physically distance all other bots far away whenever connecting a controller.
- **Future Action Item**: Implement explicit MAC address binding / unique device ID pairing routines in firmware so each ESP controller strictly accepts input from its dedicated Xbox controller.

---

### 📱 Universal Mobile-Bridge Control Architecture (Zebronics + Phone App + ESP32)
- **Custom System Innovation**: Developed a custom controller pipeline compatible across any of the three hockey bots.
- **Pipeline Architecture**:
  1. A wired **Zebronics USB Gamepad** is connected directly to a smartphone via a **USB-C to USB-C cable**.
  2. A custom-built mobile application reads the gamepad's HID input signals on the smartphone.
  3. The mobile app formats and wirelessly transmits controller commands to the onboard **ESP32**, which drives the motor logic.
- **Advantage**: Served as a versatile, plug-and-play fallback control mechanism, bypassing direct controller-to-ESP Bluetooth pairing issues across all robots.

### 📐 General Electronics Schematic & 24V/12V Shooting Motor Duty Cycle Control

![General Schematic for Shooting Mechanism & Chain Drive Bot](assets/images/schematic.png)

#### 🔌 Circuit & Pinout Architecture
The schematic above outlines the general electronic setup for both the **Shooting Mechanism Bot** and the **Chain Drive Midfielder Bot**:
- **Microcontroller**: ESP32 DevKit powered via an onboard DC-DC Buck Converter stepping main battery power (`PWR`) down to +5V (`Vin`).
  - **Drive Motor Controls**: Pins `D32` (`RIGHT_DIR`), `D33` (`RIGHT_PWM`), `GPIO17` (`LEFT_DIR`), `GPIO16` (`LEFT_PWM`) connected to an MDD10A dual-channel motor driver.
  - **Shooter Controls**: Pins `D25` (`SHOOT_DIR`) and `D26` (`SHOOT_PWM`) connected to a second MDD10A motor driver channel.
  - **Limit Switch**: Pin `D27` (`LIMIT_SW`) pulled up to 3.3V via resistor `R2` for mechanical homing / end-stop detection.
- **Power Subsystem**: Features main battery input (`PWR`), safety fuse, master kill switch, LED power indicator, and buck converter.

#### ⚠️ 24V Supply vs 12V Shooting Motor Duty Cycle Limiting
- **Operating Voltage Mismatch**: The main robot power rail (`PWR`) ran at **24V** to deliver high speed and torque to the drive motors. However, the DC motor chosen for the shooting mechanism was rated for **12V nominal**.
- **PWM Duty Cycle Cap (50%)**: Connecting a 12V motor directly to a 24V rail risks coil overheating and insulation failure. To safely power the motor directly from the 24V line without an additional heavy buck regulator, the team planned to **limit the shooting motor's PWM duty cycle to 50% max** in firmware, delivering an effective 12V equivalent across the motor terminals.

---

## 💻 3. Firmware Architecture & Debugging Notes

The source code for all robots is organized under the [`firmware/`](firmware/) directory:

```
firmware/
├── 2wheel_noShoot_controlNormal_pwmFixed_12V/
│   └── 2wheel_noShoot_controlNormal_pwmFixed_12V.ino   # Deployed on BOTH 2-wheel bots (Shooter & Midfielder)
├── technoxian_4wheel_boost75cap_LRokay_controlNormal/
│   └── technoxian_4wheel_boost75cap_LRokay_controlNormal.ino # Deployed on 4-Motor Goalkeeper Bot
└── zebronics_esp32_receiver/
    └── zebronics_esp32_receiver.ino                     # Universal Zebronics Phone-Relay ESP32 Receiver
```

### 📦 Code Allocation Note
- **`2wheel_noShoot_controlNormal_pwmFixed_12V`**: This codebase was implemented on **two bots**: the Shooting Mechanism bot and the Chain Drive Midfielder bot. Because the custom shooting mechanism couldn't be wired up on time for the competition, its dedicated shooting code was abandoned, and this reliable 2-wheel differential drive firmware was loaded onto both bots.

---

### ⚠️ Critical Troubleshooting Lessons for Future Generations

> [!WARNING]
> **Joystick Axis Swap Gotcha (`xAxis` vs `yAxis`)**:
> If moving the joystick forward or backward causes the bot to turn left or right (or vice versa), **do not tear apart the wiring or motor connections!** Check the `xAxis` and `yAxis` variable assignments in the `processGamepad()` / `processControlState()` function. Significant time was lost during testing trying to diagnose motion bugs before discovering it was a simple 1-line axis swap in the code.

> [!CAUTION]
> **GPIO Pin Configuration Trap**:
> Almost **2 full days** were spent during competition prep trying to figure out why motors were not responding, only to discover that the GPIO pins were not configured correctly in code. **Always verify pin definitions, `pinMode()` calls, and ESP32 pin multiplexing before concluding there is a hardware or logic defect.**

---

## 📐 4. CAD Models & STEP Files

All 3D CAD assemblies are arranged in the [`cad/`](cad/) directory. A detailed description and CAD software import instructions are provided in [`cad/README.md`](cad/README.md):

- **[`3.0.step`](cad/3.0.step)** — 3D STEP CAD assembly for the 2-Motor Shooting Mechanism Bot (Assembly v3.0).
- **[`CHASSIS2.step`](cad/CHASSIS2.step)** — 3D STEP CAD assembly for Chassis Version 2 (frame geometry & mounting layout).
- **[`Striker(Chain drive)_hmmm.step`](cad/Striker(Chain drive)_hmmm.step)** — 3D STEP CAD assembly for the Lightweight Chain-Driven Midfielder / Striker Bot.

---

## 📊 Summary of Robot Fleet & Technical Evaluation

| Bot / System | Drive System | Frame Material | Mechanical / DFM Takeaway | Electronics / Firmware Lesson |
| :--- | :--- | :--- | :--- | :--- |
| **Shooter Hockey Bot** | 2x 24V Drive Motors + 1x 12V High-Torque Shooter Motor | Bent Sheet Metal | V-Shape puck capture; remove castor wheels & shooter | 24V main rail with 50% PWM cap for 12V shooter motor; flexible silicone wiring |
| **Midfielder Hockey Bot** | 2x 12V Drive Motors (Chain Drive) | Lightweight Sheet Metal | Highest speed & agility; needs COTS sprockets & chain tensioner | 12V motor setup; limit Boost PWM to prevent overheating |
| **Goalkeeper Hockey Bot** | 4x 24V Drive Motors (Direct 4WD) | 2.0 mm Sheet Metal | Maximum reliability & torque; mount motors to base frame | 4-motor 24V drive; limit Boost PWM to 55-75% @ 8kHz; hardcoded ESP-Xbox MAC binding |

---

## 📄 License & Organization

Maintained by **RoboManipal (RM17)**.  
Licensed under the [MIT License](LICENSE).

