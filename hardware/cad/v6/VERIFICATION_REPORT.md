# SteerLink V6.6 — Unified Minimalist Cleanup & Engineering Verification Report

**Status:** **100% PASS (4 / 4 Automated Test Suites — Zero Interference, Zero Supports, Zero Floating Islands)**  
**Build Target:** `hardware/cad/v6/` (`hardware/cad/v5/` verified 100% untouched via SHA-256 checksum & `git diff`)  
**Printer Profile:** 0.4 mm nozzle, 0.2 mm layer height, 4 walls, Arachne perimeter generator, PLA/PLA+, **0 supports** (`OrcaSlicer 2.5.4`)  
**Total Printed Car:** **12 pieces** (`10` unique flat-bed STLs) — **`122.1 g` PLA total** (`108.8 g` unique + 2nd wheel & sleeve cap), down **-23.9 g (-16.4%) vs V6.5** and **-60.1 g (-33.0%) vs V6.4**.

---

## 1. Unified V6.6 Cleanup & Weight Reduction Summary

| Revision | Printed Pieces | Unique STLs | Complete Car PLA | Total Screws (M3/M4/SG90) | Key Architecture |
|---|---:|---:|---:|---:|---|
| **V6.4** | 18 pcs | 12 STLs | 182.2 g | 37 | Heavy cam box, bolt-on underside clips, TT saddle covers, 6-pillar front |
| **V6.5** | 14 pcs | 11 STLs | 146.0 g | 31 | Open ESP32-CAM cradle, solid pillars, flush zip-tie slots, 11 mm TT straps |
| **V6.6 (Final)** | **12 pcs** | **10 STLs** | **122.1 g** | **23** *(+ 4 TT zip/M3 holes)* | **Sleek 2-pivot low-profile front, classic 2-sided TT tabs, flat 18650 bay, clean 2-point L298N, closed Ø6.6 mm SMA** |

### All 5 V6.6 Design Objectives Verified
1. **Sleek Low-Profile 2-Pivot Front Steering (No 6-Pillar Scaffolding):**
   - Deleted both tall tie-rod riser stilts (knuckle height halved `38.4 mm → 19.6 mm`) and deleted both standalone inner bridge columns.
   - `Chassis_Main` integrates 2 stationary `Ø6.4 mm` kingpin journal sleeves (`Z = 19.6..31.2`, 4-perimeter wall) clamped by a single flush **`M3×20`** DIN 965 CSK bolt each into bottom M3 hex pockets; `Front_Upper_CHub_Bridge` keys forward into the lower rear saddle of `ESP32CAM_Cradle` (`Z = 31.2..35.0`, strictly below all ESP32-CAM pins `Z ≥ 41.64`) with a sleek `3.6 mm` top T-stiffening spine (`Z = 35.0..38.6`, 0% overhangs).
   - SG90/MG90S servo pocket sunk `-2.65 mm` down to `Z = 16.60` (`1.60 mm` solid floor above `Z = 15.0`); `Ackermann_TieRod` runs low & flat at `Z = 39.80..42.80` (`+2.35 mm` below `Servo_Horn_Cap` `Z = 45.15..48.15`, zero clipping across all 37 poses).
   - `Servo_DragLink` (`Z = 48.55..51.55`) sits flush with the `51.4 mm` front tires; horn pivot `M3×10` CSK goes **upward** from flush `Z = 45.15` (zero underside protrusion; nut sits on top of DragLink).
2. **Classic Slim 2-Sided Rear TT-Motor Vertical Tabs:**
   - Deleted both top motor saddle straps (`TT_Motor_Strap.stl`) and bulky inner shaft caps.
   - Integrated 2 slim `9.0 × 3.5 mm` vertical tabs per TT motor at `X = -55.0` with `Ø3.4 mm` teardrop holes (`Z = 23.91, 40.91`), recessed inner M3 hex nut pockets (works cleanly with **zip-ties OR M3×25/30 bolts**), and a slim `6.0 × 2.6 mm` locating tongue for the side nub (`X = -64.5`). Wheel shaft, inner shaft, top, front, and rear remain **100% OPEN** (`2.30 mm` clear of rear tires; `6.99 mm` / `2.90 mm` clear of ESP32 / L298N even with M3×30 bolts).
3. **Zero Unnecessary Bumps/Bosses:**
   - 18650 battery bay sits **100% flat on `Z = 19.0`** (`0.000 mm³` raised bosses, flush underside zip-tie slots).
   - LM2596S keeps **ONLY its 2 real M3 screw standoffs** (`0` dummy pegs).
4. **Clean 2-Point `L298N_Mini` Mount:**
   - Replaced cluttered pegs with **1 solid `M3×10` self-tap pillar** at `(-48.0, -11.5)` (`3.79 mm` clear of the adjacent ESP32 pillar) + **1 simple opposite-corner anti-rotation bump** at `(-66.0, -31.4)`.
5. **Closed Circular nRF24 SMA Bulkhead (`Ø6.6 mm`):**
   - Replaced open U-slot with a closed `Ø6.6 mm` teardrop through-hole in a `2.4 mm` wall (`100%` solid top bridge) so tightening the SMA washer & hex nut locks the nRF24L01+PA+LNA rock-solid; removed the front adapter cross-wall so the YL-105 + nRF24 slides horizontally forward into the SMA hole with `0.000 mm³` obstruction.

### Autonomous Issues Caught & Fixed During V6.6 Verification Loop
1. **2-Pivot Bridge 3G FEA Stiffness (`test_02`):** Initial flat `3.8 mm` 2-pivot `Front_Upper_CHub_Bridge` deflected `2.055 mm` (`FoS = 1.21×`) under 3G bump load. Adding a sleek `3.6 mm` top T-section stiffening spine (`Z = 35.0..38.6`) + small in-plane corner gussets (`+1.76 g` PLA, 0.0% overhangs) cut deflection **4.3×** to **`0.479 mm`** and raised `FoS(p99.5 / Z20)` to **`3.11×`**.
2. **CalculiX `.frd` Append Bug (`test_02`):** Discovered `ccx` appends to pre-existing `.frd` files when reusing case names; added explicit per-case pre-clean in `test_02_torque_and_fea.py` so every FEA parse reflects strictly the fresh current geometry.
3. **YL-105 Guide Rail Non-Manifold Corner Edge (`test_03`):** `trimesh` caught 1 non-manifold corner-kissing edge at `X = -20.0, Y = 41.8` where the YL-105 outer rail and rear stop met edge-to-edge. Extending the outer rail `2.0 mm` into `X = -22.0` made `Chassis_Main.stl` **100% watertight (`wt=True`)**.

---

## 2. Final Strict Screw BOM Table (ZERO M2 Screws, ZERO M4 Needed!)

Every machine screw is strictly from the user's **DIN 965 90° countersunk (flat-head)** `M3` inventory (`≤ 20 mm` overall length including head) + factory SG90/MG90S bag screws. The sole exception is the 4 horizontal TT-motor mounting holes, which accept standard **zip-ties OR M3×25/30 bolts**.

| # | Joint / Component | Qty | Fastener Spec | Retention / Mate | Min Thread Bite |
|---:|---|---:|---|---|---:|
| 1 | Front Kingpins (2-pivot C-hub) | **2** | `M3×20` DIN 965 CSK | M3 Hex nut (recessed deck bottom) | `2.6 mm` |
| 2 | Front Custom Wheel Axles (L/R) | **2** | `M3×20` DIN 965 CSK | M3 Hex nut (knuckle top-drop pocket) | `2.5 mm` |
| 3 | `Ackermann_TieRod` ↔ Low Knuckle Arms | **2** | `M3×15` DIN 965 CSK | Self-tap `Ø2.75 mm` solid PLA boss | `11.7 mm` |
| 4 | `Servo_DragLink` ↔ `Ackermann_TieRod` | **1** | `M3×15` DIN 965 CSK | M3 Hex nut (under TieRod) | `3.2 mm` |
| 5 | `Servo_DragLink` ↔ `Servo_Horn_Cap` (UP) | **1** | `M3×10` DIN 965 CSK | M3 Hex nut (on top of DragLink) | `3.5 mm` |
| 6 | Flat 2×18650 Battery Holder | **2** | `M3×10` DIN 965 CSK | M3 Hex nut (deck bottom) | `6.0 mm` |
| 7 | LM2596S Buck Converter (2 posts) | **2** | `M3×10` DIN 965 CSK | M3 Hex nut (deck bottom) | `2.5 mm` |
| 8 | L298N Mini (1 solid pillar + 1 bump) | **1** | `M3×10` DIN 965 CSK | Self-tap `Ø2.75 mm` solid PLA pillar | `8.4 mm` |
| 9 | ESP32 DevKit (4 solid pillars) | **4** | `M3×10` DIN 965 CSK | Self-tap `Ø2.75 mm` solid PLA pillar | `8.3 mm` |
| 10 | `ESP32CAM_Cradle` → `Chassis_Main` (UP) | **2** | `M3×10` DIN 965 CSK | Self-tap `Ø2.75 mm` solid PLA foot | `6.0 mm` |
| 11 | SG90/MG90S Ears (2) + Stock White Horn (2) | **4** | `SG90_BAG` factory | Self-tap (servo bag screws) | `3.0 mm` |
| 12 | Rear TT-Motor 2-Sided Vertical Tabs (L/R) | **4** | **Zip-ties OR `M3×25/30`** | Zip-tie loop OR inner recessed M3 Hex | `3.0 mm` |

**Totals:** **`4× M3×20`** + **`3× M3×15`** + **`12× M3×10`** + **`4× SG90_BAG`** = **23 screws** (+ **10× M3 hex nuts** + **4× zip-ties or M3×25/30** for TT motors). **0 M2 screws, 0 M4 screws required.**

---

## 3. Automated Test Suite Results (4 / 4 PASS)

### Suite 1 — Continuous 37-Pose Kinematics & Exhaustive All-Pairs 3D B-Rep Interference (`test_01`)
- **Result:** **PASS** (`182.7 s`)
- **Poses Tested:** `37` (`-35°` to `+35°` inner wheel angle in `2°` increments)
- **All-Pairs 3D B-Rep Checks:** **`8,140`** pairwise solid intersections (including all printed parts, hardware bolts/nuts, wheels, SG90 horn, nRF24 antenna, AND ESP32-CAM `5V/GND` + `U0R/U0T/IO0/GND` 24 mm Dupont plug envelopes) → **`0` hits (`0.000 mm³`)**
- **Key Kinematic & Clearance Metrics:**
  - Max Servo Angle (`±35°` inner lock): **`35.17°`** (well below `65°` limit; min transmission angle `27.92°`)
  - Max Ackermann Error (`±35°`): **`2.10°`** | Turning Radius at `30°`: **`342.2 mm`**
  - `Servo_Horn_Cap` vs `Ackermann_TieRod` Z-gap: **`+2.35 mm`**
  - `Ackermann_TieRod` vs stiffened `Front_Upper_CHub_Bridge`: **`5.04 mm`** | `DragLink` nut vs bridge: **`5.06 mm`**
  - `Ackermann_TieRod` vs ESP32-CAM `5V/GND` Dupont: **`13.63 mm`** | vs `U0R/U0T/IO0` flashing Dupont: **`4.29 mm`**
  - Custom Front Wheel vs `Chassis_Main`: **`6.11 mm`** | vs nRF24 antenna: **`7.48 mm`** | vs `ESP32CAM_Cradle`: **`26.45 mm`**
  - Axle `M3×20` / nut vs Kingpin `M3×20`: **`4.10 mm` / `4.60 mm`** (`2.50 mm` solid PLA divider wall)

| Inner Cmd | Left Wheel | Right Wheel | Ideal Outer | Ackermann Err | Servo Angle | Turning Radius | Interference |
|---:|---:|---:|---:|---:|---:|---:|---:|
| `-35°` | `-26.11°` | `-35.00°` | `24.04°` | `2.07°` | `+35.17°` | `293.6 mm` | `0.000 mm³` |
| `-30°` | `-23.51°` | `-30.00°` | `21.45°` | `2.07°` | `+30.73°` | `342.2 mm` | `0.000 mm³` |
| `-20°` | `-17.11°` | `-20.00°` | `15.69°` | `1.43°` | `+21.33°` | `504.7 mm` | `0.000 mm³` |
| `-10°` | `-9.26°` | `-10.00°` | `8.77°` | `0.49°` | `+11.13°` | `972.5 mm` | `0.000 mm³` |
| `0°` | `0.00°` | `0.00°` | `0.00°` | `0.00°` | `0.00°` | `∞` | `0.000 mm³` |
| `+10°` | `+10.00°` | `+9.26°` | `8.77°` | `0.49°` | `-11.08°` | `972.5 mm` | `0.000 mm³` |
| `+20°` | `+20.00°` | `+17.11°` | `15.69°` | `1.43°` | `-20.60°` | `504.7 mm` | `0.000 mm³` |
| `+30°` | `+30.00°` | `+23.51°` | `21.45°` | `2.07°` | `-27.64°` | `342.2 mm` | `0.000 mm³` |
| `+35°` | `+35.00°` | `+26.11°` | `24.04°` | `2.07°` | `-29.99°` | `293.6 mm` | `0.000 mm³` |

---

### Suite 2 — Steering Torque Budget & Real 3D CalculiX C3D10 Structural FEA (`test_02`)
- **Result:** **PASS** (`12.3 s`, Gmsh 5.0.0 C3D10 tetrahedral meshes + CalculiX `ccx` 2.23, PLA `E = 3000 MPa`, anisotropic Z-layer yield `20 MPa` / XY `45 MPa`)
- **Steering Torque Safety Factors (Scrub Radius = `19.10 mm`, Nominal MA = `1.142`, Efficiency = `0.85`):**
  - Nominal Rolling (`1.0 kg, μ = 0.6`): **`9.02×`** (MG90S @ 5V) / **`7.65×`** (SG90 @ 4.8V)
  - Heavy Rolling (`1.2 kg, μ = 0.8`): **`5.64×`** (MG90S @ 5V) / **`4.78×`** (SG90 @ 4.8V)
  - Static Dry Scrub (`1.0 kg, μ = 0.6`): **`3.16×`** (MG90S @ 5V) / **`2.68×`** (SG90 @ 4.8V)
  - Worst-Case Static Dry (`1.2 kg, μ = 0.8`): **`1.97×`** (MG90S @ 5V) / **`2.30×`** (MG90S @ 6V)

| FEA Load Case (3G Bump Impact = `17.66 N`) | C3D10 Elems | Max Disp | Peak VM | p99.5 VM | Peak $\sigma_{zz}$ | FoS (p99.5 / Z 20 MPa) | FoS (Peak / XY 45 MPa) | Status |
|---|---:|---:|---:|---:|---:|---:|---:|---|
| `Knuckle_Left` (3G vertical + 8 N curb) | 2,637 | `0.0059 mm` | `1.67 MPa` | `1.26 MPa` | `0.83 MPa` | **`15.82×`** | `26.93×` | **PASS** |
| `Chassis_Main` Front Steering Neck (3G) | 29,376 | `0.9155 mm` | `12.31 MPa` | `5.28 MPa` | `14.84 MPa` | **`3.79×`** | `3.65×` | **PASS** |
| `Chassis_Main` Slim 2-Sided Rear TT Tabs (3G + 5 N) | 29,376 | `1.1546 mm` | `17.28 MPa` | `6.50 MPa` | `11.07 MPa` | **`3.08×`** | `2.60×` | **PASS** |
| `Front_Upper_CHub_Bridge` (2-Pivot T-Rib, 3G) | 6,526 | `0.4786 mm` | `16.08 MPa` | `6.42 MPa` | `5.01 MPa` | **`3.11×`** | `2.80×` | **PASS** |

---

### Suite 3 — 0.4 mm FDM Printability & OrcaSlicer 2.5.4 G-Code Verification (`test_03`)
- **Result:** **PASS** (`6.7 s`, **10 / 10 unique STLs watertight**, `Z_bed = 0.00 mm`, **0 supports**, **0 empty layers**, **0 floating islands**)

| STL Part (`print_stls/`) | Qty | Watertight | Bed Area | >45° Overhang | Layers (Actual/Exp) | Islands | PLA Weight | Print Time |
|---|---:|:---:|---:|---:|:---:|---:|---:|---:|
| `Chassis_Main.stl` | ×1 | `True` | `15,491.5 mm²` | `0.74%` | `151 / 151` | `0` | `75.40 g` | `9.95 hr` |
| `Front_Wheel_Custom.stl` | ×2 | `True` | `1,075.9 mm²` | `0.00%` | `68 / 68` | `0` | `12.37 g` *(×2 = 24.74 g)* | `1.59 hr` *(×2)* |
| `Front_Upper_CHub_Bridge.stl` | ×1 | `True` | `998.0 mm²` | `0.00%` | `37 / 37` | `0` | `5.69 g` | `0.73 hr` |
| `Knuckle_Left.stl` | ×1 | `True` | `269.9 mm²` | `0.67%` | `98 / 98` | `0` | `3.75 g` | `0.53 hr` |
| `Knuckle_Right.stl` | ×1 | `True` | `269.9 mm²` | `0.67%` | `98 / 98` | `0` | `3.75 g` | `0.54 hr` |
| `ESP32CAM_Cradle.stl` | ×1 | `True` | `197.4 mm²` | `0.78%` | `230 / 230` | `0` | `2.74 g` | `0.56 hr` |
| `Ackermann_TieRod.stl` | ×1 | `True` | `648.4 mm²` | `0.00%` | `15 / 15` | `0` | `2.32 g` | `0.32 hr` |
| `Servo_DragLink.stl` | ×1 | `True` | `200.5 mm²` | `0.00%` | `42 / 42` | `0` | `1.18 g` | `0.16 hr` |
| `Wheel_Axle_Sleeve_Cap.stl` | ×2 | `True` | `66.2 mm²` | `0.00%` | `68 / 68` | `0` | `0.96 g` *(×2 = 1.92 g)* | `0.14 hr` *(×2)* |
| `Servo_Horn_Cap.stl` | ×1 | `True` | `192.1 mm²` | `1.42%` | `15 / 15` | `0` | `0.58 g` | `0.08 hr` |
| **Complete 12-Piece Car Total** | **12** | **10/10** | — | **≤1.42%** | **All Match** | **0** | **`122.09 g`** | **`16.34 hr`** |

---

### Suite 4 — Real-World Assembly, Fasteners, Wiring & Clearance Audit (`test_04`)
- **Result:** **PASS** (**10 / 10 checks passed**, `53.4 s`)
  1. **Strict Hardware BOM:** `23` M3/SG90 screws (`4× M3×20`, `3× M3×15`, `12× M3×10`, `4× SG90_BAG`) + `4` TT zip-tie/M3×25-30 holes; min thread engagement `2.5 mm`; ZERO M2 screws.
  2. **Level Chassis Stance:** Front `52 mm` wheel `Z_min = -0.59 mm` == Rear `66 mm` TT wheel `Z_min = -0.59 mm` (`0.000 mm` level error).
  3. **Open ESP32-CAM Front & Back:** `0.000 mm³` plastic in front of lens/microSD/FPC/flash LED and `0.000 mm³` behind `5V/GND` + `U0R/U0T/IO0/GND` headers.
  4. **Direct Servo Slot, 7 Dupont Slots & Solid PCB Floor:** `0.000 mm³` interference for `9.6×6.0 mm` 3-pin servo plug pass-through; `7 / 7` module Dupont slots open; `100.0%` solid `1.6 mm` protective floor directly beneath bare L298N and ESP32 PCBs.
  5. **Flat 18650 Bay, Flush Zip-Tie Slots, Solid Pillars & L298N Clearance:** Battery sits flat at `Z = 19.0` (`0.000 mm³` raised bosses); `6` open flush zip-tie slots; `15.59 mm` ground clearance; `100.0%` solid ring fill on all 4 ESP32 pillars + L298N pillar; **`3.79 mm`** clearance between L298N and ESP32 pillar.
  6. **Classic 2-Sided Rear TT-Motor Tabs:** `0.000 mm³` motor/wheel overlap; `2.30 mm` outer tab clearance to rear tire; `6.99 mm` (ESP32) and `2.90 mm` (L298N) clearances even with M3×30 bolts + nuts; `0.000 mm³` inner shaft obstruction.
  7. **Rocker Switch vs L298N:** **`11.05 mm`** clearance.
  8. **Dupont 14 mm Vertical Headroom & Micro-USB:** `0.000 mm³` obstruction.
  9. **Closed nRF24 SMA Bulkhead & Slide-In:** `0.000 mm³` bore obstruction; **`100.0%`** solid top bridge over `Ø6.6 mm` hole; `0.000 mm³` horizontal slide-in obstruction; `15.46 mm` YL-105 pins clearance to TT motor.
  10. **Screwdriver Access:** **`12 / 12`** vertical fasteners unobstructed.

---

## 4. Visual Inspection Renders (`hardware/cad/v6/renders/`)

All 8 high-resolution multi-angle and cross-section views were generated and visually verified:
- `01_overview_6views_0deg.png` — 6-view orthographic overview (low-profile front, open camera, level stance, 15.6 mm ground clearance)
- `02_iso_steer_0_p30_m30.png` — Isometric + front close-up steering sweep (`0°`, `+30°`, `-30°`) showing sleek 2-pivot T-ribbed bridge & zero-stilt arms
- `03_top_bottom_detail.png` — Standalone `Chassis_Main` top & bottom ISO (2-sided TT tabs, flat 18650 bay, clean 2-point L298N, closed SMA, flush underside slots)
- `04_xsection_a_knuckle_interior.png` — YZ cross-section at `X = 85.0 mm` (flush `M3×20` kingpin with `Ø6.4 mm` sleeve, `0.30 mm` gaps, `2.50 mm` PLA divider wall, zero-clamp `M3×20` axle sleeve)
- `05_xsection_b_custom_front_wheel.png` — Custom `52 mm` front wheel profile (`9.0×0.8 mm` 45° rubber-band groove, `Ø8.0 mm` bore on `Ø7.4 mm` sleeve)
- `06_xsection_c_servo_wire_and_horn.png` — XZ slice at `Y = 0` (sunk SG90, direct `9.6×6.0 mm` servo plug slot, `Ackermann_TieRod` `+2.35 mm` below `Servo_Horn_Cap`, upward `M3×10` CSK)
- `07_xsection_d_rear_motors_bolts_pcbs.png` — XY (`Z = 32.41`) & YZ (`X = -55.0`) rear slices (100% open TT shafts, slim 2-sided tabs + inner hex pockets, solid `1.6 mm` PCB floor)
- `08_esp32cam_2pin_dupont_detail.png` — Front & back close-ups + XZ pin slices proving 100% unobstructed camera lens, `5V/GND`, `U0R/U0T/IO0/GND`, T-ribbed bridge clearance, and closed `Ø6.6 mm` SMA bulkhead
