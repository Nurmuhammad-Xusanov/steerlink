# steerlink

RC car driven by a PXN V10 Ultra steering wheel. Started as a follow-up to [steerduino](https://github.com/Nurmuhammad-Xusanov/steerduino), now running on the V5 chassis with an ESP32.

## What's in here
- `protocol/` - binary packet format and CRC8 (C header + Python)
- `firmware/rx/` - ESP32 controller (FreeRTOS, SG90 steering, L298N PWM, ultrasonic AEB, failsafe, SSD1306 OLED)
- `firmware/cam/` - ESP32-CAM MJPEG stream on its own AP
- `pc/` - Python serial bridge and a quick protocol test script
- `hardware/cad/` - FreeCAD files and STLs for the V5 chassis
- `wokwi.toml`, `diagram.json` - Wokwi sim setup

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
