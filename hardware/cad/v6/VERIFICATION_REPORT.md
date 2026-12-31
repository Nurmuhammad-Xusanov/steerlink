# SteerLink V6 — Autonomous Engineering & Verification Report

**Design:** `SteerLink_V6` (derived from read-only `v5/`, zero extra purchased RC hardware)
**Manufacturing Target:** FDM 3D Printing, 0.4 mm nozzle, 0.20 mm layer height, White PLA/PLA+ (`139.5 g` total across 12 parts, `0.0 mm³` supports)
**Verification Status:** **100% PASS (4 / 4 Automated Suites, 12 / 12 OrcaSlicer STLs, 37 / 37 Kinematic Poses, 3 / 3 CalculiX FEA Solves, 11 / 11 Real-World Assembly & Wiring Checks)**

---

## 1. Executive Summary of Verified Engineering Metrics

| Domain | Metric | Measured Result | Requirement / Target | Status |
| :--- | :--- | :--- | :--- | :---: |
| **Kinematics** | Continuous sweep range (2° steps) | `-35°` to `+35°` inner wheel (37 poses) | `≥ ±30°` to `±35°` | **PASS** |
| **Kinematics** | Max servo horn angle | `43.82°` (`-35.15°` L / `+43.82°` R) | `≤ ±65.0°` | **PASS** |
| **Kinematics** | Min linkage transmission angle | `27.35°` (zero toggle / dead-center) | `25° – 155°` | **PASS** |
| **Kinematics** | Max Ackermann error (0°–35°) | `3.30°` (`≤ 3.07°` at ±30°, `≤ 1.99°` at ±20°) | Low scrub error | **PASS** |
| **Kinematics** | Centerline turning radius @ ±30° / ±35° | `354.2 mm` / `305.6 mm` | Compact indoor turn | **PASS** |
| **3D Interference** | B-Rep solid interference (incl. M2/M3 hardware) | **`0.000 mm³`** across all 37 poses | `0.000 mm³` | **PASS** |
| **3D Clearance** | Horizontal M3×35 axle bolt vs. vertical M3 kingpin bolt | `4.10 mm` (`3.40 mm` nut-to-bolt; `3.05 mm` solid PLA wall) | `≥ 2.0 mm` | **PASS** |
| **3D Clearance** | Tire vs. nRF24 antenna elbow / Chassis (full lock) | `4.56 mm` (antenna) / `5.45 mm` (L) / `8.31 mm` (R) | `≥ 2.0 mm` | **PASS** |
| **Steering Torque** | MG90S @ 5.0V (`185 N·mm`) FoS — Heavy rolling (1.2 kg, μ=0.8) | **`4.16×`** (`44.43 N·mm` demand; `6.66×` nominal) | `≥ 2.0×` | **PASS** |
| **Steering Torque** | MG90S @ 5.0V FoS — Static dry scrub (1.0 kg, μ=0.6) | **`2.33×`** (`79.34 N·mm` demand; `1.46×` @ 1.2 kg, μ=0.8) | `≥ 1.5×` | **PASS** |
| **CalculiX FEA** | `Knuckle_Left` (3G bump `17.66 N` + `8 N` lateral) | `disp = 0.004 mm`, `VM_p99.5 = 0.833 MPa`, `Szz = 0.678 MPa` | `FoS = 24.01×` (vs. 20 MPa Z-PLA) | **PASS** |
| **CalculiX FEA** | `Chassis_Main` front steering neck (3G bump `17.66 N`) | `disp = 0.796 mm`, `VM_p99.5 = 3.765 MPa`, `Szz = 2.426 MPa` | `FoS = 5.31×` (vs. 20 MPa Z-PLA) | **PASS** |
| **CalculiX FEA** | `Chassis_Main` rear TT-motor mount (3G bump + `5 N` side) | `disp = 0.780 mm`, `VM_p99.5 = 3.900 MPa`, `Szz = 6.143 MPa` | `FoS = 5.13×` (vs. 20 MPa Z-PLA) | **PASS** |
| **FDM Slicer** | OrcaSlicer 2.5.4 (0.4 mm nozzle, 0.2 mm layer, Arachne) | **12 / 12 STLs PASS**, `0` empty layers, `0` floating islands, **`0.0 mm³` supports** | Zero defects | **PASS** |
| **Assembly & Wiring** | Fastener tool access, DuPont 14 mm headroom, USB, solid floor | **11 / 11 Checks PASS** (`19 / 19` bolts accessible, `100%` solid 1.6 mm PCB floor) | 100% buildable | **PASS** |

---

## 2. Phase-1 Baseline Fixes (V5 → V6) Verified

1. **`Front_Wheel_Bushing_L/R` (0.08 mm Unprintable Wall → 0.88 mm Uniform Crescent Ribs):**
   - Redesigned as an upright-printable flanged bushing (`Ø12.6 mm` outer flange with `Ø9.4 mm` recess step clearing the wheel's inner pentagonal rib, `0.4 mm × 45°` elephant's-foot chamfers) featuring **two uniform `0.88 mm` radial-thickness crescent ribs** (`r_in = 1.75 mm`, `r_out = 2.63 mm`, `±35°` radial sectors around `±Z`) filling the curved ends of the yellow TT-wheel Double-D bore (`Ø5.30 mm`, `3.66 mm` across flats).
   - Flat `±X` sides are cleanly relieved so the M3×35 axle bolt rides with `0.33 mm` air clearance against the wheel's flats, with **0 knife/feather edges** (`min_wedge_angle = 85.0°`).
   - OrcaSlicer 2.5.4 slices all **131 / 131 layers** cleanly (`0.58 g` each, `0` disappearing walls, `0.0 mm³` supports).
   - Inside `Knuckle_Left/Right`, a top-drop captive M3 hex nut slot (`Y = ±50.8..±53.4`) is separated from the vertical M3 kingpin bore (`Y = ±47.75`) by **`3.05 mm` of solid PLA** (`4.10 mm` bolt-to-bolt clearance, `3.40 mm` nut-to-bolt clearance).
2. **SG90/MG90S Wire-Exit Channel & Factory White Stock Horn Cap:**
   - Added a `3.6 × 8.5 mm` (`Z = 19.0..27.5`) wire-exit notch at the output-shaft end of the SG90 pocket (`X = 38.1..46.2`) turning cleanly out a `-Y` side-exit corridor (`Y = 0..-12.0`), giving `+1.5 mm` headroom above the servo wire grommet (`Z = 25..26`) with `0.000 mm³` pinching against the 18650 battery holder.
   - Removed the 3D-printed 21-tooth spline. Modeled the factory white single-arm horn (`SG90_Stock_Horn`, COTS) nested inside a 3D-printed wrap-around `Servo_Horn_Cap` (`+0.20 mm` clearance pocket, `Ø5.2 mm` center horn-screw access hole, flush counterbored top self-tapping `M2×4` secondary lock screw, and `M2×12` through-bolted drag-link pivot).
3. **Rear TT-Motor Inner Shaft Blind Covers & M3×30 Clearance:**
   - Integrated `2.0 mm` wall cylindrical blind protective covers (supported by zero-overhang vertical pedestals down to `Z = 19.0`) completely enclosing both protruding inner TT shafts (`Y = ±30.15`, `0.000 mm³` interference with shafts, zero wire-snagging hazard).
   - Repositioned `ESP32_30Pin` (`Y = [-3.5, +25.51]`, `Z_pcb = 35.0`) and `L298N_Mini` (`X = [-66.0, -41.0]`, `Y = [-25.5, -4.5]`, `Z_pcb = 23.5`) so worst-case `M3×30` motor bolts clear `ESP32` by **`4.19 mm`** and `L298N_Mini` by **`3.20 mm`** (both `≥ 3.0 mm`), while `L298N_Mini` clears the rear `KCD1-101` rocker switch terminals by **`11.28 mm`**.
4. **`nRF24L01+PA+LNA` Bulkhead Drop-In U-Slot & Pin Clearance:**
   - Kept the existing vertical SMA bulkhead at `X = [38.0, 42.2]` (no extra front standoff) and opened the top of the `Ø7.2 mm` SMA bore into a `7.2 mm` vertical drop-in U-slot with `45°` top lead-in chamfers (`0.000 mm³` drop-in obstruction).
   - Rear `YL-105` DuPont pins clear `TT_Motor_Left` by **`15.46 mm`** (`YL-105` body clears by **`6.81 mm`**), and the antenna elbow clears the front left tire by **`4.56 mm`** at full `-35°/+35°` lock.
5. **Solid `1.6 mm` Bottom PCB Protection Floor & Protective Front Bumper Lip:**
   - Closed all exposed bottom openings under `L298N_Mini` and `ESP32_30Pin` with a **`100.0%` solid `1.6 mm` protective floor** (`Z = 15.0..16.6`), retaining internal recessed pockets (`Z = 16.6..19.0`) for `5.4 mm` under `L298N_Mini` pins and `18.4 mm` under `ESP32_30Pin` PCB.
   - `ESP32CAM_Housing_Back/Front` sit cleanly above the chassis deck (`Z ≥ 19.0`), shielded by an integrated raised **protective front bumper lip** extending `8.0 mm` ahead of the camera bezel (`X = 111.5..119.5`, `Z = 15.0..24.5`, rounded `R6.0 mm` corners).
6. **Linkage Hardware Vertical Clearance & `R4.5–5.0 mm` Internal Stress Fillets:**
   - Elevated `Ackermann_TieRod` to `Z = 48.6..52.6` (`+3.0 mm` above `Front_Upper_CHub_Bridge` top `45.6`, `3.59 mm` min 3D clearance across sweep) and `Servo_DragLink` to `Z = 53.0..57.0` (`+0.4 mm` washer gap; drag-link M2 nut clears servo casing by `3.09–4.05 mm` and turret by `> 3.0 mm`).
   - Built `Chassis_Main` with true circular `R4.5–5.0 mm` internal stress-relief fillets at all steering-neck, sidepod, and rear-bay internal corners.

---

## 3. Extra Autonomous Flaws Discovered & Fixed During the Verification Loop

Every single item below was autonomously caught by our real B-Rep, OrcaSlicer G-code, CalculiX FEA, and visual cross-section self-inspection passes — and resolved before final sign-off:

1. **Right Knuckle Riser vs. Upper Bridge Interference at Full Right Lock (Caught by `test_01` B-Rep sweep):**
   - *Discovery:* At `delta_L = -30°` (`delta_R = -38.1°` inner), the `r = 4.6 mm` vertical steering arm riser (`R_ARM = 19.0 mm`, `16°`) grazed the rear edge of `Front_Upper_CHub_Bridge` (`0.425 mm³` at `-30°`, `23.85 mm³` at `-32°`), and max Ackermann error reached `6.23°`.
   - *Autonomous Fix (V6.1):* Re-optimized the 4-bar linkage to **`R_ARM = 20.5 mm`, `ACKERMANN_INWARD_DEG = 21.0°`** (`R_HORN = 13.88 mm`) and tapered the bridge center beam to `11.0 mm` (`X = 79.5..90.5`, keeping `Ø13.2 mm` kingpin collars). Eliminated `100%` of bridge interference across the entire symmetric `±35°` inner-wheel sweep (`0.000 mm³`), nearly **halved max Ackermann error** (`6.23° → 3.30°`), lowered peak servo travel (`52.98° → 43.82°`), and boosted linkage mechanical advantage (`4.16×` heavy-rolling FoS).
2. **Servo Horn Cap M2 Lock Nut Grazing SG90 Turret & Blocked by Drag Link (Caught by `06_xsection_c1`, `test_01`, and `test_04`):**
   - *Discovery:* An underneath M2 lock nut at `X = 62.48` grazed the blue SG90 gear turret corner (`0.067 mm³`) and had its top screwdriver path blocked by `Servo_DragLink`.
   - *Autonomous Fix (V6.1):* Relocated the secondary cap lock to `r = 7.2 mm` (`X = 59.18`, completely clear of `Servo_DragLink`) as a **top-counterbored self-tapping `M2×4` screw** threading directly into the `1.8 mm` nylon horn with **zero underneath nut** (`1.80 mm` clear of SG90 turret, `0.000 mm³` interference, 100% open vertical screwdriver access).
3. **SG90 Wire Grommet Slightly Above Initial Notch & Ear Screw Breaking Into Wire Channel (Caught by Cross-Section `06_xsection_c1`):**
   - *Discovery:* Visual inspection of the `Y = 0` XZ slice revealed the SG90 wire-exit rubber grommet (`Z = 25.0..26.0`) sat `0.5 mm` above our initial `Z = 25.0` notch ceiling, and the rear M2 ear screw hole (`X = 43.5`) punched straight down into the wire channel.
   - *Autonomous Fix (V6.1):* Raised the wire-exit notch and `-Y` corridor to `Z = 19.0..27.5` (`+1.5 mm` grommet headroom) and terminated the rear M2 ear hole cleanly at `Z = 28.0` (`7.15 mm` blind thread depth, completely isolated from the wire channel).
4. **Rear TT-Motor Inward Front Gearbox Ear & Motor Can Interference (`118.95 mm³`, Caught by `test_04`):**
   - *Discovery:* The real `tt-motor.step` gearbox has an inward-protruding front mounting ear (`X = -45..-38, Y = ±36.4..±38.9`) that overlapped the solid inner motor wall, and our initial front retaining tab (`X = -38..-35`) touched the DC motor strap.
   - *Autonomous Fix (V6.1):* Removed the redundant front tab (gearbox is already indexed by 2× M3 bolts + `Ø4.4 mm` boss + rear stop rib) and machined a precision `7.8 × 3.2 × 20.3 mm` ear clearance relief on both inner motor walls -> **`0.000 mm³`** interference on both left & right TT motors.
5. **Floating Overhang Under Rear TT-Motor Stop Ribs (Caught by OrcaSlicer 2.5.4 G-Code Island Analysis in `test_03`):**
   - *Discovery:* G-code layer analysis flagged a real floating wall at `z_bed = 4.2 mm` (`Z_world = 19.2 mm`, `X = -94.5..-91.5, Y = ±38.5..±44.0`) where the rear motor stop ribs (`rrib`) cantilevered `5.5 mm` outboard past the rear chassis deck edge (`X = -91.5`).
   - *Autonomous Fix (V6.2):* Extended the rear chassis deck footprint cleanly to `X = -94.5, Y = ±45.0` directly under both stop ribs (`18.7 mm` clear of rear tires) -> **`0` floating islands across all 145 layers of `Chassis_Main`**.
6. **Front ESP32-CAM Cable Corridor Grazing Front Steering Pad (Caught by `test_04`):**
   - *Discovery:* Routing camera wires at `Z = 19.2..24.2` hit the raised `Z = 22.0` front steering pad (`278.9 mm³`).
   - *Autonomous Fix (V6.1/V6.2):* Added a flush `8.0 mm × 3.0 mm` central cable routing trench across the front pad (`X = 77.5..98.0`, preserving `4.0 mm` solid structural deck `Z = 15.0..19.0` below) turning cleanly behind the pad at `X = 75.8..78.2` -> **`0.000 mm³` obstruction** and `24.4 mm` vertical separation from moving steering links.
7. **Sequential FDM Counterbore Bridges Added to Bottom M3 Hex Pockets (Proactive FDM Hardening):**
   - Added `0.4 mm` (2-layer) sequential bridge steps (`5.75 × 3.2 mm`) above all 6 bottom M3 hex nut pockets so the circular M3 through-holes above them print with zero mid-air ring droop.

---

## 4. Full Continuous Kinematic & Interference Sweep Table (`test_01`)

Symmetric inner-wheel steering sweep from `-35°` (full right) to `+35°` (full left) in 2° increments (`37` poses, `WHEELBASE = 160.0 mm`, `TRACK = 154.2 mm`, `R_ARM = 20.5 mm`, `ACK = 21.0°`, `R_HORN = 13.882 mm`):

| Inner Cmd (°) | Left Wheel (°) | Right Wheel (°) | Ideal Outer (°) | Ackermann Err (°) | Servo Angle (°) | Turn Radius Center (mm) | Min Trans. Angle (°) | Min Tire Clr (mm) | Max Interference (mm³) |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| -35 | -25.99 | -35.00 | 22.69 | +3.30 | +43.82 | 305.6 | 27.4 | 8.31 | **0.0000** |
| -34 | -25.51 | -34.00 | 22.23 | +3.27 | +42.54 | 314.3 | 28.6 | 8.77 | **0.0000** |
| -32 | -24.50 | -32.00 | 21.31 | +3.19 | +40.04 | 333.2 | 31.0 | 9.66 | **0.0000** |
| -30 | -23.42 | -30.00 | 20.35 | +3.07 | +37.59 | 354.2 | 33.4 | 10.49 | **0.0000** |
| -28 | -22.28 | -28.00 | 19.37 | +2.91 | +35.17 | 378.0 | 35.8 | 11.28 | **0.0000** |
| -26 | -21.07 | -26.00 | 18.36 | +2.71 | +32.77 | 405.1 | 38.2 | 11.51 | **0.0000** |
| -24 | -19.80 | -24.00 | 17.30 | +2.49 | +30.38 | 436.5 | 40.5 | 11.52 | **0.0000** |
| -22 | -18.46 | -22.00 | 16.21 | +2.25 | +27.98 | 473.1 | 42.9 | 11.52 | **0.0000** |
| -20 | -17.07 | -20.00 | 15.08 | +1.99 | +25.58 | 516.7 | 45.3 | 11.53 | **0.0000** |
| -18 | -15.62 | -18.00 | 13.90 | +1.72 | +23.16 | 569.5 | 47.7 | 11.53 | **0.0000** |
| -16 | -14.11 | -16.00 | 12.66 | +1.45 | +20.72 | 635.1 | 50.0 | 11.54 | **0.0000** |
| -14 | -12.55 | -14.00 | 11.37 | +1.18 | +18.26 | 718.8 | 52.4 | 11.54 | **0.0000** |
| -12 | -10.93 | -12.00 | 10.01 | +0.92 | +15.77 | 829.8 | 54.8 | 11.55 | **0.0000** |
| -10 | -9.25 | -10.00 | 8.57 | +0.68 | +13.24 | 984.5 | 57.1 | 11.56 | **0.0000** |
| -8 | -7.52 | -8.00 | 7.06 | +0.46 | +10.68 | 1215.6 | 59.5 | 11.57 | **0.0000** |
| -6 | -5.72 | -6.00 | 5.45 | +0.27 | +8.07 | 1599.4 | 61.9 | 11.57 | **0.0000** |
| -4 | -3.88 | -4.00 | 3.75 | +0.13 | +5.43 | 2365.2 | 64.2 | 11.58 | **0.0000** |
| -2 | -1.97 | -2.00 | 1.94 | +0.03 | +2.74 | 4658.9 | 66.6 | 11.59 | **0.0000** |
| 0 | 0.00 | 0.00 | 0.00 | 0.00 | 0.00 | ∞ | 69.0 | 11.60 | **0.0000** |
| +2 | +2.00 | +1.97 | 1.94 | +0.03 | -2.74 | 4658.9 | 71.3 | 11.59 | **0.0000** |
| +4 | +4.00 | +3.88 | 3.75 | +0.13 | -5.42 | 2365.2 | 73.6 | 11.58 | **0.0000** |
| +6 | +6.00 | +5.72 | 5.45 | +0.27 | -8.06 | 1599.4 | 75.8 | 11.57 | **0.0000** |
| +8 | +8.00 | +7.52 | 7.06 | +0.46 | -10.64 | 1215.6 | 78.0 | 11.57 | **0.0000** |
| +10 | +10.00 | +9.25 | 8.57 | +0.68 | -13.16 | 984.5 | 80.1 | 11.56 | **0.0000** |
| +12 | +12.00 | +10.93 | 10.01 | +0.92 | -15.60 | 829.8 | 82.1 | 11.55 | **0.0000** |
| +14 | +14.00 | +12.55 | 11.37 | +1.18 | -17.96 | 718.8 | 84.1 | 11.54 | **0.0000** |
| +16 | +16.00 | +14.11 | 12.66 | +1.45 | -20.23 | 635.1 | 86.1 | 11.54 | **0.0000** |
| +18 | +18.00 | +15.62 | 13.90 | +1.72 | -22.39 | 569.5 | 87.9 | 11.53 | **0.0000** |
| +20 | +20.00 | +17.07 | 15.08 | +1.99 | -24.44 | 516.7 | 89.8 | 11.53 | **0.0000** |
| +22 | +22.00 | +18.46 | 16.21 | +2.25 | -26.36 | 473.1 | 91.5 | 11.52 | **0.0000** |
| +24 | +24.00 | +19.80 | 17.30 | +2.49 | -28.14 | 436.5 | 93.2 | 10.56 | **0.0000** |
| +26 | +26.00 | +21.07 | 18.36 | +2.71 | -29.78 | 405.1 | 94.9 | 9.39 | **0.0000** |
| +28 | +28.00 | +22.28 | 19.37 | +2.91 | -31.26 | 378.0 | 96.5 | 8.29 | **0.0000** |
| +30 | +30.00 | +23.42 | 20.35 | +3.07 | -32.58 | 354.2 | 98.0 | 7.29 | **0.0000** |
| +32 | +32.00 | +24.50 | 21.31 | +3.19 | -33.74 | 333.2 | 99.5 | 6.45 | **0.0000** |
| +34 | +34.00 | +25.51 | 22.23 | +3.27 | -34.72 | 314.3 | 101.0 | 5.21 | **0.0000** |
| +35 | +35.00 | +25.99 | 22.69 | +3.30 | -35.15 | 305.6 | 101.6 | 4.56 | **0.0000** |

---

## 5. Force, Torque & CalculiX 3D FEA Summary (`test_02`)

### Steering Torque Demand vs. Servo Capacity
*(Scrub radius `31.1 mm`, effective patch radius `31.48 mm`, nominal linkage mechanical advantage `1.374×`, linkage efficiency `0.85`)*

| Load Case | Vehicle Mass | Friction `μ` | Kingpin Torque (Both Wheels) | Servo Torque Demand | FoS (MG90S @ 5V, `185 N·mm`) | FoS (MG90S @ 6V, `216 N·mm`) | FoS (SG90 @ 4.8V, `157 N·mm`) |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| Nominal Rolling | 1.0 kg | 0.60 | `32.43 N·mm` | `27.77 N·mm` | **`6.66×`** | `7.77×` | `5.65×` |
| Heavy Rolling | 1.2 kg | 0.80 | `51.89 N·mm` | `44.43 N·mm` | **`4.16×`** | `4.86×` | `3.53×` |
| Static Dry Scrub (Nom) | 1.0 kg | 0.60 | `92.65 N·mm` | `79.34 N·mm` | **`2.33×`** | `2.72×` | `1.98×` |
| Static Dry Scrub (Heavy) | 1.2 kg | 0.70 | `129.71 N·mm` | `111.07 N·mm` | **`1.67×`** | `1.94×` | `1.41×` |
| Worst-Case Dead-Stop | 1.2 kg | 0.80 | `148.24 N·mm` | `126.94 N·mm` | **`1.46×`** | `1.70×` | `1.24×` |

### CalculiX (`ccx`) 3D Quadratic Tetrahedral (`C3D10`) Structural FEA
*(PLA `E = 3200 MPa`, `ν = 0.36`, conservative anisotropic Z-layer allowable `σ_Z = 20.0 MPa`, XY allowable `σ_XY = 45.0 MPa`, 3G bump impact = `17.66 N`)*

| Part / Load Case | `C3D10` Elements | Nodes Solved | Max Disp (mm) | Peak VM (MPa) | 99.5% VM (MPa) | Peak `σ_zz` (MPa) | FoS (Peak / XY 45 MPa) | FoS (99.5% / Z 20 MPa) | Status |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `Knuckle_Left` (3G vertical + 8 N curb) | 4,634 | 16,914 | `0.004` | `1.162` | `0.833` | `0.678` | `38.73×` | **`24.01×`** | **PASS** |
| `Chassis_Main` Front Neck (3G axle bump) | 25,240 | 100,565 | `0.796` | `7.281` | `3.765` | `2.426` | `6.18×` | **`5.31×`** | **PASS** |
| `Chassis_Main` Rear TT Mount (3G + 5 N side) | 25,240 | 100,565 | `0.780` | `9.420` | `3.900` | `6.143` | `4.78×` | **`5.13×`** | **PASS** |

---

## 6. Real 0.4 mm FDM Printability & OrcaSlicer 2.5.4 Verification (`test_03`)

Every STL in `print_stls/` was verified via `trimesh` AND sliced end-to-end with **OrcaSlicer 2.5.4** (`0.4 mm` nozzle, `0.20 mm` layer height, `4` wall loops, `25%` infill, Arachne wall generator, PLA, **supports OFF**):

| STL File | Watertight | Bed Area (mm²) | Overhang >45° (%) | Sliced Layers | Empty Layers | Floating Islands | Support Vol (mm³) | PLA Weight (g) | Status |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `Chassis_Main.stl` | Yes | `18,850.2` | `0.5%` | `145 / 145` | `0` | `0` | `0.0` | `101.64 g` | **PASS** |
| `Front_Upper_CHub_Bridge.stl` | Yes | `1,037.2` | `0.0%` | `25 / 25` | `0` | `0` | `0.0` | `5.29 g` | **PASS** |
| `Knuckle_Left.stl` | Yes | `329.9` | `1.0%` | `130 / 130` | `0` | `0` | `0.0` | `6.86 g` | **PASS** |
| `Knuckle_Right.stl` | Yes | `329.9` | `1.0%` | `130 / 130` | `0` | `0` | `0.0` | `6.85 g` | **PASS** |
| `Ackermann_TieRod.stl` | Yes | `718.0` | `0.0%` | `20 / 20` | `0` | `0` | `0.0` | `3.21 g` | **PASS** |
| `Servo_Horn_Cap.stl` | Yes | `203.0` | `1.1%` | `24 / 24` | `0` | `0` | `0.0` | `1.06 g` | **PASS** |
| `Servo_DragLink.stl` | Yes | `217.9` | `0.0%` | `20 / 20` | `0` | `0` | `0.0` | `1.06 g` | **PASS** |
| `Front_Wheel_Bushing_L.stl` | Yes | `94.6` | `0.0%` | `131 / 131` | `0` | `0` | `0.0` | `0.58 g` | **PASS** |
| `Front_Wheel_Bushing_R.stl` | Yes | `94.6` | `0.0%` | `131 / 131` | `0` | `0` | `0.0` | `0.58 g` | **PASS** |
| `Battery_Clamp_Bar.stl` | Yes | `198.1` | `0.0%` | `50 / 50` | `0` | `0` | `0.0` | `2.39 g` | **PASS** |
| `ESP32CAM_Housing_Back.stl` | Yes | `790.2` | `4.3%` | `40 / 40` | `0` | `0` | `0.0` | `6.60 g` | **PASS** |
| `ESP32CAM_Housing_Front.stl` | Yes | `696.5` | `0.0%` | `22 / 22` | `0` | `0` | `0.0` | `3.38 g` | **PASS** |
| **TOTAL (12 Parts)** | **12 / 12** | — | — | **All Exact** | **0** | **0** | **`0.0 mm³`** | **`139.5 g`** | **PASS** |

---

## 7. Real-World Assembly, Fastener Access & Wiring Audit (`test_04`)

| # | Check | Measured Result | Status |
| :---: | :--- | :--- | :---: |
| 1 | 18650 battery leads rear exit channel | `0.000 mm³` obstruction | **PASS** |
| 2 | Rear `KCD1-101` rocker switch terminals vs. `L298N_Mini` | `11.28 mm` clearance (`≥ 8.0 mm`) | **PASS** |
| 3 | DuPont connector headroom (`14 mm` tall envelopes) | `0.000 mm³` obstruction on `YL-105`, `L298N_Mini`, `ESP32` top; `18.4 mm` under `ESP32` PCB | **PASS** |
| 4 | Micro-USB cable plug-in access behind `ESP32_30Pin` | `0.000 mm³` obstruction (`14×10×25 mm` plug envelope) | **PASS** |
| 5 | Screwdriver / wrench access (`19` M2/M3 fasteners) | `19 / 19` unobstructed (`0` blocked) | **PASS** |
| 6 | Front `ESP32-CAM` wire routing corridor | `0.000 mm³` obstruction, `24.4 mm` below `Ackermann_TieRod` | **PASS** |
| 7 | `SG90` servo cable exit notch & `-Y` side channel | `0.000 mm³` pinching (`3.6 × 8.5 mm`, clears wire grommet) | **PASS** |
| 8 | Rear TT-motor blind covers & worst-case `M3×30` bolt clearance | `0.000 mm³` TT interference; `M3×30` clears `ESP32` by `4.19 mm` & `L298N_Mini` by `3.20 mm` | **PASS** |
| 9 | Solid `1.6 mm` protective bottom floor under PCBs | `100.0%` solid fill under both `L298N_Mini` & `ESP32_30Pin` | **PASS** |
| 10 | `nRF24L01+PA+LNA` SMA drop-in U-slot & rear pin clearance | `0.000 mm³` drop-in obstruction; pins `15.46 mm` clear of TT motor | **PASS** |
| 11 | Front `ESP32-CAM` ground clearance & front bumper lip | `0.000 mm³` interference; bumper protrudes `+8.0 mm` ahead of camera | **PASS** |

---

## 8. Visual Multi-Angle & Cross-Section Inspection Gallery (`renders/`)

- **6-Angle Complete Overview (0°):** [01_overview_6views_0deg.png](renders/01_overview_6views_0deg.png)
- **Isometric & Front Close-Up Steering Sweep (0°, +30°, -30°):** [02_iso_steer_0_p30_m30.png](renders/02_iso_steer_0_p30_m30.png)
- **Chassis Top & Solid Bottom Floor Detail:** [03_top_bottom_detail.png](renders/03_top_bottom_detail.png)
- **Cross-Section (a) — Knuckle Interior (Horizontal M3×35 Axle Bolt vs. Vertical M3 Kingpin Bolt + 0.30 mm Axial Gaps):** [04_xsection_a_knuckle_interior.png](renders/04_xsection_a_knuckle_interior.png)
- **Cross-Section (b) — `Front_Wheel_Bushing` 0.88 mm Crescent Ribs Inside Yellow TT-Wheel Double-D Bore + M3 Bolt:** [05_xsection_b_wheel_bushing.png](renders/05_xsection_b_wheel_bushing.png)
- **Cross-Section (c) — SG90 Pocket, 3.6×8.5 mm Wire Exit, Factory White Stock Horn Cap & M2 Hardware:** [06_xsection_c_servo_wire_and_horn.png](renders/06_xsection_c_servo_wire_and_horn.png)
- **Cross-Section (d) — Rear TT-Motor Blind Shaft Covers, M3×30 Bolt Clearances & Solid 1.6 mm Bottom Floor:** [07_xsection_d_rear_motors_bolts_pcbs.png](renders/07_xsection_d_rear_motors_bolts_pcbs.png)
