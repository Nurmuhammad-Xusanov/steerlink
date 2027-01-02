# steerlink

RC car driven by a PXN V10 Ultra steering wheel. Started as a follow-up to [steerduino](https://github.com/Nurmuhammad-Xusanov/steerduino), now running on an ESP32, nRF24L01+PA+LNA, and ESP32-CAM inside a 3D-printable V6 chassis designed for an Ender 3 (0.4 mm nozzle, PLA, no supports).

## Repository layout

- `hardware/cad/v6_tt_front/` - latest lightweight V6 chassis for four stock 66 mm TT motor wheels (89.1 g PLA total)
- `hardware/cad/v6/` - V6.9 longer-front chassis for four 66 mm TT wheels with screwless press-fit hubs and snap-in C-clips (103.4 g PLA)
- `hardware/cad/v5/` - earlier V5 chassis, STLs, and CalculiX/Gmsh FEA report (`v5/fea/FEA_REPORT.md`)
- `firmware/rx/` - ESP32 controller (FreeRTOS, SG90 steering, L298N PWM, ultrasonic AEB, failsafe, SSD1306 OLED)
- `firmware/cam/` - ESP32-CAM MJPEG stream on its own AP
- `protocol/` - binary packet format and CRC8 (C header + Python)
- `pc/` - Python serial bridge and protocol test script
- `wokwi.toml`, `diagram.json` - Wokwi sim setup

## CAD versions

There are two active V6 builds in `hardware/cad/`, plus reference images of the custom 52 mm printed front-wheel build (`1b2b144`) if you prefer printed front wheels over four TT wheels.

| Variant | Folder / commit | Front wheels | Wheelbase / length | Front hub mechanism | Full car PLA (eSUN PLA Basic) |
| :--- | :--- | :--- | :---: | :--- | :---: |
| V6 TT-Front (lightweight) | `hardware/cad/v6_tt_front/` | 4x 66 mm yellow TT | 160 mm / 217.5 mm | Printed `TT_Front_Wheel_Ftulka` + tangential M3x15 lock screw | **89.1 g** (3-wall chassis, 4-wall small parts) / 98.7 g (all 4-wall) |
| V6.9 TT-Front (screwless) | `hardware/cad/v6/` | 4x 66 mm yellow TT | 171 mm / 219.8 mm | Press-fit Double-D shaft + snap-in C-clip (no axle screws) | **103.4 g** (all 4-wall) |
| V6 Custom front wheels | git commit `1b2b144` | 2x 52 mm printed + 2x 66 mm TT | 160 mm / 217.5 mm | M3x20 CSK axle + printed `Wheel_Axle_Sleeve_Cap` | ~112 g (all 4-wall) |

All three keep a level stance (`15.6 mm` ground clearance), fit on a 220 x 220 mm Ender 3 bed, and slice with zero supports in OrcaSlicer 2.5.4.

## V6 TT-Front (lightweight, 4x 66 mm TT wheels)

This is the current default build in `hardware/cad/v6_tt_front/`. It uses the same cheap 66 mm yellow TT wheels on all four corners so you do not have to print front tires or hunt for matching O-rings.

![SteerLink V6 TT-Front six-view overview](hardware/cad/v6_tt_front/renders/01_overview_6views.png)

Each front wheel slips onto a printed `TT_Front_Wheel_Ftulka` with a standard 5.20 x 3.56 mm Double-D drive post (21 mm engagement). The ftulka runs inside a 10.6 mm bore in `Knuckle_TT_Left/Right` with 0.3 mm radial clearance, and a tangential M3x15 screw passes through a groove in the journal so the wheel cannot pull off while spinning freely.

![SteerLink V6 TT-Front hub cross-section](hardware/cad/v6_tt_front/renders/04_tt_ftulka_xsection.png)

The deck has weight-relief cutouts under the LM2596S, between the motor driver and power switch, and under the flat TT motor beds, plus a front battery wire notch. The YL-105 nRF adapter slides in from the side on a 3 mm elevated channel that clears the downward solder pins, and the 3 mm SMA wall clamps the antenna base when you tighten the nut.

![SteerLink V6 TT-Front lightweight chassis top and bottom](hardware/cad/v6_tt_front/renders/03_chassis_lightweight.png)

Steering sweep at 0 deg, +30 deg left, and -30 deg right:

![SteerLink V6 TT-Front Ackermann steering sweep](hardware/cad/v6_tt_front/renders/02_steering_sweep.png)

### Print settings (Ender 3, 0.4 mm nozzle, eSUN PLA Basic)

- `Chassis_Main.stl` (63.3 g, ~8 h 40 m): 0.20 mm layer height, 3 walls, 4 top/bottom layers, 18% Gyroid infill, no supports.
- Remaining 9 pieces (`TT_Front_Wheel_Ftulka.stl` printed twice, 25.8 g combined, ~3 h 50 m): 0.20 mm layer height, 4 walls, 5 top/bottom layers, 25% infill, no supports. Add a 5 mm outer brim on `TT_Front_Wheel_Ftulka` and `ESP32CAM_Cradle` because both print tall on a small footprint.
- Total print is 89.1 g of PLA (~92 g with brims and purge lines) in about 12 h 30 m. Print at 210 C nozzle / 60 C bed with 100% part cooling from layer 2.

## V6.9 screwless TT hub and V6 custom front-wheel editions

If you want to drop the two front axle retention screws completely, `hardware/cad/v6/` stretches the front nose by 11 mm (171 mm wheelbase) and swaps the ftulka for a flat-printed Double-D press-fit shaft held by a snap-in PLA C-clip (`21` screws across the whole car).

![SteerLink V6.9 screwless TT hub cross-section](hardware/cad/v6/renders/04_xsection_a_knuckle_interior.png)

![SteerLink V6.9 Ackermann steering sweep](hardware/cad/v6/renders/02_iso_steer_0_p30_m30.png)

If you want narrower printed front wheels (`52 mm` OD with a groove for rubber bands or TPU treads) instead of front TT wheels, the V6 custom-wheel build is preserved in git history (`1b2b144`):

![SteerLink V6 custom printed front-wheel overview](hardware/cad/v6/renders/v6_custom_wheel_overview.png)

![SteerLink V6 custom printed front-wheel steering sweep](hardware/cad/v6/renders/v6_custom_wheel_steering.png)

## Simulation results

### Ackermann steering and clearance

Both V6 TT editions were swept from -35 deg to +35 deg inner wheel angle using exact 4-bar linkage geometry and OpenCASCADE B-Rep collision checks.

| Metric | V6 TT-Front (`v6_tt_front/`) | V6.9 Screwless (`v6/`) |
| :--- | :---: | :---: |
| Steering range (inner wheel) | -35 deg to +35 deg | -35 deg to +35 deg |
| Turning radius at 30 deg / 35 deg | 358 mm / 310 mm | 374 mm / 322 mm |
| B-Rep interference volume across sweep | 0.00 mm3 | 0.00 mm3 (11,618 pairs) |
| Min tie-rod to nRF24 antenna gap | 8.34 mm (at -15 deg) | > 8.5 mm |
| Min front-left wheel to nRF24 antenna gap | 9.45 mm (+30 deg) / 6.22 mm (+35 deg) | ~11.3 mm (+30 deg) / 8.77 mm (+35 deg) |

Keep the SMA antenna vertical or angled slightly backward; folding it horizontally forward will put it in the path of the tie-rod.

### Structural FEA (CalculiX `ccx` + Gmsh `C3D10`)

Static 3G single-axle bump loads (`17.66 N` for a `1.2 kg` car) were solved with quadratic `C3D10` meshes using conservative eSUN PLA Basic FDM properties ($E = 2800\text{ MPa}$, $\nu = 0.35$, XY allowable $45\text{ MPa}$, Z-layer allowable $20\text{ MPa}$).

| Build & Part | Load case | Max disp. | Peak / p99.5 von Mises | FoS (XY 45 MPa, peak) | FoS (Z 20 MPa, p99.5) |
| :--- | :--- | :---: | :---: | :---: | :---: |
| `v6_tt_front` `Chassis_Main` (lightweight) | 17.66 N front neck 3G bump | 1.34 mm | 16.68 / 6.14 MPa | 2.70x | 3.26x |
| `v6_tt_front` `Chassis_Main` (lightweight) | 17.66 N rear TT tabs + 5 N side | 1.01 mm | 10.59 / 4.47 MPa | 4.25x | 4.48x |
| `v6_tt_front` `Knuckle_TT_Left` | 17.66 N bump + 8 N curb hit | 0.018 mm | 4.14 / 1.55 MPa | 10.87x | 12.90x |
| `v6_tt_front` `Front_Upper_CHub_Bridge` | 8.83 N bump + 8 N lateral | 0.48 mm | 16.08 / 6.42 MPa | 2.80x | 3.11x |
| `v6` (V6.9) `Chassis_Main` | 17.66 N front neck 3G bump | 1.19 mm | 13.00 / 4.93 MPa | 3.46x | 4.06x |
| `v6` (V6.9) `Knuckle_Left` | 17.66 N bump + 8 N curb hit | 0.018 mm | 2.38 / 1.36 MPa | 18.88x | 14.74x |

Full V6.9 verification numbers live in [`hardware/cad/v6/VERIFICATION_REPORT.md`](hardware/cad/v6/VERIFICATION_REPORT.md), and the earlier V5 FEA report is in [`hardware/cad/v5/fea/FEA_REPORT.md`](hardware/cad/v5/fea/FEA_REPORT.md).

### Steering servo torque

With a 1.0 kg car rolling on dry floor ($\mu = 0.6$), steering demands about `34 N-mm` at the servo shaft (`4.6x` margin on an SG90 at 4.8 V, `5.4x` on an MG90S at 5 V). Stationary dry steering on high-grip rubber ($\mu = 0.8$, 1.2 kg) reaches `156 N-mm`, right at an SG90's limit (`1.01x`), so an MG90S or powering the servo directly from the LM2596S 5 V rail (not the ESP32 5 V pin) gives noticeably crisper steering and avoids brownouts.

## Building and simulating firmware

Firmware builds with PlatformIO:

```bash
pio run -d firmware/rx
```

To run it in Wokwi, open the folder in VS Code with the Wokwi extension and start the simulator (`wokwi.toml` points straight to the built `.bin` / `.elf`).

In the sim:
- Joystick drives steering (`HORZ`) and throttle (`VERT`). Click the stick to switch between `SIM` and `SERIAL` mode.
- Slide switch on GPIO 23 arms/disarms the motors (LOW = armed).
- HC-SR04 caps speed and beeps under 60 cm, then hard-brakes under 25 cm.
- Serial monitor runs at 115200. Send `HELP` for commands (`S:15`, `T:60`, `LIGHT:1`, `HORN:1`, `STOP`, `STATUS`).

## Wiring (ESP32)

```
SG90 / MG90S servo -> GPIO 13 (power directly from LM2596S 5V rail, common GND)
L298N left         -> ENA 25, IN1 26, IN2 27
L298N right        -> ENB 32, IN3 14, IN4 33
HC-SR04            -> TRIG 5, ECHO 18
Joystick (sim)     -> HORZ 34, VERT 35, SEL 19
Arm switch         -> GPIO 23 (to GND)
OLED (SSD1306)     -> SDA 21, SCL 22 (0x3C)
LEDs / buzzer      -> status 2, brake 4, headlights 16, buzzer 17
```

## Quick protocol check

```bash
python3 pc/steerlink_host.py --demo
```
