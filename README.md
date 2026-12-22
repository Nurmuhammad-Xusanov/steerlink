# steerlink

Wireless RC car controlled by a PXN V10 Ultra steering wheel.

Built as an embedded systems project (follow-up to [steerduino](https://github.com/Nurmuhammad-Xusanov/steerduino)):
- **Control plane:** PC (Python) -> STM32 TX -> NRF24L01+ (2.4 GHz) -> STM32 RX (FreeRTOS)
- **Video plane:** ESP32-CAM (separate Wi-Fi AP channel) -> PC HUD

## Layout
- `protocol/` - shared binary packet format and CRC8
- `pc/` - steering wheel input, serial link, telemetry HUD
- `firmware/tx/` - STM32 transmitter node
- `firmware/rx/` - STM32 vehicle controller (FreeRTOS, PWM, failsafe, AEB)
- `firmware/cam/` - ESP32-CAM MJPEG stream
- `hardware/` - KiCad schematics and wiring notes
- `docs/` - architecture notes and test logs
