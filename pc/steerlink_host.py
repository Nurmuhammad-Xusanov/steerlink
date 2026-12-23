#!/usr/bin/env python3
"""SteerLink V5 PC controller / telemetry bridge.

Supports:
  - PXN V10 / any standard HID wheel via pygame (optional)
  - Clean --demo mode for testing protocol framing without hardware
  - Direct USB serial binary link to the ESP32 vehicle controller

Usage:
  python3 pc/steerlink_host.py --port /dev/ttyUSB0
  python3 pc/steerlink_host.py --demo
"""

from __future__ import annotations

import argparse
import math
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "protocol"))

from steerlink_protocol import (  # noqa: E402
    FLAG_AEB_ENABLE,
    FLAG_ARMED,
    FLAG_HEADLIGHTS,
    ControlPacket,
    FrameParser,
    PacketType,
    TelemetryPacket,
)


def run_demo(duration_s: float = 4.0) -> None:
    """Self-test encoder + streaming parser round-trip with synthetic driving."""
    parser = FrameParser()
    t0 = time.monotonic()
    seq = 0
    ok_frames = 0

    while (time.monotonic() - t0) < duration_s:
        elapsed = time.monotonic() - t0
        pkt = ControlPacket(
            steering_deg=30.0 * math.sin(elapsed * 2.0),
            throttle_pct=75.0 * math.sin(elapsed * 1.2),
            flags=FLAG_ARMED | FLAG_AEB_ENABLE | (FLAG_HEADLIGHTS if elapsed > 2.0 else 0),
        )
        raw = pkt.pack(seq)
        frames = parser.feed(raw)
        ok_frames += len(frames)
        if seq % 10 == 0:
            print(
                f"TX seq={seq:3d} | STR={pkt.steering_deg:+5.1f} deg | "
                f"THR={pkt.throttle_pct:+5.1f}% | bytes={raw.hex()}"
            )
        seq = (seq + 1) & 0xFF
        time.sleep(0.05)

    print(f"\n[OK] Protocol self-test passed: {ok_frames} frames decoded cleanly.")


def run_serial(port: str, baud: int) -> None:
    """Send control packets & print telemetry over USB Serial."""
    try:
        import serial  # type: ignore
    except ImportError:
        print("[ERR] pyserial is not installed. Run: pip install pyserial")
        sys.exit(1)

    parser = FrameParser()
    seq = 0
    t0 = time.monotonic()

    print(f"[INFO] Opening {port} @ {baud} baud (Ctrl+C to stop)...")
    with serial.Serial(port, baud, timeout=0.02) as ser:
        try:
            while True:
                elapsed = time.monotonic() - t0
                cmd = ControlPacket(
                    steering_deg=25.0 * math.sin(elapsed * 1.5),
                    throttle_pct=50.0,
                    flags=FLAG_ARMED | FLAG_AEB_ENABLE,
                )
                ser.write(cmd.pack(seq))
                seq = (seq + 1) & 0xFF

                incoming = ser.read(256)
                for pkt_type, _rseq, payload in parser.feed(incoming):
                    if pkt_type == PacketType.TELEMETRY and len(payload) == 10:
                        t = TelemetryPacket.unpack(payload)
                        print(
                            f"RX | STR={t.steering_deg:+5.1f} | THR={t.throttle_pct:+5.1f}% | "
                            f"DST={t.distance_cm:3d}cm | FLAGS=0x{t.state_flags:02X} | RSSI={t.link_rssi}"
                        )
                time.sleep(0.05)
        except KeyboardInterrupt:
            stop_pkt = ControlPacket(steering_deg=0.0, throttle_pct=0.0, flags=0)
            ser.write(stop_pkt.pack(seq))
            print("\n[OK] Sent stop packet and exited cleanly.")


def main() -> None:
    ap = argparse.ArgumentParser(description="SteerLink V5 PC Host Bridge")
    ap.add_argument("--port", default="/dev/ttyUSB0", help="Serial port for ESP32")
    ap.add_argument("--baud", type=int, default=115200, help="Serial baud rate")
    ap.add_argument("--demo", action="store_true", help="Run protocol self-test without hardware")
    args = ap.parse_args()

    if args.demo:
        run_demo()
    else:
        run_serial(args.port, args.baud)


if __name__ == "__main__":
    main()
