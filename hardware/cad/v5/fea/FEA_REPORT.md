# SteerLink V5 — Structural FEA Report (Steering Mechanism & Chassis)

**Solver:** CalculiX (`ccx` 2.23) + Gmsh (5.0.0) quadratic 10-node tetrahedral (`C3D10`) 3D meshes  
**CAD Source:** `hardware/cad/v5/SteerLink_V5.FCStd`  
**Material:** **eSUN PLA Basic** (FDM 3D-printed)

---

## 1. Material Model — eSUN PLA Basic (Conservative FDM Design Allowables)

Based on the official **eSUN PLA Basic Technical Data Sheet (TDS)** (GB/T 1040 / GB/T 9341 / GB/T 1033):

| Property | Value Used in FEA | TDS Reference / Notes |
| :--- | :---: | :--- |
| Young's Modulus ($E$) | **2,800 MPa** | Conservative lower bound of Z-direction flexural modulus (2,832–3,775 MPa) |
| Poisson's Ratio ($\nu$) | **0.35** | Standard PLA |
| Density ($\rho$) | **1,240 kg/m³** | 1.24 g/cm³ |
| Conservative Yield / Failure Limit ($\sigma_{y,Z}$) | **28.0 MPa** | Worst-case Z-axis interlayer tensile strength (28.29–32.34 MPa) |
| In-Plane Yield / Failure Limit ($\sigma_{y,XY}$) | **60.0 MPa** | X–Y in-plane tensile strength (~64 MPa; conservative 60 MPa) |

> **Anisotropy Note:** All primary Safety Factors ($\text{FoS}_Z$) are computed conservatively against **28.0 MPa** (interlayer delamination limit), while in-plane Safety Factors ($\text{FoS}_{XY}$) are also reported against **60.0 MPa** for parts printed flat on the build plate.

---

## 2. Physical Load-Case Derivation

- **Vehicle Mass:** ~0.50 kg total (printed PLA chassis + 2×18650 cells + 2×TT motors + wheels + SG90 + L298N + ESP32/CAM/NRF24) → ~5.0 N total weight (~1.25 N static per front wheel).
- **Steering Linkage Load (SG90 Stall + Margin):**
  - SG90 nominal stall torque at 5 V: $T_{\text{stall}} = 1.8\text{ kg}\cdot\text{cm} \approx 176.6\text{ N}\cdot\text{mm}$.
  - Lever arm from SG90 spline (`X = 52.0 mm`) to tie-rod pin (`X = 67.37 mm`): $L = 15.37\text{ mm}$.
  - Nominal stall force: $F_{\text{nom}} = 176.6 / 15.37 = 11.5\text{ N}$.
  - **Tested FEA Load:** **18.0 N** (~1.56× SG90 stall torque, also covering MG90S upgrade / steering jam shock).
- **Front Wheel Impact / Bump Load:**
  - **Tested FEA Load:** **15.0 N** (~12× static single-wheel weight) applied at the outer wheel spindle (`Y = 53–57.4 mm`) vertically (+Z bump) and longitudinally (+X curb impact), as well as at the outer kingpin of the upper C-hub bridge and front chassis mount.

---

## 3. Summary of Verified FEA Results

All static studies passed global force equilibrium with **0.0% reaction force error** (`trust_status: trusted`).

| # | Part | Load Case | Mesh (`C3D10`) | Max von Mises (MPa) | Max Disp. (mm) | $\text{FoS}_Z$ (28 MPa) | $\text{FoS}_{XY}$ (60 MPa) | Status |
| :-: | :--- | :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| 1 | **`Servo_DragLink`** | 18 N lateral steering force at slot (1.56× SG90 stall) | 7,092 nodes / 3,706 els (1.2 mm) | **8.77** | 0.096 | **3.19×** | **6.84×** | PASS |
| 2 | **`Ackermann_TieRod`** | 18 N axial steering push/pull between knuckle pivots | 7,991 nodes / 4,216 els (1.5 mm) | **2.91** | 0.226 | **9.63×** | **20.6×** | PASS |
| 3 | **`Ackermann_TieRod`** | Linear Buckling (`*BUCKLE`) under 18 N axial compression | 7,991 nodes / 4,216 els (1.5 mm) | — | — | **$\lambda_{\text{cr}} = 3.98$** ($P_{\text{cr}} = 71.6\text{ N}$) | — | PASS |
| 4 | **`Knuckle_Left`** | 18 N steering arm torque (jammed wheel, kingpin fixed) | 15,631 nodes / 9,071 els (1.5 mm) | **7.60** | 0.068 | **3.68×** | **7.89×** | PASS |
| 5 | **`Knuckle_Left`** | 15 N vertical wheel bump (+Z at spindle tip) | 15,631 nodes / 9,071 els (1.5 mm) | **1.63** | 0.013 | **17.2×** | **36.8×** | PASS |
| 6 | **`Knuckle_Left`** | 15 N longitudinal curb impact (+X at spindle tip) | 15,631 nodes / 9,071 els (1.5 mm) | **1.45** | 0.020 | **19.4×** | **41.5×** | PASS |
| 7 | **`Front_Upper_CHub_Bridge`** | 15 N upward kingpin reaction (inner M3 holes fixed) | 31,333 nodes / 18,632 els (1.2 mm) | **6.05** | 0.055 | **4.63×** | **9.92×** | PASS |
| 8 | **`Chassis_Main`** | 15 N front-left kingpin bump (mid-chassis fixed) | 60,544 nodes / 30,259 els (3.5 mm) | **9.46** | 1.160 | **2.96×** | **6.34×** | PASS |

> `Knuckle_Right` is an exact mirror of `Knuckle_Left` (`volume = 4,925.19 mm³`, `mass = 6.11 g`), so its stress and safety factors are identical.

---

## 4. First-Principles Hand-Calculation Cross-Check

- **`Servo_DragLink`:** Cantilever $M = 18 \times 15.4 = 277.2\text{ N}\cdot\text{mm}$, $W = 4.0 \times 8.5^2 / 6 = 48.2\text{ mm}^3 \Rightarrow \sigma_{\text{nom}} = 5.75\text{ MPa}$; with slot-root $K_t \approx 1.5 \Rightarrow \sim 8.6\text{ MPa}$ (CalculiX: **8.77 MPa**).
- **`Ackermann_TieRod` Buckling:** Stepped mid-section ($h \approx 3.6\text{ mm}$, $b = 8.4\text{ mm}$), Euler cantilever bound $P_{\text{cr}} \approx 50\text{–}75\text{ N}$ (CalculiX: **71.6 N**, i.e., **6.2×** nominal SG90 stall force of 11.5 N).
- **`Knuckle_Left` Steering Arm:** $M = 18 \times 18.0 = 324\text{ N}\cdot\text{mm}$, $W = 6.0 \times 7.6^2 / 6 = 57.8\text{ mm}^3 \Rightarrow \sigma_{\text{nom}} = 5.6\text{ MPa}$; sharp 90° arm-to-kingpin root $K_t \approx 1.35 \Rightarrow \sim 7.6\text{ MPa}$ (CalculiX: **7.60 MPa**).
- **`Front_Upper_CHub_Bridge`:** $M = 15 \times 15.0 = 225\text{ N}\cdot\text{mm}$, $W = 16 \times 5.0^2 / 6 = 66.7\text{ mm}^3 \Rightarrow \sigma_{\text{nom}} = 3.37\text{ MPa}$; inner M3 hole $K_t \approx 1.8 \Rightarrow \sim 6.1\text{ MPa}$ (CalculiX: **6.05 MPa**).

---

## 5. Stress Contour Plots

### 5.1 `Servo_DragLink` — 18 N Steering Force (Peak: 8.77 MPa, FoS_Z: 3.19×)
![Servo DragLink FEA](renders/01_servo_draglink_static.png)

### 5.2 `Ackermann_TieRod` — Static Push/Pull (Peak: 2.91 MPa) & Buckling ($\lambda_{\text{cr}} = 3.98$)
![Ackermann TieRod Static FEA](renders/02_ackermann_tierod_static.png)
![Ackermann TieRod Buckling FEA](renders/03_ackermann_tierod_buckling.png)

### 5.3 `Knuckle_Left` — Steering Torque (7.60 MPa), Vertical Bump (1.63 MPa), Curb Impact (1.45 MPa)
![Knuckle Steering Torque FEA](renders/04_knuckle_steering_torque.png)
![Knuckle Vertical Bump FEA](renders/05_knuckle_vertical_bump.png)
![Knuckle Curb Impact FEA](renders/06_knuckle_curb_impact.png)

### 5.4 `Front_Upper_CHub_Bridge` — 15 N Upward Kingpin Reaction (Peak: 6.05 MPa, FoS_Z: 4.63×)
![Front Upper CHub Bridge FEA](renders/07_front_chub_bridge_static.png)

### 5.5 `Chassis_Main` — 15 N Front-Left Kingpin Bump (Peak: 9.46 MPa, FoS_Z: 2.96×)
![Chassis Main Front Impact FEA](renders/08_chassis_main_front_impact.png)

---

## 6. Key Findings & 3D-Printing Recommendations (eSUN PLA Basic)

1. **All steering components pass with high safety margins ($\text{FoS}_Z \ge 2.96\times$, $\text{FoS}_{XY} \ge 6.3\times$)** even under 1.56× SG90 stall torque and 12× static wheel impact. No structural geometry changes are required before printing.
2. **Highest-stress zones to watch during slicing:**
   - **`Chassis_Main` front neck (`X ≈ 42.4 mm`):** 9.46 MPa peak where the battery bay narrows into the servo/front bay. Print flat on XY with **4–5 perimeters (walls)** and **≥ 30% gyroid infill** so continuous XY perimeter lines carry the bending load ($\text{FoS}_{XY} = 6.34\times$).
   - **`Servo_DragLink` slot/hub transition (`X ≈ 63.4 mm`):** 8.77 MPa peak. Print flat on XY with **100% infill (or 4+ walls)** — at 0.98 g it uses almost no filament and maximizes stiffness/slot wear resistance.
   - **`Knuckle_Left` / `Knuckle_Right` arm-to-kingpin root (`X ≈ 78.5 mm`):** 7.60 MPa peak at the sharp 90° junction. Print with the kingpin bore vertical (Z-axis) and **4 walls + 40% infill** so steering-arm bending lies in the strong XY plane ($\text{FoS}_{XY} = 7.89\times$).
   - **`Ackermann_TieRod`:** Print flat on XY with **100% infill / 4 walls** for maximum buckling stiffness ($P_{\text{cr}} = 71.6\text{ N}$).
3. **Thermal caution:** eSUN PLA Basic has an HDT of ~50–60 °C; avoid leaving the car in direct summer sun or stalling the SG90 continuously for long periods.
