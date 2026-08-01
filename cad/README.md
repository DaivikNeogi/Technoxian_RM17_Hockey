# 📐 CAD Models & STEP Files — RoboManipal (RM17)

This directory contains the 3D CAD models in **STEP (`.step`)** format for **RoboManipal's (RM17)** robot fleet developed for **Technoxian Zonals 2026 (Robo Hockey)**.

---

## 📂 Included STEP Files

| File Name | Robot / Assembly | Description | Size |
| :--- | :--- | :--- | :--- |
| **[`3.0.step`](3.0.step)** | **Shooter Bot Assembly v3.0** | Full 3D STEP assembly for the 2-motor Shooting Mechanism Bot, including front V-shape puck capture plate, internal cavity layout, and shooter mechanism mounting geometry. | ~0.9 MB |
| **[`CHASSIS2.step`](CHASSIS2.step)** | **Chassis v2 Assembly** | STEP model for Chassis Version 2, depicting structural sheet metal bends, baseplate mounting cutouts, and side wall mounting points. | ~8.6 MB |
| **[`Striker(Chain drive)_hmmm.step`](Striker(Chain drive)_hmmm.step)** | **Chain-Drive Midfielder / Striker Bot** | Complete 3D STEP assembly model for the lightweight chain-driven midfielder hockey bot, showing chain transmission, sprocket layout, and wheel positions. | ~9.1 MB |

---

## 🛠️ How to Open and View STEP Files

STEP (Standard for the Exchange of Product model data) is an ISO standard 3D CAD exchange format supported by all major CAD and 3D modeling software:

- **Autodesk Fusion 360**: `File -> Open...` or `Upload` into your project space.
- **SolidWorks**: `File -> Open` and select `STEP AP203/214 (*.step, *.stp)`.
- **FreeCAD (Open Source)**: `File -> Import...` and select the `.step` file.
- **Onshape (Browser-based)**: `Create -> Import files...` to upload and convert into Onshape document studio.
- **PTC Creo / Siemens NX / CATIA**: Standard `File -> Open / Import` supported.

---

## 💡 DFM & Mechanical Design Notes

> [!IMPORTANT]
> - **Sheet Metal Gauges**: The chassis designs utilize **2.0 mm to 2.5 mm** sheet metal. When fabricating from these STEP files, account for bend radius allowances and laser cutting kerf.
> - **Chain Drive Alignment**: For `Striker(Chain drive)_hmmm.step`, ensure proper center-to-center distance between sprockets and implement active chain tensioners to prevent chain slippage during sudden directional changes.
> - **Motor Clearances**: Verify mounting hole patterns before fabrication; prefer mounting drive motors directly onto the baseplate rather than cavity side walls for ease of replacement.
