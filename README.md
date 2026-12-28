# steerlink

RC car driven by a PXN V10 Ultra steering wheel. Started as a follow-up to [steerduino](https://github.com/Nurmuhammad-Xusanov/steerduino), now running on the V5 chassis with an ESP32.

## What's in here
- `protocol/` - binary packet format and CRC8 (C header + Python)
- `firmware/rx/` - ESP32 controller (FreeRTOS, SG90 steering, L298N PWM, ultrasonic AEB, failsafe, SSD1306 OLED)
- `firmware/cam/` - ESP32-CAM MJPEG stream on its own AP
- `pc/` - Python serial bridge and a quick protocol test script
- `hardware/cad/` - FreeCAD files, STLs, and CalculiX/Gmsh FEA report (`v5/fea/FEA_REPORT.md`) for the V5 chassis
- `wokwi.toml`, `diagram.json` - Wokwi sim setup

## Structural FEA (V5 Steering & Chassis)
The V5 steering mechanism and front chassis were verified with **CalculiX (`ccx` 2.23) + Gmsh (5.0.0)** using 3D quadratic (`C3D10`) meshes and conservative **eSUN PLA Basic** FDM properties ($E = 2800\text{ MPa}$, $\nu = 0.35$, $\rho = 1240\text{ kg/m}^3$, worst-case Z-layer allowable $28\text{ MPa}$, XY in-plane $60\text{ MPa}$):

| Part | Load Case | Max von Mises | Max Disp. | $\text{FoS}_Z$ (28 MPa) | $\text{FoS}_{XY}$ (60 MPa) |
| :--- | :--- | :---: | :---: | :---: | :---: |
| `Servo_DragLink` | 18 N lateral (1.56× SG90 stall) | 8.77 MPa | 0.096 mm | **3.19×** | **6.84×** |
| `Ackermann_TieRod` | 18 N axial + `*BUCKLE` | 2.91 MPa | 0.226 mm | **9.63×** ($\lambda_{\text{cr}} = 3.98$) | **20.6×** |
| `Knuckle_Left/Right` | 18 N steering torque | 7.60 MPa | 0.068 mm | **3.68×** | **7.89×** |
| `Knuckle_Left/Right` | 15 N bump / curb impact | 1.63 / 1.45 MPa | 0.020 mm | **17.2× / 19.4×** | **36.8× / 41.5×** |
| `Front_Upper_CHub_Bridge` | 15 N upward kingpin load | 6.05 MPa | 0.055 mm | **4.63×** | **9.92×** |
| `Chassis_Main` | 15 N front-left kingpin bump | 9.46 MPa | 1.160 mm | **2.96×** | **6.34×** |

Full report, hand-calculation cross-checks, slicer recommendations, and stress contour plots: [`hardware/cad/v5/fea/FEA_REPORT.md`](hardware/cad/v5/fea/FEA_REPORT.md).

## Building & simulating
Firmware builds with PlatformIO:

```bash
pio run -d firmware/rx
```

To run it in Wokwi, open the folder in VS Code with the Wokwi extension and start the simulator (`wokwi.toml` points straight to the built `.bin` / `.elf`).

In the sim:
- Joystick drives steering (`HORZ`) and throttle (`VERT`). Click the stick to switch between `SIM` and `SERIAL` mode.
- Slide switch on GPIO 23 arms/disarms the motors (LOW = armed).
- HC-SR04 caps speed + beeps under 60 cm and hard-brakes under 25 cm.
- Serial monitor runs at 115200 — send `HELP` for commands (`S:15`, `T:60`, `LIGHT:1`, `HORN:1`, `STOP`, `STATUS`).

## Wiring (ESP32)
```
SG90 servo         -> GPIO 13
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
