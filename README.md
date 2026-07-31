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

#### 🔴 Negatives & Limitations
- **Shooting Mechanism**: The custom shooting mechanism added mechanical complexity without practical gain. Arena surface friction, puck weight, and grip constraints rendered active shooting ineffective during gameplay.
- **Stabilization**: Used passive castor wheels for stabilization, causing maneuverability issues.

---

### 🏎️ Bot 2: Chain-Driven Midfielder

![Chain-Driven Midfielder](assets/images/image2.png)

#### 🟢 Positives
- **Speed & Handling**: Chain drive provided exceptional speed, acceleration, and crisp handling on the arena floor.
- **Weight Optimization**: Lightest hockey bot in the team's fleet.

#### 🔴 Negatives & Limitations
- **Chain Slippage**: Lack of an active chain tensioning mechanism led to repeated chain disengagement from sprockets under high torque.
- **Assembly Friction**: Tight internal packaging made assembly and disassembly difficult.

> [!TIP]
> **Key Recommendation**: Any future chain-driven system must use commercial off-the-shelf (COTS) precision sprockets rather than in-house fabricated sprockets.

---

### 🛡️ Bot 3: 4-Motor Goalkeeper

![4-Motor Goalkeeper](assets/images/image3.png)

#### 🟢 Positives
- **Reliability & Power**: The undisputed MVP of the hockey fleet. Powered by a direct 4-motor drive system.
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

## 📊 Summary of Robot Fleet & Technical Evaluation

| Bot / System | Drive System | Frame Material | Mechanical / DFM Takeaway | Electronics / Firmware Lesson |
| :--- | :--- | :--- | :--- | :--- |
| **Shooter Hockey Bot** | 2-Motor + Shooting Mechanism | Bent Sheet Metal | V-Shape puck capture; remove castor wheels & shooter | Require flexible silicone wiring for tight enclosure spaces |
| **Midfielder Hockey Bot** | Chain Drive | Lightweight Sheet Metal | Highest speed & agility; needs COTS sprockets & chain tensioner | Limit Boost PWM to 55-75% @ 8kHz when operating at 24V |
| **Goalkeeper Hockey Bot** | 4-Motor Direct Drive | 2.0 mm Sheet Metal | Maximum reliability & torque; mount motors to base frame | Add hardcoded ESP-to-Xbox MAC binding; Universal Zebronics-Phone bridge supported |

---

## 📄 License & Organization

Maintained by **RoboManipal (RM17)**.  
Licensed under the [MIT License](LICENSE).
