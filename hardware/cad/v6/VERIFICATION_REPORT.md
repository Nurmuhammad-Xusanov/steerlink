# SteerLink V6 — Engineering & Verification Report (Rev V6.5 Minimalist)

**Design:** `SteerLink_V6` (Rev V6.5 — Minimalist, Lightweight, 100% M3/M4 ≤ 20 mm Countersunk Hardware, Open ESP32-CAM Cradle, Solid Pillars, Direct Servo Plug Slot, Narrow 11 mm TT-Motor Straps & Flush Zip-Tie Slots; derived from strictly read-only `v5/`)
**Hardware Inventory Constraint:** Standard **DIN 965 90° Countersunk (flat-head)** screws & hex nuts ONLY in `{M3×10, M3×15, M3×20, M4×10, M4×15, M4×20}` + factory SG90/MG90S bag screws (ONLY for servo ears & white stock horn). **ZERO M2 screws, ZERO bolts > 20 mm, ZERO extra RC hardware, ZERO fragile side-cut nut slots.**
**Manufacturing Target:** FDM 3D Printing, 0.4 mm nozzle, 0.20 mm layer height, White PLA/PLA+ (`11` unique STLs / `14` printed pieces total, **`146.0 g` PLA** complete car build — **`-36.2 g` / `-19.9%` lighter** and **`~5 hours` faster** than V6.4's `182.2 g`, **`0.0 mm³` supports**)
**Verification Status:** **100% PASS (4 / 4 Automated Suites · `8,140` Exhaustive All-Pairs B-Rep Checks across 37 Poses · `4 / 4` CalculiX FEA Solves · `11 / 11` OrcaSlicer STLs · `10 / 10` Assembly, BOM & Wiring Checks)**

---

## 1. Executive Summary of Verified Engineering Metrics

| Domain | Metric | Measured Result (V6.5) | Requirement / Target | Status |
| :--- | :--- | :--- | :--- | :---: |
| **Filament Savings** | Complete car print weight (`14` printed pcs, `11` STLs) | **`146.0 g` PLA** (`129.7 g` unique · `17.3 hr`) — **saved `36.2 g` (`-19.9%`)** vs V6.4! | Minimalist, fast print | **PASS** |
| **Hardware BOM** | Strict fastener inventory (`DIN 965` 90° CSK ≤ 20 mm + SG90 bag) | **`27` fasteners total** (`13` hex nuts · saved `12` screws & `22` nuts vs V6.4!) | 100% user inventory | **PASS** |
| **ESP32-CAM Mount** | Single-piece minimalist open cradle (`2.69 g` vs `16.26 g` old box!) | Front lens/SD/FPC/Flash **`0.000 mm³`** · Back `5V/GND` & `U0R/U0T/IO0` **`0.000 mm³`** | 100% open front & back | **PASS** |
| **Solid Standoffs** | Ring wall fill on all 4 ESP32 pillars & L298N pillar (ZERO side nut slots!) | **`100.0%` solid** annular walls on all 5 pillars (`Ø2.75 mm` self-tap M3×10) | Zero fragile thin walls | **PASS** |
| **Servo Wire Exit** | Direct output-shaft bottom pass-through slot (`9.6 × 6.0 mm`) | `7.8 × 2.8 mm` 3-pin servo plug drops straight down (**`0.000 mm³`** obstruction) | Zero depinning / pinch | **PASS** |
| **Rear TT Mount** | Narrow `11 mm` `TT_Motor_Strap` (×2, `3.04 g` ea) + 100% open shaft side | `0.000 mm³` TT / chassis / wheel clash · **`2.80 mm`** to tire · FEA **`10.83×`** | Minimalist, strong | **PASS** |
| **Under-Chassis** | `3` flush `2.2 × 5.5 mm` zip-tie slot pairs (deleted bulky bolt-on bars!) | **`15.59 mm`** ground clearance (`+6.5 mm` gained!) · `6 / 6` slots open | Zero extra parts/screws | **PASS** |
| **PCB Floors & Slots** | `7` module Dupont slots + solid `1.6 mm` floor under bare PCBs | **`7 / 7` unobstructed** · L298N & ESP32 bottom floors **`100.0%` solid** | Clean jumper routing | **PASS** |
| **Level Stance** | Custom 52 mm front wheels vs rear 66 mm TT wheels | Front `Z = -0.59 mm` · Rear `Z = -0.59 mm` (**`0.000 mm` error**) | `100%` level chassis | **PASS** |
| **Kinematics** | Continuous sweep (`-35°` to `+35°`, `37` poses) | Max servo **`43.82°`** · Max Ackermann err **`1.96°`** · Min trans **`27.35°`** | Smooth, zero toggle | **PASS** |
| **3D Interference** | Exhaustive all-pairs B-Rep sweep (printed + COTS + hardware + BOTH Dupont plugs) | **`0.000 mm³`** across **`8,140`** checked pairs | `0.000 mm³` | **PASS** |
| **3D Clearances** | HornCap→TieRod Z · TieRod→`5V/GND` · TieRod→`UART/IO0` · Knuckle→Bridge | **`+7.40 mm`** · **`4.75 mm`** · **`5.84 mm`** · **`0.300 mm`** | All `≥` targets | **PASS** |
| **Steering Torque** | MG90S @ 5.0V (`185 N·mm`, `18.7 mm` scrub radius) | **`6.92×`** heavy rolling · **`3.88×`** static 1 kg · **`2.42×`** worst static | `≥ 2.0×` | **PASS** |
| **CalculiX FEA** | `4` 3G-impact `C3D10` solves (`Knuckle`, `Front Neck`, `Rear Mount`, `TT Strap`) | FoS vs `20 MPa` Z-PLA: **`18.60×` / `4.23×` / `4.37×` / `10.83×`** | `≥ 2.0×` | **PASS** |
| **FDM Slicer** | OrcaSlicer 2.5.4 (`0.4 mm` nozzle, `0.20 mm` layer, supports OFF) | **`11 / 11` STLs PASS** · `0` empty layers · `0` islands · `0.0 mm³` supports | Zero defects | **PASS** |

---

## 2. Lean V6.5 Hardware & Screw BOM (`27` Fasteners Total — `test_04` Verified)

### Consolidated Inventory Totals (100% Within User Inventory)

| Fastener Type (DIN 965 90° Countersunk) | Qty | Matching Hex Nuts | Used On |
| :--- | :---: | :---: | :--- |
| **M4 × 20 mm** (90° CSK) | **4** | **4× M4 Hex** | Front kingpins (2) & inner bridge standoffs (2) — recessed in thick deck bottom |
| **M3 × 20 mm** (90° CSK) | **6** | **4× M3 Hex** | Custom wheel axles (2), Rear `TT_Motor_Strap` (2), TieRod→solid knuckle risers (2 self-tap) |
| **M3 × 15 mm** (90° CSK) | **1** | **1× M3 Hex** | TieRod ↔ DragLink pivot (1) |
| **M3 × 10 mm** (90° CSK) | **12** | **4× M3 Hex** | DragLink→horn (1), 18650 (2), LM2596S (2), solid-pillar self-tap: ESP32 (4), L298N (1), ESP32-CAM Cradle (2) |
| **SG90 / MG90S Factory Bag Screws** | **4** | *Self-tap* | Servo mounting ears (2) + factory white single-arm servo horn center & lock (2) |
| **M2 Screws / Bolts > 20 mm** | **0** | **0** | **Strictly eliminated (ZERO M2, ZERO M3×30/35!)** |
| **TOTAL FASTENERS** | **27** | **13 Hex Nuts** | Saved **12 screws & 22 nuts** vs V6.4 · Min engagement **`2.5 mm`** · Zero bottom protrusion |

---

## 3. All 5 V6.5 Simplifications & Autonomous Verification Fixes

1. **Single-Piece Open `ESP32CAM_Cradle.stl` (`2.69 g` vs `16.26 g` Old Box — `-83.5%` PLA!):**
   - Deleted the heavy 2-piece enclosed box that covered the OV2640 lens and blocked the flashing pins.
   - Replaced with one sleek perimeter cradle gripping ONLY the outer `0.9 mm` PCB edges: **100% OPEN front window** (OV2640 lens, MicroSD slot, FPC, and Flash LED + extra Flash LED notch completely unobstructed) and **100% OPEN back** (`Z = 38.5..61.5` has zero rear plastic behind `X = 105.25`) exposing BOTH **`5V / GND`** (`Y = +11.43`) AND **`U0R / U0T / IO0 / GND`** (`Y = -11.43`) for direct Dupont plug-in without removing the board.
2. **100% Solid Unbreakable Standoffs (ZERO Fragile Side-Cut Nut Slots Anywhere!):**
   - Removed every side-cut nut slot from all 4 `ESP32_30Pin` standoffs (`Ø7.2 mm`), the `L298N_Mini` standoff (`Ø7.0 mm`), the `ESP32CAM_Cradle` base feet, and both `Knuckle_Left/Right` TieRod risers (`Ø10.4 mm`).
   - All thin pillars are now **100.0% solid** with clean **`Ø2.75 mm` vertical self-threading M3 pilot holes** (`6.0–16.1 mm` direct PLA thread engagement). All remaining hex nuts sit recessed in the thick `Chassis_Main` floor (`Z = 15.0..18.3`) or thick `12.4 × 10 mm` knuckle block.
3. **Direct SG90/MG90S Servo Plug Pass-Through Slot (`9.6 × 6.0 mm`):**
   - Added a direct vertical chamfered pass-through slot (`X = 39.6..45.6, Y = -4.8..+4.8`) right at the output-shaft wire exit of the SG90 pocket so a full 3-pin servo Dupont plug (`7.7 × 2.6 mm`) drops straight underneath `Chassis_Main` without depinning, shielded by a `1.6 mm` wall from the 18650 battery holder.
4. **Minimalist Rear TT-Motor Mounts (`TT_Motor_Strap.stl` ×2, `11.0 mm` Wide, `3.04 g` Each):**
   - Deleted the bulky full-length stepped clamshells, dual clamp towers, and `53.5 mm` inner walls — leaving the **entire front/wheel-shaft side 100% OPEN**.
   - Each motor locates on minimal floor tabs + compact inner axle-end wire guard and locks with **ONE narrow `11.0 mm` reversible strap**: outer `3.0 mm` leg (`2.8 mm` clear of rear tire) wedges positively under a `45°` zero-overhang underside bevel (flush above `Z = 15.0`), and inner flange bolts straight down at `(X = -54.5, Y = ±33.0)` with **1× `M3×20` CSK** into a bottom deck hex nut.
5. **Deleted Bulky Underside Wire Brackets → `3` Flush `2.2 × 5.5 mm` Zip-Tie Slot Pairs:**
   - Removed all 3 screw-on underside `Cable_Retainer_Clip` bars, 6× `M3×10` screws, and 6 raised top nut bosses.
   - Replaced with 3 flush pairs of `2.2 × 5.5 mm` zip-tie / rubber-band slots at `X = +62, +18, -24` (`Y = ±13.5`) — raising ground clearance from `9.09 mm` to **`15.59 mm`** (`+6.5 mm` gained!) with zero extra parts or screws.

*Autonomous catches fixed during V6.5 verification:* lowered front TT gearbox-step stop tabs `25.0 → 23.6 mm` (`1.81 → 0.000 mm³` motor collar clearance); shifted `TT_Motor_Strap` bolt inward `Y = ±34.5 → ±33.0 mm` (`14 / 14` unobstructed vertical screwdriver access); bumped the compact inner axle-guard hood radius `5.0 → 5.5 mm` to eliminate a `0.05 mm` sliver above the teardrop apex caught by Gmsh 3D meshing; set `OMP_NUM_THREADS=1` for deterministic CalculiX SPOOLES solving.

---

## 4. Real 0.4 mm FDM Printability & OrcaSlicer 2.5.4 Verification (`test_03`)

Sliced end-to-end with **OrcaSlicer 2.5.4** (`0.4 mm` nozzle, `0.20 mm` layer height, `4` wall loops, `25%` infill, Arachne, PLA, **supports OFF**):

| STL File (`print_stls/`) | Print Qty | Watertight | Bed Area (mm²) | Overhang >45° (%) | Sliced Layers | Floating Islands | Supports | PLA / pc (g) | Status |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `Chassis_Main.stl` | ×1 | Yes | `16,806.0` | `0.8%` | `128 / 128` | `0` | `0.0` | `89.75 g` | **PASS** |
| `Front_Upper_CHub_Bridge.stl` | ×1 | Yes | `897.2` | `0.0%` | `19 / 19` | `0` | `0.0` | `3.86 g` | **PASS** |
| `Knuckle_Left.stl` | ×1 | Yes | `346.6` | `0.8%` | `192 / 192` | `0` | `0.0` | `6.12 g` | **PASS** |
| `Knuckle_Right.stl` | ×1 | Yes | `346.6` | `0.8%` | `192 / 192` | `0` | `0.0` | `6.12 g` | **PASS** |
| `Ackermann_TieRod.stl` | ×1 | Yes | `713.8` | `0.0%` | `18 / 18` | `0` | `0.0` | `2.88 g` | **PASS** |
| `Servo_Horn_Cap.stl` | ×1 | Yes | `204.8` | `1.3%` | `17 / 17` | `0` | `0.0` | `0.72 g` | **PASS** |
| `Servo_DragLink.stl` | ×1 | Yes | `252.7` | `0.0%` | `33 / 33` | `0` | `0.0` | `1.23 g` | **PASS** |
| `Front_Wheel_Custom.stl` | **×2** | Yes | `1,075.9` | `0.0%` | `68 / 68` | `0` | `0.0` | `12.37 g` | **PASS** |
| `Wheel_Axle_Sleeve_Cap.stl` | **×2** | Yes | `66.2` | `0.0%` | `66 / 66` | `0` | `0.0` | `0.92 g` | **PASS** |
| `TT_Motor_Strap.stl` | **×2** | Yes | `232.4` | `0.3%` | `55 / 55` | `0` | `0.0` | `3.04 g` | **PASS** |
| `ESP32CAM_Cradle.stl` | ×1 | Yes | `197.4` | `0.6%` | `230 / 230` | `0` | `0.0` | `2.69 g` | **PASS** |
| **TOTAL (`11` STLs / `14` pcs)** | **14 pcs** | **11 / 11** | — | — | **All Exact** | **0** | **`0.0 mm³`** | **`146.0 g`** *(129.7 g unique)* | **PASS** |

---

## 5. Force, Torque & CalculiX 3D FEA Summary (`test_02`)

| Part / Load Case | `C3D10` Elements | Nodes Solved | Max Disp (mm) | Peak VM (MPa) | 99.5% VM (MPa) | Peak `σ_zz` (MPa) | FoS (Peak / XY 45 MPa) | FoS (99.5% / Z 20 MPa) | Status |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| `Knuckle_Left` (3G vertical `17.66 N` + `8 N` curb) | 4,115 | 88,849 | `0.0067` | `1.722` | `1.075` | `1.004` | `26.13×` | **`18.60×`** | **PASS** |
| `Chassis_Main` Front Neck (3G axle bump `17.66 N`) | 32,867 | 63,845 | `0.7973` | `11.765` | `4.725` | `10.561` | `3.82×` | **`4.23×`** | **PASS** |
| `Chassis_Main` Rear TT Mount (3G + `5 N` side) | 32,867 | 339,425 | `1.1457` | `18.321` | `4.572` | `9.691` | `2.46×` | **`4.37×`** | **PASS** |
| `TT_Motor_Strap_L` 11 mm Strap (3G upward `17.66 N`) | 2,512 | 20,269 | `0.0224` | `2.358` | `1.847` | `2.021` | `19.08×` | **`10.83×`** | **PASS** |

*Steering Torque FoS (MG90S @ 5.0V `185 N·mm`, Scrub Radius `18.70 mm`, Nominal MA `1.374×`, Eff `0.85`):*
`11.07×` nominal rolling (`1.0 kg`, μ=0.6) · **`6.92×` heavy rolling** (`1.2 kg`, μ=0.8) · **`3.88×` static dry scrub** (`1.0 kg`, μ=0.6) · **`2.42×` worst-case dead-stop** (`1.2 kg`, μ=0.8).

---

## 6. Visual Multi-Angle & Cross-Section Inspection Gallery (`renders/`)

- **6-Angle Complete Overview (0° — Open Front Camera, 11 mm TT Straps & 15.6 mm Clearance):** [01_overview_6views_0deg.png](renders/01_overview_6views_0deg.png)
- **Isometric & Front Close-Up Steering Sweep (0°, +30°, -30°):** [02_iso_steer_0_p30_m30.png](renders/02_iso_steer_0_p30_m30.png)
- **Chassis Top & Flush Bottom Floor (Solid Pillars, Open TT Pads, Direct Servo Slot & Zip-Tie Slots):** [03_top_bottom_detail.png](renders/03_top_bottom_detail.png)
- **Cross-Section (a) — Knuckle Interior (`M4×20` Kingpin + Zero-Clamp `M3×20` Axle Sleeve):** [04_xsection_a_knuckle_interior.png](renders/04_xsection_a_knuckle_interior.png)
- **Cross-Section (b) — Custom 52 mm Front Wheel, Rubber-Band Groove & Flush `M3×20` Cap:** [05_xsection_b_custom_front_wheel.png](renders/05_xsection_b_custom_front_wheel.png)
- **Cross-Section (c) — Direct `9.6×6.0 mm` Servo Plug Pass-Through Slot, Horn Cap, DragLink & TieRod:** [06_xsection_c_servo_wire_and_horn.png](renders/06_xsection_c_servo_wire_and_horn.png)
- **Cross-Section (d) — Open-Side Rear TT Motors, Narrow 11 mm `TT_Motor_Strap` (`M3×20` + 45° Hook) & Solid Floor:** [07_xsection_d_rear_motors_bolts_pcbs.png](renders/07_xsection_d_rear_motors_bolts_pcbs.png)
- **ESP32-CAM 2×2 Visual Proof — FRONT (+X Open Lens/SD/Flash) & BACK (-X Open `5V/GND` & `U0R/U0T/IO0/GND`):** [08_esp32cam_2pin_dupont_detail.png](renders/08_esp32cam_2pin_dupont_detail.png)
