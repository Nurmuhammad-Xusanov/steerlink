# SteerLink V6 — Autonomous Engineering & Verification Report (Rev V6.3)

**Design:** `SteerLink_V6` (derived from read-only `v5/`, zero extra purchased RC hardware)
**Manufacturing Target:** FDM 3D Printing, 0.4 mm nozzle, 0.20 mm layer height, White PLA/PLA+ (`137.4 g` total across 13 parts, `0.0 mm³` supports)
**Verification Status:** **100% PASS (4 / 4 Automated Suites, 18,537 Exhaustive All-Pairs B-Rep Checks across 37 Poses, 13 / 13 OrcaSlicer STLs, 3 / 3 CalculiX FEA Solves, 12 / 12 Assembly & Wiring Checks)**

---

## 1. Executive Summary of Verified Engineering Metrics

| Domain | Metric | Measured Result | Requirement / Target | Status |
| :--- | :--- | :--- | :--- | :---: |
| **Kinematics** | Continuous sweep range (2° steps) | `-35°` to `+35°` inner wheel (37 poses) | `≥ ±30°` to `±35°` | **PASS** |
| **Kinematics** | Max servo horn angle | `43.82°` (`-35.15°` L / `+43.82°` R) | `≤ ±65.0°` | **PASS** |
| **Kinematics** | Min linkage transmission angle | `27.35°` (zero toggle / dead-center) | `25° – 155°` | **PASS** |
| **Kinematics** | Max Ackermann error (0°–35°) | `3.30°` (`≤ 3.07°` at ±30°, `≤ 1.99°` at ±20°) | Low scrub error | **PASS** |
| **Kinematics** | Centerline turning radius @ ±30° / ±35° | `354.2 mm` / `305.6 mm` | Compact indoor turn | **PASS** |
| **3D Interference** | **Exhaustive All-Pairs B-Rep sweep** (all printed + COTS + hardware) | **`0.000 mm³`** across **`18,537`** checked pairs | `0.000 mm³` | **PASS** |
| **3D Clearance** | `Servo_Horn_Cap` vs. `Ackermann_TieRod` vertical separation | **`+7.00 mm`** (`+9.00 mm` to stock horn; `+1.35 mm` above M2 head) | `≥ 2.0 mm` | **PASS** |
| **3D Clearance** | Horizontal M3×35 axle bolt + M3 Nyloc vs. vertical M3 kingpin | `2.55 mm` solid PLA divider wall (`2.95 mm` Nyloc-to-kingpin bolt) | `≥ 2.5 mm` | **PASS** |
| **3D Clearance** | Tire vs. nRF24 antenna elbow / Chassis (full lock) | `4.56 mm` (antenna) / `5.45 mm` (L) / `8.31 mm` (R) | `≥ 2.0 mm` | **PASS** |
| **Steering Torque** | MG90S @ 5.0V (`185 N·mm`) FoS — Heavy rolling (1.2 kg, μ=0.8) | **`4.16×`** (`44.43 N·mm` demand; `6.66×` nominal) | `≥ 2.0×` | **PASS** |
| **Steering Torque** | MG90S @ 5.0V FoS — Static dry scrub (1.0 kg, μ=0.6) | **`2.33×`** (`79.34 N·mm` demand; `1.46×` @ 1.2 kg, μ=0.8) | `≥ 1.5×` | **PASS** |
| **CalculiX FEA** | `Knuckle_Left` (3G bump `17.66 N` + `8 N` lateral, w/ 4.3 mm Nyloc slot) | `disp = 0.004 mm`, `VM_p99.5 = 0.818 MPa`, `Szz = 0.700 MPa` | `FoS = 24.45×` (vs. 20 MPa Z-PLA) | **PASS** |
| **CalculiX FEA** | `Chassis_Main` front steering neck (3G bump `17.66 N`) | `disp = 0.796 mm`, `VM_p99.5 = 3.764 MPa`, `Szz = 2.426 MPa` | `FoS = 5.31×` (vs. 20 MPa Z-PLA) | **PASS** |
| **CalculiX FEA** | `Chassis_Main` rear TT-motor mount (3G bump + `5 N` side) | `disp = 0.780 mm`, `VM_p99.5 = 3.896 MPa`, `Szz = 6.143 MPa` | `FoS = 5.13×` (vs. 20 MPa Z-PLA) | **PASS** |
| **FDM Slicer** | OrcaSlicer 2.5.4 (0.4 mm nozzle, 0.2 mm layer, Arachne) | **13 / 13 STLs PASS**, `0` empty layers, `0` floating islands, **`0.0 mm³` supports** | Zero defects | **PASS** |
| **Assembly & Wiring** | Fastener access, DuPont 14 mm headroom, USB, Nyloc slot, solid floor | **12 / 12 Checks PASS** (`19 / 19` bolts accessible, `Battery_Clamp_Bar` deleted) | 100% buildable | **PASS** |

---

## 2. V6.3 Review Fixes & Phase-1 Engineering Upgrades

1. **`Battery_Clamp_Bar` Completely Removed:**
   - Deleted `Battery_Clamp_Bar` from `build_steerlink_v6.py`, `export_xcaf_v6.py`, `SteerLink_V6.FCStd`, `SteerLink_V6_Printed_Only.step`, `SteerLink_V6_Complete_Assembly.step`, and `print_stls/`. The 2×18650 holder bolts directly to the chassis deck and leaves full top access for battery insertion/removal.
2. **3-Tier Zero-Overlap Steering Linkage (`Servo_Horn_Cap` vs. `Ackermann_TieRod` = `+7.00 mm` Z-Separation):**
   - Replaced the co-planar V6.0 tie-rod/horn overlap with a clean 3-tier vertical stack:
     - **Tier 1 (`Z = 47.80..51.60`):** `Servo_Horn_Cap` wrapping the factory white single-arm `SG90_Stock_Horn` (`Z = 45.60..49.60`), secured by a flush top-counterbored self-tapping `M2×4` screw at `r = 7.2 mm` (`X = 59.18`, zero underneath nut).
     - **Tier 2 (`Z = 52.00..55.60`):** `Servo_DragLink` bar (`+0.40 mm` axial gap above `Servo_Horn_Cap`) with an integral raised `Ø8.4 mm` spacer collar (`Z = 55.60..58.20`) ONLY at the tie-rod joint (`Y = +24.0`).
     - **Tier 3 (`Z = 58.60..62.60`):** `Ackermann_TieRod` riding **`+7.00 mm` above `Servo_Horn_Cap`**, **`+3.00 mm` above `Servo_DragLink`**, **`+1.35 mm` above the M2 drag-link bolt head**, and **`+13.00 mm` above `Front_Upper_CHub_Bridge`**.
   - Patched `test_01_kinematics_and_interference.py` to perform **exhaustive all-pairs B-Rep interference checks (`18,537` pairs across all 37 poses)** over every printed, COTS, and fastener solid — eliminating blind spots permanently.
   - Updated Cross-Section `(c1)` ([06_xsection_c_servo_wire_and_horn.png](renders/06_xsection_c_servo_wire_and_horn.png)) to explicitly render `Ackermann_TieRod` in the `Y = 0` XZ slice, visually proving the `+7.00 mm` air gap.
3. **Top-Drop Captive M3 Nyloc Locknut Slot (`4.30 mm` Wide) for Free-Spinning Front Wheels:**
   - Widened the top-drop nut slot inside `Knuckle_Left/Right` from `2.60 mm` to **`4.30 mm`** (`Y = ±50.30..±54.60`) to accept a standard `4.0 mm` DIN 985 **M3 Nyloc locknut** (`0.000 mm³` drop-in obstruction).
   - Preserved a **`2.55 mm` solid PLA divider wall** (`Y = ±47.75..±50.30`) separating the Nyloc slot from the vertical M3 kingpin bore so the horizontal M3×35 axle bolt locks into the nylon ring with free-spinning axial play and can never clamp the wheel or back out.
4. **2-Piece Split `Front_Wheel_Bushing` Halves (Ender 3 / Bed-Slinger Reliable):**
   - Retained the zero-feather-edge **`0.88 mm` uniform crescent-rib** profile (`r_in = 1.75 mm`, `r_out = 2.63 mm`, `±35°` radial sectors, `0.33 mm` relieved flat gaps around M3 bolt) and split each 26.2 mm bushing into two short, stiff flanged halves:
     - **`Front_Wheel_Bushing_Inner_L/R`:** `13.0 mm` total print height (`Ø10.4 × 1.8 mm` inner thrust flange + `11.2 mm` crescent ribs, `0.20 mm` free-spin gap to the knuckle's `1.6 mm` raised spacer boss).
     - **`Front_Wheel_Bushing_Outer_L/R`:** `13.4 mm` total print height (`Ø12.6 mm` outer flange + `Ø9.4 mm` recess step + `9.6 mm` crescent ribs).
   - Halves meet near the center of the wheel Double-D bore with a clean **`2.00 mm` center clearance gap** so they never bottom out against each other and always seat flush on their flanges.
5. **Rear TT-Motor Blind Shaft Covers, `nRF24` U-Slot, SG90 Wire Channel, Solid `1.6 mm` Bottom Floor & Front Bumper Lip:**
   - All verified `100% PASS` across `test_03` and `test_04`: `2.0 mm` blind shaft covers (`0.000 mm³` TT interference), `M3×30` motor bolts clear `ESP32` (`4.19 mm`) and `L298N_Mini` (`3.20 mm`), `3.6 × 8.5 mm` SG90 wire-exit channel clearing the grommet (`+1.5 mm`), vertical drop-in SMA U-slot (`15.46 mm` rear pin clearance), `100.0%` solid `1.6 mm` protective bottom PCB floor, `+8.0 mm` front protective bumper lip, and flush front-camera cable routing trench (`34.4 mm` below `Ackermann_TieRod`).

---

## 3. Autonomous Flaws Discovered & Fixed Across V6.0 → V6.3

1. **Co-planar `Servo_Horn_Cap` vs. `Ackermann_TieRod` collision & missing pair in `test_01`** → Separated to `+7.00 mm` Z-gap via 3-tier `Servo_DragLink`, patched `test_01` to exhaustive all-pairs (`18,537` pairs), and added `Ackermann_TieRod` to Cross-Section `(c1)`.
2. **Standard hex nut clamping wheel on axle** → Widened knuckle top-drop slot to `4.30 mm` for DIN 985 M3 Nyloc locknuts while retaining `2.55 mm` solid PLA wall to kingpin bore.
3. **Tall 26.2 mm single-piece bushing wobble risk on bed-slingers** → Split into `13.0 mm` inner + `13.4 mm` outer flanged halves with `2.00 mm` center bore gap.
4. **Unneeded `Battery_Clamp_Bar` blocking battery swaps** → Deleted completely from CAD, exports, and STLs.
5. **Right knuckle riser vs. upper bridge collision at full right lock** → Re-optimized to `R_ARM = 20.5 mm / 21°` Ackermann & `11.0 mm` bridge center span (`0.000 mm³` interference, Ackermann error `6.23° → 3.30°`).
6. **SG90 horn cap lock nut grazing turret & wire grommet clipping notch ceiling** → Converted secondary lock to flush top `M2×4` self-tap screw (`r = 7.2 mm`), raised wire channel to `Z = 19.0..27.5`, and isolated rear M2 ear screw at `Z = 28.0`.
7. **Rear TT-motor inward gearbox ear interference (`118.95 mm³`) & floating rear stop ribs (`rrib`)** → Added `7.8 × 3.2 × 20.3 mm` ear clearance pockets and extended rear deck to `X = -94.5, Y = ±45.0` (`0` floating islands).
8. **Front camera cable corridor hitting front steering pad** → Added flush `8.0 × 3.0 mm` central cable trench (`0.000 mm³` obstruction) + `0.4 mm` sequential FDM bridges above bottom M3 hex pockets.

---

## 4. Real 0.4 mm FDM Printability & OrcaSlicer 2.5.4 Verification (`test_03`)

Every STL in `print_stls/` was verified via `trimesh` AND sliced end-to-end with **OrcaSlicer 2.5.4** (`0.4 mm` nozzle, `0.20 mm` layer height, `4` wall loops, `25%` infill, Arachne wall generator, PLA, **supports OFF**):

| STL File | Watertight | Bed Area (mm²) | Overhang >45° (%) | Sliced Layers | Empty Layers | Floating Islands | Support Vol (mm³) | PLA Weight (g) | Status |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `Chassis_Main.stl` | Yes | `18,850.2` | `0.5%` | `145 / 145` | `0` | `0` | `0.0` | `101.64 g` | **PASS** |
| `Front_Upper_CHub_Bridge.stl` | Yes | `1,037.2` | `0.0%` | `25 / 25` | `0` | `0` | `0.0` | `5.29 g` | **PASS** |
| `Knuckle_Left.stl` | Yes | `310.7` | `1.0%` | `180 / 180` | `0` | `0` | `0.0` | `6.94 g` | **PASS** |
| `Knuckle_Right.stl` | Yes | `310.7` | `1.0%` | `180 / 180` | `0` | `0` | `0.0` | `6.94 g` | **PASS** |
| `Ackermann_TieRod.stl` | Yes | `718.0` | `0.0%` | `20 / 20` | `0` | `0` | `0.0` | `3.21 g` | **PASS** |
| `Servo_Horn_Cap.stl` | Yes | `203.0` | `1.2%` | `19 / 19` | `0` | `0` | `0.0` | `0.81 g` | **PASS** |
| `Servo_DragLink.stl` | Yes | `217.9` | `0.0%` | `31 / 31` | `0` | `0` | `0.0` | `1.13 g` | **PASS** |
| `Front_Wheel_Bushing_Inner_L.stl` | Yes | `57.7` | `0.0%` | `65 / 65` | `0` | `0` | `0.0` | `0.22 g` | **PASS** |
| `Front_Wheel_Bushing_Inner_R.stl` | Yes | `57.7` | `0.0%` | `65 / 65` | `0` | `0` | `0.0` | `0.22 g` | **PASS** |
| `Front_Wheel_Bushing_Outer_L.stl` | Yes | `94.6` | `0.0%` | `67 / 67` | `0` | `0` | `0.0` | `0.51 g` | **PASS** |
| `Front_Wheel_Bushing_Outer_R.stl` | Yes | `94.6` | `0.0%` | `67 / 67` | `0` | `0` | `0.0` | `0.51 g` | **PASS** |
| `ESP32CAM_Housing_Back.stl` | Yes | `790.2` | `4.3%` | `40 / 40` | `0` | `0` | `0.0` | `6.60 g` | **PASS** |
| `ESP32CAM_Housing_Front.stl` | Yes | `696.5` | `0.0%` | `22 / 22` | `0` | `0` | `0.0` | `3.38 g` | **PASS** |
| **TOTAL (13 Parts)** | **13 / 13** | — | — | **All Exact** | **0** | **0** | **`0.0 mm³`** | **`137.4 g`** | **PASS** |

---

## 5. Force, Torque & CalculiX 3D FEA Summary (`test_02`)

| Part / Load Case | `C3D10` Elements | Nodes Solved | Max Disp (mm) | Peak VM (MPa) | 99.5% VM (MPa) | Peak `σ_zz` (MPa) | FoS (Peak / XY 45 MPa) | FoS (99.5% / Z 20 MPa) | Status |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `Knuckle_Left` (3G vertical + 8 N curb, 4.3 mm Nyloc slot) | 5,112 | 18,640+ | `0.004` | `1.304` | `0.818` | `0.700` | `34.51×` | **`24.45×`** | **PASS** |
| `Chassis_Main` Front Neck (3G axle bump) | 25,240 | 100,565 | `0.796` | `7.281` | `3.764` | `2.426` | `6.18×` | **`5.31×`** | **PASS** |
| `Chassis_Main` Rear TT Mount (3G + 5 N side) | 25,240 | 100,565 | `0.780` | `9.420` | `3.896` | `6.143` | `4.78×` | **`5.13×`** | **PASS** |

*Steering Torque FoS (MG90S @ 5V, `185 N·mm`, nominal MA `1.374×`, eff `0.85`):*
`6.66×` nominal rolling (`1.0 kg`, μ=0.6) · **`4.16×` heavy rolling** (`1.2 kg`, μ=0.8) · **`2.33×` static dry scrub** (`1.0 kg`, μ=0.6) · `1.46×` worst dead-stop (`1.2 kg`, μ=0.8).

---

## 6. Real-World Assembly, Fastener Access & Wiring Audit (`test_04`)

| # | Check | Measured Result | Status |
| :---: | :--- | :--- | :---: |
| 1 | 18650 battery leads rear exit channel | `0.000 mm³` obstruction | **PASS** |
| 2 | Rear `KCD1-101` rocker switch terminals vs. `L298N_Mini` | `11.28 mm` clearance (`≥ 8.0 mm`) | **PASS** |
| 3 | DuPont connector headroom (`14 mm` tall envelopes) | `0.000 mm³` obstruction on `YL-105`, `L298N_Mini`, `ESP32` top; `18.4 mm` under `ESP32` PCB | **PASS** |
| 4 | Micro-USB cable plug-in access behind `ESP32_30Pin` | `0.000 mm³` obstruction (`14×10×25 mm` plug envelope) | **PASS** |
| 5 | Screwdriver / wrench access (`19` M2/M3 fasteners) | `19 / 19` unobstructed (`0` blocked) | **PASS** |
| 6 | Front `ESP32-CAM` wire routing corridor | `0.000 mm³` obstruction, `34.4 mm` below `Ackermann_TieRod` | **PASS** |
| 7 | `SG90` servo cable exit notch & `-Y` side channel | `0.000 mm³` pinching (`3.6 × 8.5 mm`, clears wire grommet) | **PASS** |
| 8 | Rear TT-motor blind covers & worst-case `M3×30` bolt clearance | `0.000 mm³` TT interference; `M3×30` clears `ESP32` by `4.19 mm` & `L298N_Mini` by `3.20 mm` | **PASS** |
| 9 | Solid `1.6 mm` protective bottom floor under PCBs | `100.0%` solid fill under both `L298N_Mini` & `ESP32_30Pin` | **PASS** |
| 10 | `nRF24L01+PA+LNA` SMA drop-in U-slot & rear pin clearance | `0.000 mm³` drop-in obstruction; pins `15.46 mm` clear of TT motor | **PASS** |
| 11 | Front `ESP32-CAM` ground clearance & front bumper lip | `0.000 mm³` interference; bumper protrudes `+8.0 mm` ahead of camera | **PASS** |
| 12 | `4.30 mm` M3 Nyloc slot, `2.55 mm` divider wall & `Battery_Clamp_Bar` removed | `0.000 mm³` drop-in obstruction; `100.0%` wall fill; `Battery_Clamp_Bar` deleted | **PASS** |

---

## 7. Visual Multi-Angle & Cross-Section Inspection Gallery (`renders/`)

- **6-Angle Complete Overview (0°):** [01_overview_6views_0deg.png](renders/01_overview_6views_0deg.png)
- **Isometric & Front Close-Up Steering Sweep (0°, +30°, -30°):** [02_iso_steer_0_p30_m30.png](renders/02_iso_steer_0_p30_m30.png)
- **Chassis Top & Solid Bottom Floor Detail:** [03_top_bottom_detail.png](renders/03_top_bottom_detail.png)
- **Cross-Section (a) — Knuckle Interior (4.30 mm M3 Nyloc Locknut Slot, 2.55 mm Divider Wall & Split Bushings):** [04_xsection_a_knuckle_interior.png](renders/04_xsection_a_knuckle_interior.png)
- **Cross-Section (b) — 2-Piece Split Wheel Bushings (13.0 mm Inner + 13.4 mm Outer, 0.88 mm Crescent Ribs):** [05_xsection_b_wheel_bushing.png](renders/05_xsection_b_wheel_bushing.png)
- **Cross-Section (c) — SG90 Wire Exit, Horn Cap, DragLink & `Ackermann_TieRod` (+7.00 mm Z-Separation Proven):** [06_xsection_c_servo_wire_and_horn.png](renders/06_xsection_c_servo_wire_and_horn.png)
- **Cross-Section (d) — Rear TT-Motor Blind Shaft Covers, M3×30 Bolt Clearances & Solid 1.6 mm Bottom Floor:** [07_xsection_d_rear_motors_bolts_pcbs.png](renders/07_xsection_d_rear_motors_bolts_pcbs.png)
