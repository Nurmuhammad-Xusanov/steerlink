# SteerLink V6.9 — Real 66 mm TT Front Wheels, Screwless Press-Fit Hubs & Longer Front

**Status:** **100% PASS (4 / 4 Automated Test Suites — Zero Interference, Zero Supports, Zero Floating Islands)**  
**Build Target:** `hardware/cad/v6/` (preserves all V6.8 Ender-3 optimizations; `hardware/cad/v5/` untouched)  
**Printer Profile:** 0.4 mm nozzle, 0.2 mm layer height, 4 walls, Arachne, PLA/PLA+, **0 supports** (`OrcaSlicer 2.5.4`)  
**Total Printed Car:** **12 pieces** (`10` unique flat-bed STLs) — **`103.4 g` PLA total** (`102.6 g` unique + 2nd shaft `0.63 g` + 2nd C-clip `0.21 g`), fits straight on a **`220 × 220 mm` Ender 3 bed** (`219.8 mm` chassis length).

---

## 1. Key V6.9 Upgrades (Over V6.8)

1. **Longer Front Chassis (`+11.0 mm`, `X_AXLE_FRONT = 96.0 mm`, `Wheelbase = 171.0 mm`):**
   - Shifted front steering axle, knuckles, bridge, and sunk SG90 servo forward by `+11.0 mm` (`ESP32CAM_Cradle` shifted `+8.5 mm`, total chassis length **`219.8 mm ≤ 220 mm`**).
   - Real **66 mm × 25.8 mm yellow TT front wheel** clears the nRF24L01+PA+LNA antenna by **`8.77 mm` at `+35°` extreme lock** (`~11.3 mm` at `+30°`), clears `Chassis_Main` by **`12.71 mm`**, and clears `ESP32CAM_Cradle` by **`33.23 mm`**.
   - Added two sleek `2.8 × 5.2 mm` front-neck perimeter stiffening rails (`X = 34.0..91.0, Y = ±20.6..±23.4, Z = 19.0..24.2`) that cut 3G front-neck FEA deflection in half (`2.26 mm → 1.19 mm`, `FoS = 4.06×`).
2. **100% Level Front & Rear Stance with Real 66 mm TT Wheels (`Z_AXLE_FRONT = 32.41 mm`):**
   - Front 66 mm TT wheels (`Z_min = -0.59 mm`) match rear 66 mm TT wheels (`Z_min = -0.59 mm`) with **`0.000 mm` level error** and **`15.59 mm`** ground clearance front & rear.
   - Front track (`155.6 mm`, `Y = ±64.9..±90.7`) matches rear track (`153.2 mm`, `Y = ±63.7..±89.5`) within `1.2 mm` per side.
3. **ZERO-SCREW Tight Press-Fit TT Wheel Hub (`Front_Wheel_PressFit_Shaft.stl` ×2 + `Axle_Retainer_Clip.stl` ×2):**
   - Eliminates both front axle bolts (`M3×20` count drops by 2 → **21 total screws** across the entire car).
   - **`Front_Wheel_PressFit_Shaft.stl` (×2, `0.63 g`):** Prints **100% flat on `Z = 0`** (`18 × 0.20 mm` layers = `3.60 mm`, 100% horizontal XY fibers = `45 MPa` strength, `0.0%` overhangs). Its `23.8 mm` long `5.42 × 3.60 mm` Double-D stem press-fits tightly into the yellow TT wheel's Double-D bore (`0` screws, `0` glue).
   - **Dual-Land Free-Spinning Knuckle Bearing:** `Knuckle_Left/Right`'s stepped bearing housing (`Z_axle = 32.41 mm`, `1.95 mm` solid 5-perimeter roof) cradles BOTH the yellow TT wheel's **`Ø11.24 mm` ABS hub** (in a `Ø11.80 mm` counterbore, `0.28 mm` radial / `0.30 mm` axial play) AND the shaft journal (`Ø5.85 mm` bore on both sides of the C-clip slot).
   - **`Axle_Retainer_Clip.stl` (×2, `0.21 g`):** Drops into the knuckle's top slot and snaps onto the shaft's `Ø3.60 mm` round groove (`Ø4.10 mm` clip bore = `0.25 mm` free-spin play) — wheel spins freely, cannot slide off, and pops off in 2 seconds without tools.

---

## 2. Final Strict Screw BOM (21 Screws — ZERO Axle Screws, ZERO M2/M4)

| # | Joint / Component | Qty | Fastener Spec | Retention / Mate | Min Bite |
|---:|---|---:|---|---|---:|
| 1 | Front Kingpins (2-pivot C-hub) | **2** | `M3×20` DIN 965 CSK | M3 Hex nut (deck bottom) | `2.6 mm` |
| 2 | ESP32 DevKit (4× 12 mm pillars) | **4** | `M3×20` DIN 965 CSK | M3 Hex nut (deck bottom) | `2.5 mm` |
| 3 | `Ackermann_TieRod` ↔ Low Knuckle Arms | **2** | `M3×15` DIN 965 CSK | Self-tap `Ø2.75 mm` solid PLA | `11.7 mm` |
| 4 | `Servo_DragLink` ↔ `Ackermann_TieRod` | **1** | `M3×15` DIN 965 CSK | M3 Hex nut (under TieRod) | `3.2 mm` |
| 5 | `Servo_DragLink` ↔ `Servo_Horn_Cap` (UP) | **1** | `M3×10` DIN 965 CSK | M3 Hex nut (on top) | `3.5 mm` |
| 6 | Flat 2×18650 Battery Holder | **2** | `M3×10` DIN 965 CSK | M3 Hex nut (deck bottom) | `6.0 mm` |
| 7 | LM2596S Buck Converter (2× 3 mm posts) | **2** | `M3×10` DIN 965 CSK | M3 Hex nut (deck bottom) | `2.5 mm` |
| 8 | L298N Mini (1× 3 mm pillar + rear wall) | **1** | `M3×10` DIN 965 CSK | M3 Hex nut (deck bottom) | `2.5 mm` |
| 9 | `ESP32CAM_Cradle` → `Chassis_Main` (UP) | **2** | `M3×10` DIN 965 CSK | Self-tap `Ø2.75 mm` solid PLA | `6.0 mm` |
| 10 | SG90/MG90S Ears (2) + White Horn (2) | **4** | `SG90_BAG` factory | Self-tap (servo bag screws) | `3.0 mm` |
| 11 | Rear TT-Motor 2-Sided Vertical Tabs (L/R) | **4** | **Zip-ties OR `M3×25/30`** | Zip-tie OR inner M3 Hex | `3.0 mm` |

---

## 3. Automated Test Suite Results (4 / 4 PASS)

- **Suite 1 — 37-Pose Kinematics & Exhaustive B-Rep Interference (`test_01`):** **PASS** (`11,618` pairs checked, **`0` hits / `0.000 mm³`**; `max_servo = 35.17°`, `max_ack_err = 2.96°`, `horncap_vs_tierod_Z = 2.35 mm`, `wheel_L_vs_nrf_antenna = 8.77 mm` @ `+35°`, `wheel_L_vs_chassis = 12.71 mm`, `tierod_vs_bridge = 5.04 mm`).
- **Suite 2 — Steering Torque & CalculiX C3D10 FEA (`test_02`):** **PASS**
  - MG90S @ 5V torque FoS (`R_scrub = 31.8 mm`): **`3.39×`** heavy rolling (`1.2 kg, μ=0.8`), **`1.90×`** static dry (`1.0 kg, μ=0.6`).
  - 3G Impact CalculiX FEA (vs `20 MPa` PLA Z-layer): `Knuckle_Left` `0.0176 mm` / **`14.74×`**, `Chassis Front Neck` `1.1876 mm` / **`4.06×`**, `Chassis Rear TT Tabs` `0.9331 mm` / **`4.70×`**, `Front Upper Bridge` `0.4361 mm` / **`3.13×`**.
- **Suite 3 — 0.4 mm FDM Printability & OrcaSlicer 2.5.4 (`test_03`):** **PASS** (**10/10 STLs watertight**, `0.0%–1.4%` overhangs, **0 supports**, **0 floating islands**, **`102.6 g` unique / `103.4 g` complete 12-piece car**, `14.1 hr`).
- **Suite 4 — Assembly, BOM & Wiring Audit (`test_04`):** **PASS** (**10/10 checks**: `21` screws, `0.000 mm` level error, `219.8 mm` chassis length, `15.59 mm` ground clearance, 100% open ESP32-CAM, direct servo plug slot + 7 Dupont slots, closed `Ø6.6 mm` SMA bulkhead, `12/12` screwdriver access).
