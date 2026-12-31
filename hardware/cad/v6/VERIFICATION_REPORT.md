# SteerLink V6 — Engineering & Verification Report (Rev V6.4)

**Design:** `SteerLink_V6` (Rev V6.4 — 100% M3/M4 ≤ 20 mm Countersunk Hardware, Custom 52 mm Front Wheels, Compact ESP32-CAM `5V + GND` Cutout & Under-Chassis Dupont Wire Routing; derived from strictly read-only `v5/`)
**Hardware Inventory Constraint:** Standard **DIN 965 90° Countersunk (flat-head)** screws & hex nuts ONLY in `{M3×10, M3×15, M3×20, M4×10, M4×15, M4×20}` + factory SG90/MG90S bag screws (ONLY for servo ears & white stock horn). **ZERO M2 screws, ZERO bolts > 20 mm, ZERO extra RC hardware.**
**Manufacturing Target:** FDM 3D Printing, 0.4 mm nozzle, 0.20 mm layer height, White PLA/PLA+ (`14` unique STLs / `18` printed pieces total, **`182.2 g` PLA** complete car build, **`0.0 mm³` supports**)
**Verification Status:** **100% PASS (4 / 4 Automated Suites · `8,695` Exhaustive All-Pairs B-Rep Checks across 37 Poses · `4 / 4` CalculiX FEA Solves · `14 / 14` OrcaSlicer STLs · `10 / 10` Assembly, BOM & Wiring Checks)**

---

## 1. Executive Summary of Verified Engineering Metrics

| Domain | Metric | Measured Result | Requirement / Target | Status |
| :--- | :--- | :--- | :--- | :---: |
| **Hardware BOM** | Strict fastener inventory (`DIN 965` 90° CSK ≤ 20 mm + SG90 bag) | **`39` fasteners total** (`0` M2, `0` > 20 mm, min engagement `2.5 mm`) | 100% user inventory | **PASS** |
| **Level Stance** | Front custom 52 mm wheel vs. rear 66 mm TT wheel ground plane | Front `Z = -0.59 mm` · Rear `Z = -0.59 mm` (**`0.000 mm` error**) | `100%` level chassis | **PASS** |
| **Kinematics** | Continuous sweep range (`2°` steps) | `-35°` to `+35°` inner wheel (`37` poses) | `≥ ±30°` to `±35°` | **PASS** |
| **Kinematics** | Max servo horn angle | **`43.82°`** (`-35.15°` L / `+43.82°` R) | `≤ ±65.0°` | **PASS** |
| **Kinematics** | Min linkage transmission angle | **`27.35°`** (zero toggle / dead-center) | `25° – 155°` | **PASS** |
| **Kinematics** | Max Ackermann error (`0°–35°`) | **`1.96°`** (improved from `3.30°` via shorter scrub radius!) | Low scrub error | **PASS** |
| **Kinematics** | Centerline turning radius @ `±30°` | **`341.8 mm`** (scrub radius cut `31.1 → 18.7 mm`, `-40%`!) | Compact turn | **PASS** |
| **3D Interference** | **Exhaustive All-Pairs B-Rep sweep** (printed + COTS + hardware + 2-pin Dupont) | **`0.000 mm³`** across **`8,695`** checked pairs | `0.000 mm³` | **PASS** |
| **3D Clearance** | `Servo_Horn_Cap` vs. `Ackermann_TieRod` Z-separation | **`+7.40 mm`** (`+9.00 mm` to stock horn; `+3.80 mm` above DragLink) | `≥ 2.0 mm` | **PASS** |
| **3D Clearance** | `M3×20` axle bolt & captive M3 nut vs. `M4×20` kingpin bolt | **`2.80 mm`** (bolt) / **`2.90 mm`** (nut) · `2.55 mm` solid PLA wall | `≥ 2.5 mm` | **PASS** |
| **3D Clearance** | Custom front wheel free-spin clearance (`Ø8.0` bore on `Ø7.4` sleeve) | **`0.300 mm`** radial & **`0.300 mm`** axial (zero wheel clamping!) | `0.25–0.30 mm` | **PASS** |
| **3D Clearance** | `ESP32-CAM` 2-pin (`5V + GND`) Dupont (`24 mm` depth) vs. bezel / TieRod / Bridge | Bezel **`0.000 mm³`** · TieRod **`4.75 mm`** · Knuckle **`12.81 mm`** · Bridge **`20.60 mm`** | `0.000 mm³` across `±35°` | **PASS** |
| **3D Clearance** | Custom front wheel vs. Chassis / nRF24 antenna / Clip 1 (`±35°`) | Chassis **`4.79 mm`** · Antenna **`7.39 mm`** · Clip 1 **`18.44 mm`** | `≥ 2.0 mm` | **PASS** |
| **3D Clearance** | `Knuckle_L/R` vs. `Front_Upper_CHub_Bridge` (`-35°` to `+35°`) | **`0.300 mm`** exact across all 37 poses | `≥ 0.25 mm` | **PASS** |
| **Under-Chassis** | `8` Dupont pass-through slots (`≥ 7.5×13.5 mm`) & solid PCB floor | **`8 / 8` unobstructed** · L298N & ESP32 bottom floors **`100.0%` solid** | Zero pinching | **PASS** |
| **Under-Chassis** | `3× Cable_Retainer_Clip` (`26×4.5 mm` bundle tunnel, `M3×10` bolted) | **`9.09 mm`** ground clearance · `0.000 mm³` bundle obstruction | `≥ 8.5 mm` | **PASS** |
| **Steering Torque** | MG90S @ 5.0V (`185 N·mm`) FoS — Heavy rolling (`1.2 kg`, μ=0.8) | **`6.92×`** (`26.73 N·mm` demand; `11.07×` nominal rolling) | `≥ 2.0×` | **PASS** |
| **Steering Torque** | MG90S @ 5.0V FoS — Worst static dry scrub (`1.2 kg`, μ=0.8) | **`2.42×`** (`76.38 N·mm` demand; **`3.88×`** @ `1.0 kg`, μ=0.6) | `≥ 2.0×` | **PASS** |
| **CalculiX FEA** | `4` 3G-impact `C3D10` solves (`Knuckle`, `Front Neck`, `Rear Mount`, `TT Clamp`) | FoS vs. `20 MPa` Z-PLA: **`19.25×` / `4.53×` / `4.61×` / `5.77×`** | `≥ 2.0×` | **PASS** |
| **FDM Slicer** | OrcaSlicer 2.5.4 (`0.4 mm` nozzle, `0.20 mm` layer, supports OFF) | **`14 / 14` STLs PASS** · `0` empty layers · `0` islands · `0.0 mm³` supports | Zero defects | **PASS** |

---

## 2. Exact Fastener & Hardware BOM Table (`test_04` Verified)

### Consolidated Inventory Totals (100% Within User Inventory)

| Fastener Type (DIN 965 90° Countersunk) | Total Qty | Matching Hex Nuts | Notes |
| :--- | :---: | :---: | :--- |
| **M4 × 20 mm** (90° CSK) | **4** | **4× M4 Hex** | Front kingpins (2) & inner bridge standoffs (2) — flush top & bottom |
| **M3 × 20 mm** (90° CSK) | **4** | **4× M3 Hex** | Custom front wheel zero-clamp axles (2) & TieRod-to-knuckle risers (2) |
| **M3 × 15 mm** (90° CSK) | **5** | **5× M3 Hex** | Rear TT-motor top saddle clamps (4) & TieRod-to-DragLink pivot (1) |
| **M3 × 10 mm** (90° CSK) | **22** | **22× M3 Hex** | DragLink-to-horn (1), 18650 (2), LM2596S (2), L298N (1), ESP32 (4), ESP32-CAM (6), Cable Clips (6) |
| **SG90 / MG90S Factory Bag Screws** | **4** | *Self-tap* | Servo mounting ears (2) + factory white single-arm servo horn center & lock (2) |
| **M2 Screws / Bolts > 20 mm** | **0** | **0** | **Strictly eliminated (ZERO M2, ZERO M3×30/35!)** |
| **TOTAL FASTENERS** | **39** | **35 Hex Nuts** | Min verified thread engagement **`2.5 mm`** · Zero bottom protrusion |

### Joint-by-Joint Fastener Schedule

| Joint / Component | Qty | Screw | Nut / Retention | Stack & Engagement Verified |
| :--- | :---: | :---: | :--- | :--- |
| Front Kingpins (`L / R`) | 2 | **M4×20** CSK | Captive bottom M4 hex (`Z=15.0..18.3`) | Flush `Z=35.0..15.0` · `3.2 mm` full M4 nut |
| Front Bridge Inner Standoffs (`L / R`) | 2 | **M4×20** CSK | Captive bottom M4 hex (`Z=15.0..18.3`) | Flush `Z=35.0..15.0` · `3.2 mm` full M4 nut |
| Front Custom Wheel Axles (`L / R`) | 2 | **M3×20** CSK | Captive top-drop M3 hex (`Y=±50.8..53.5`) | Clamps `Wheel_Axle_Sleeve_Cap` dead-tight at `Y=±57.6`; wheel spins free (`0.30 mm` play) |
| `Ackermann_TieRod` ↔ Knuckle Risers | 2 | **M3×20** CSK | Side-entry captive M3 hex (`Z=47.0..49.7`) | Flat-bottomed counterbore on TieRod · `7.4 mm` into riser |
| `Ackermann_TieRod` ↔ `Servo_DragLink` | 1 | **M3×15** CSK | M3 hex below DragLink (`Z=49.2..51.55`) | Clamped flush in TieRod (`Z=62.2`); DragLink pivots on smooth shank |
| `Servo_DragLink` ↔ `Servo_Horn_Cap` | 1 | **M3×10** CSK | M3 hex below HornCap (`Z=45.35..47.75`) | Flat counterbore on DragLink · tip `Z=44.8` (`+3.05 mm` above SG90) |
| Rear `TT_Motor_Clamp_L / R` | 4 | **M3×15** CSK | Side-entry captive M3 hex (`Z=33.5..36.2`) | Bolts straight down into Twin Towers · `3.65 mm` engagement (NO `M3×30`!) |
| `BatteryHolder_2x18650` | 2 | **M3×10** CSK | Captive bottom M3 hex (`Z=15.0..17.6`) | Raised `+4.0 mm` (`Z=23.0`) · flush `Z=25.0..15.0` (`2.5 mm` eng.) |
| `LM2596S` Buck Converter | 2 | **M3×10** CSK | Captive bottom M3 hex (`Z=15.0..17.6`) | Standoffs `Z=23.5` (PCB top `25.1`) · stops at `Z=15.1` (`2.5 mm` eng.) |
| `L298N_Mini` Motor Driver | 1 | **M3×10** CSK | Side-entry captive M3 hex (`Z=18.0..20.7`) | Standoffs `Z=24.0` + corner anti-rotation L-lip · **`100.0%` solid floor below!** |
| `ESP32_30Pin` DevKit Standoffs | 4 | **M3×10** CSK | Side-entry captive M3 hex (`Z=28.5..31.2`) | Standoffs `Z=35.0` · `4.4 mm` engagement |
| `ESP32CAM_Housing_Back` → Chassis | 2 | **M3×10** CSK | Side-entry captive M3 hex (`Z=20.8..23.5`) | Flush CSK up from chassis bottom `Z=15.0` · `4.0 mm` engagement |
| `ESP32CAM_Housing_Front` → `Back` | 4 | **M3×10** CSK | Side-entry captive M3 hex (`X=101.6..104.2`) | Flush CSK from front `X=111.5` at `(Y=±18.5, Z=32 & 65)` clear of cutout |
| `Cable_Retainer_Clip` (`×3` bars) | 6 | **M3×10** CSK | Captive top M3 hex (`Z=18.2..21.5`) | Flush CSK up from `Z=13.0` at `X = +62, +18, -24`, `Y = ±19.0` |
| `SG90 / MG90S` Ears + White Horn | 4 | **SG90_BAG** | Self-tapping into PLA / spline | Rear ear stops at `Z=28.0` (above wire channel); lock at `r=6.2 mm` |

---

## 3. V6.4 Engineering Upgrades & Autonomous Flaws Caught and Fixed

### Core V6.4 Redesigns
1. **Zero-Clamp Custom Lightweight 52 mm Front Wheels (`Front_Wheel_Custom.stl` ×2 + `Wheel_Axle_Sleeve_Cap.stl` ×2):**
   - `OD = 52.0 mm`, `width = 13.6 mm`, `9.0 × 0.8 mm` 45°-walled circumferential rubber-band grip groove (prints flat with 0 supports), 5 lightweight spokes, and inset hub cutting scrub radius by **40%** (`31.1 → 18.7 mm`) — boosting worst-case static MG90S torque FoS from `1.46×` to **`2.42×`** and cutting Ackermann error from `3.30°` to **`1.96°`**.
   - Stationary `Wheel_Axle_Sleeve_Cap` (`Ø7.4 mm` journal + `Ø12.0 mm` outer CSK cap) clamps dead-tight onto the knuckle's `1.6 mm` spacer boss (`Y = ±57.6`) using a flush `M3×20` CSK bolt into a captive M3 hex nut (`2.55 mm` solid PLA wall to the vertical `M4×20` kingpin bore), while the wheel's `Ø8.0 mm` hub spins freely with **`0.30 mm` radial and axial play**.
2. **Removable Rear TT-Motor Top Saddle Clamps (`TT_Motor_Clamp_L / R`, 2× `M3×15` CSK each):**
   - Eliminated `M3×30` long bolts completely. Each clamp bolts straight down into twin towers (`X = -95.2, Y = ±48.4` & `X = -53.0, Y = ±35.0`) with an outer gearbox retention hook lip (`X = -56.0..-47.0`, `Y = ±58.0..±60.4`) and retains the `2.0 mm` blind inner shaft covers.
3. **Compact `ESP32-CAM` 2-Pin (`5V + GND`) Dupont Cutout:**
   - Verified pin locations directly on `ESP32_CAM.step` via Flash LED (`solid 192`, `Y=+11.32`), RST button (`solid 101`), and AMS1117 (`solid 109`): **`5V (VIN)` at `(105.25, +11.43, 59.42)`** and **`GND` at `(105.25, +11.43, 56.88)`**.
   - Cut a dedicated rear bezel notch (`Y = [7.4, 15.3]`, `Z = [52.9, 63.4]`, `≥ 2.65 mm` margin on all 4 sides of a `2.6×5.1 mm` 2-pin Dupont housing). Verified full `24 mm` plug + wire-bend envelope (`X = 81.25..105.25`) clears `Ackermann_TieRod` (`4.75 mm`), `Knuckle_Left` (`12.81 mm`), and `Front_Upper_CHub_Bridge` (`20.60 mm`) across all `±35°` poses.
4. **Under-Chassis Dupont Jumper Routing (`8` Chamfered Slots + `3× Cable_Retainer_Clip`):**
   - Added 8 chamfered pass-through slots (`≥ 7.5 × 13.5 mm`, accepting uncut `2.54 mm` Dupont plastic housings) adjacent to all 7 module header zones while maintaining **`100.0%` solid `1.6 mm` bottom floor** directly under bare `L298N_Mini` and `ESP32_30Pin` PCBs.
   - Added 3 identical `M3×10`-bolted under-chassis `Cable_Retainer_Clip` bars (`X = +62, +18, -24`, `Y = ±19.0`) enclosing a continuous `26 × 4.5 mm` jumper-cable tunnel at **`9.09 mm` ground clearance**, while `Chassis_Main` prints **100% flat on `Z = 0` (`17,879.3 mm²` bed contact) with ZERO supports**.

### Autonomous Flaws Caught & Fixed During V6.4 Verification Loop
1. **`Part.makeLoft` B-spline sliver (`Z = 14.9`) on `Chassis_Main` slots** caused `0.0 mm²` bed contact in `test_03` and CalculiX mesh failure in `test_02` → Replaced with 100% analytic planar 45° chamfer prisms, restoring exact `Z_bed = 0.00 mm` (`17,879.3 mm²` bed area) and clean `4 / 4` CalculiX C3D10 solves.
2. **`TT_Motor_Clamp_L/R` outer hook lip (`X = -47..-40`) clipped the TT motor's outer mounting ear (`28.33 mm³`)** → Shifted hook lip to `X = -56.0..-47.0` (`0.000 mm³` TT overlap, `4.20 mm` clear of rear wheel rim).
3. **`Cable_Retainer_Clip_3` (`X = -30`) & battery rear ledge slightly encroached on `slot3` (`0.66 mm³`) & `slot7` (`49.4 mm³`)** → Shifted `Clip_3` to `X = -24.0`, `slot3` to `X = -41.0..-33.5, Y = -21.5..-8.0`, and `slot7` to `X = -46.5..-39.0, Y = 4.2..17.8` (`8 / 8` slots `0.000 mm³` unobstructed).
4. **`L298N_Mini` bottom M3 nut pocket dropped floor fill to `93.03%`** → Raised `L298N_Mini` standoffs `+1.0 mm` (`Z_pcb = 24.0`) with a side-entry captive M3 nut at `Z = 18.0..20.7` (`100.0%` solid `1.6 mm` bottom floor, `M3×10` stops safely at `Z = 15.6`); also raised `LM2596S` `+0.5 mm` (`Z_pcb = 23.5`, `M3×10` stops flush at `Z = 15.1`).
5. **`SG90` secondary horn lock screw (`r = 7.2 mm`) clipped top screwdriver envelope against `Servo_DragLink` (`1.20 mm³`)** → Moved lock screw to `r = 6.2 mm` (`X = 58.18`), achieving `16 / 16` unobstructed screwdriver access.
6. **`Knuckle_L/R` riser came within `0.06 mm` of `Front_Upper_CHub_Bridge` at extreme `±35°` lock** → Tapered bridge center span between bosses from `11.6 mm` to `9.2 mm` (retaining full `Ø11.6 / Ø13.6 mm` M4 CSK bosses), achieving uniform **`0.300 mm`** clearance across all 37 poses (`-35°` to `+35°`).

---

## 4. Real 0.4 mm FDM Printability & OrcaSlicer 2.5.4 Verification (`test_03`)

Every STL in `print_stls/` was audited with `trimesh` AND sliced end-to-end with **OrcaSlicer 2.5.4** (`0.4 mm` nozzle, `0.20 mm` layer height, `4` wall loops, `25%` infill, Arachne wall generator, PLA, **supports OFF**):

| STL File (`print_stls/`) | Print Qty | Watertight | Bed Area (mm²) | Overhang >45° (%) | Sliced Layers | Floating Islands | Supports | PLA / pc (g) | Status |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `Chassis_Main.stl` | ×1 | Yes | `17,879.3` | `1.0%` | `142 / 142` | `0` | `0.0` | `106.68 g` | **PASS** |
| `Front_Upper_CHub_Bridge.stl` | ×1 | Yes | `897.2` | `0.0%` | `19 / 19` | `0` | `0.0` | `3.86 g` | **PASS** |
| `Knuckle_Left.stl` | ×1 | Yes | `346.6` | `0.7%` | `192 / 192` | `0` | `0.0` | `5.91 g` | **PASS** |
| `Knuckle_Right.stl` | ×1 | Yes | `346.6` | `0.7%` | `192 / 192` | `0` | `0.0` | `5.91 g` | **PASS** |
| `Ackermann_TieRod.stl` | ×1 | Yes | `713.8` | `0.0%` | `18 / 18` | `0` | `0.0` | `2.88 g` | **PASS** |
| `Servo_Horn_Cap.stl` | ×1 | Yes | `204.8` | `1.3%` | `17 / 17` | `0` | `0.0` | `0.72 g` | **PASS** |
| `Servo_DragLink.stl` | ×1 | Yes | `252.7` | `0.0%` | `33 / 33` | `0` | `0.0` | `1.23 g` | **PASS** |
| `Front_Wheel_Custom.stl` | **×2** | Yes | `1,075.9` | `0.0%` | `68 / 68` | `0` | `0.0` | `12.37 g` | **PASS** |
| `Wheel_Axle_Sleeve_Cap.stl` | **×2** | Yes | `66.2` | `0.0%` | `66 / 66` | `0` | `0.0` | `0.92 g` | **PASS** |
| `TT_Motor_Clamp_L.stl` | ×1 | Yes | `1,130.2` | `0.0%` | `67 / 67` | `0` | `0.0` | `4.57 g` | **PASS** |
| `TT_Motor_Clamp_R.stl` | ×1 | Yes | `1,130.2` | `0.0%` | `67 / 67` | `0` | `0.0` | `4.57 g` | **PASS** |
| `Cable_Retainer_Clip.stl` | **×3** | Yes | `112.0` | `0.2%` | `40 / 40` | `0` | `0.0` | `1.01 g` | **PASS** |
| `ESP32CAM_Housing_Back.stl` | ×1 | Yes | `978.7` | `17.1%` | `40 / 40` | `0` | `0.0` | `10.40 g` | **PASS** |
| `ESP32CAM_Housing_Front.stl` | ×1 | Yes | `1,167.1` | `6.7%` | `22 / 22` | `0` | `0.0` | `5.86 g` | **PASS** |
| **TOTAL (`14` STLs / `18` pcs)** | **18 pcs** | **14 / 14** | — | — | **All Exact** | **0** | **`0.0 mm³`** | **`182.2 g`** *(166.9 g unique)* | **PASS** |

---

## 5. Force, Torque & CalculiX 3D FEA Summary (`test_02`)

| Part / Load Case | `C3D10` Elements | Nodes Solved | Max Disp (mm) | Peak VM (MPa) | 99.5% VM (MPa) | Peak `σ_zz` (MPa) | FoS (Peak / XY 45 MPa) | FoS (99.5% / Z 20 MPa) | Status |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `Knuckle_Left` (3G vertical `17.66 N` + `8 N` curb) | 4,627 | 50,610 | `0.0067` | `1.722` | `1.039` | `1.003` | `26.13×` | **`19.25×`** | **PASS** |
| `Chassis_Main` Front Neck (3G axle bump `17.66 N`) | 30,617 | 213,603 | `0.8688` | `19.837` | `4.411` | `5.407` | `2.27×` | **`4.53×`** | **PASS** |
| `Chassis_Main` Rear TT Mount (3G + `5 N` side) | 30,617 | 213,603 | `1.1198` | `16.074` | `4.343` | `9.691` | `2.80×` | **`4.61×`** | **PASS** |
| `TT_Motor_Clamp_L` Saddle Clamp (3G upward `17.66 N`) | 3,546 | 19,709 | `0.0820` | `6.581` | `3.469` | `2.889` | `6.84×` | **`5.77×`** | **PASS** |

*Steering Torque FoS (MG90S @ 5.0V `185 N·mm`, Scrub Radius `18.70 mm`, Nominal MA `1.374×`, Eff `0.85`):*
`11.07×` nominal rolling (`1.0 kg`, μ=0.6) · **`6.92×` heavy rolling** (`1.2 kg`, μ=0.8) · **`3.88×` static dry scrub** (`1.0 kg`, μ=0.6) · **`2.42×` worst-case dead-stop** (`1.2 kg`, μ=0.8).

---

## 6. Real-World Assembly, BOM & Wiring Audit (`test_04`)

| # | Check | Measured Result | Status |
| :---: | :--- | :--- | :---: |
| 1 | Strict Hardware Inventory BOM (`DIN 965` M3/M4 ≤ 20 mm + SG90 bag) | `39` fasteners (`0` M2, `0` > 20 mm), min engagement `2.5 mm` | **PASS** |
| 2 | Level Chassis Stance (Custom 52 mm Front vs. 66 mm Rear TT) | Front `Z = -0.59 mm`, Rear `Z = -0.59 mm` (`0.000 mm` error) | **PASS** |
| 3 | `ESP32-CAM` 2-Pin (`5V + GND`) Cutout & PCB Fit | `0.000 mm³` obstruction across `≥ 2.5 mm` margin; `0.000 mm³` PCB clash | **PASS** |
| 4 | All `8` Under-Chassis Dupont Slots & Solid `1.6 mm` PCB Floor | `8 / 8` slots unobstructed; `100.0%` solid floor under L298N & ESP32 | **PASS** |
| 5 | `3× Cable_Retainer_Clip` (`M3×10`) & Ground Clearance | `9.09 mm` ground clearance; `0.000 mm³` `24×4 mm` bundle obstruction | **PASS** |
| 6 | Rear `TT_Motor_Clamp_L / R` (`M3×15`) & Blind Shaft Covers | `0.000 mm³` TT & wheel clash; `4.20 mm` to rim; `9.10 mm` to ESP32; `14.97 mm` to L298N | **PASS** |
| 7 | Rear `KCD1-101` Rocker Switch vs. `L298N_Mini` | `11.18 mm` clearance (`≥ 8.0 mm`) | **PASS** |
| 8 | DuPont `14 mm` Top Headroom & Micro-USB Access | `0.000 mm³` obstruction on `YL-105`, `L298N_Mini`, `ESP32`, Micro-USB | **PASS** |
| 9 | `SG90` Wire Exit Channel & `nRF24` Drop-In SMA U-Slot | `0.000 mm³` pinching / U-slot clash; YL-105 pins `15.46 mm` clear of TT | **PASS** |
| 10 | Screwdriver Access Across Assembly Fasteners | `16 / 16` unobstructed (`0` blocked, including `horn_lock_sg90_bag`) | **PASS** |

---

## 7. Visual Multi-Angle & Cross-Section Inspection Gallery (`renders/`)

- **6-Angle Complete Overview (0° — Level Stance, Custom Front Wheels & Underside Clips):** [01_overview_6views_0deg.png](renders/01_overview_6views_0deg.png)
- **Isometric & Front Close-Up Steering Sweep (0°, +30°, -30°):** [02_iso_steer_0_p30_m30.png](renders/02_iso_steer_0_p30_m30.png)
- **Chassis Top & Solid Bottom Floor (`8` Dupont Slots + `3× M3×10` Retainer Clips):** [03_top_bottom_detail.png](renders/03_top_bottom_detail.png)
- **Cross-Section (a) — Knuckle Interior (`M4×20` Kingpin + Zero-Clamp `M3×20` Axle Sleeve & `2.55 mm` Divider Wall):** [04_xsection_a_knuckle_interior.png](renders/04_xsection_a_knuckle_interior.png)
- **Cross-Section (b) — Custom 52 mm Front Wheel, Rubber-Band Groove & Flush `M3×20` Cap:** [05_xsection_b_custom_front_wheel.png](renders/05_xsection_b_custom_front_wheel.png)
- **Cross-Section (c) — `SG90` Wire Exit, Horn Cap, `M3×10` DragLink & `Ackermann_TieRod` (`+7.40 mm` Z-Gap):** [06_xsection_c_servo_wire_and_horn.png](renders/06_xsection_c_servo_wire_and_horn.png)
- **Cross-Section (d) — Rear TT-Motor Blind Covers, `M3×15` Top Saddle Clamps & `100%` Solid Floor:** [07_xsection_d_rear_motors_bolts_pcbs.png](renders/07_xsection_d_rear_motors_bolts_pcbs.png)
- **ESP32-CAM 2-Pin (`5V + GND`) Cutout Rear Close-Up & `Y = +11.43 mm` XZ Slice (`24 mm` Plug+Wire Envelope):** [08_esp32cam_2pin_dupont_detail.png](renders/08_esp32cam_2pin_dupont_detail.png)
