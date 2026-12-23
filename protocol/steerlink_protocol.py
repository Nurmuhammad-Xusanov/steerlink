"""Shared binary wire protocol for SteerLink (Python side)."""

from __future__ import annotations

import struct
from dataclasses import dataclass
from enum import IntEnum

SYNC0 = 0xAA
SYNC1 = 0x55
HEADER_SIZE = 5
MAX_PAYLOAD_SIZE = 32


class PacketType(IntEnum):
    CONTROL = 0x01
    TELEMETRY = 0x02
    HEARTBEAT = 0x03
    ESTOP = 0xFF


FLAG_ARMED = 1 << 0
FLAG_HEADLIGHTS = 1 << 1
FLAG_HORN = 1 << 2
FLAG_AEB_ENABLE = 1 << 3
FLAG_ESTOP = 1 << 4

STATE_ARMED = 1 << 0
STATE_FAILSAFE = 1 << 1
STATE_AEB_ACTIVE = 1 << 2
STATE_SIM_MODE = 1 << 3
STATE_BRAKING = 1 << 4
STATE_REVERSING = 1 << 5

_CONTROL_FMT = "<hhBB"
_TELEMETRY_FMT = "<hhHHBB"


def crc8(data: bytes) -> int:
    """CRC-8/SMBUS (poly 0x07, init 0x00). Matches C implementation."""
    crc = 0x00
    for byte in data:
        crc ^= byte
        for _ in range(8):
            if crc & 0x80:
                crc = ((crc << 1) ^ 0x07) & 0xFF
            else:
                crc = (crc << 1) & 0xFF
    return crc


def encode_frame(pkt_type: int, seq: int, payload: bytes = b"") -> bytes:
    """Encode a complete SteerLink binary frame."""
    if len(payload) > MAX_PAYLOAD_SIZE:
        raise ValueError(f"Payload too large: {len(payload)} > {MAX_PAYLOAD_SIZE}")
    body = bytes([pkt_type & 0xFF, seq & 0xFF, len(payload)]) + payload
    return bytes([SYNC0, SYNC1]) + body + bytes([crc8(body)])


@dataclass
class ControlPacket:
    steering_deg: float = 0.0   # -30.0 .. +30.0
    throttle_pct: float = 0.0   # -100.0 .. +100.0
    flags: int = FLAG_ARMED | FLAG_AEB_ENABLE

    def pack(self, seq: int = 0) -> bytes:
        steer_x10 = int(max(-300, min(300, round(self.steering_deg * 10.0))))
        throt_x10 = int(max(-1000, min(1000, round(self.throttle_pct * 10.0))))
        payload = struct.pack(_CONTROL_FMT, steer_x10, throt_x10, self.flags & 0xFF, 0)
        return encode_frame(PacketType.CONTROL, seq, payload)


@dataclass
class TelemetryPacket:
    steering_deg: float
    throttle_pct: float
    distance_cm: int
    uptime_s: int
    state_flags: int
    link_rssi: int

    @classmethod
    def unpack(cls, payload: bytes) -> "TelemetryPacket":
        steer_x10, throt_x10, dist_cm, uptime_s, state_flags, rssi = struct.unpack(
            _TELEMETRY_FMT, payload
        )
        return cls(
            steering_deg=steer_x10 / 10.0,
            throttle_pct=throt_x10 / 10.0,
            distance_cm=dist_cm,
            uptime_s=uptime_s,
            state_flags=state_flags,
            link_rssi=rssi,
        )


class FrameParser:
    """Streaming byte-by-byte SteerLink frame parser."""

    def __init__(self) -> None:
        self._buf = bytearray()

    def feed(self, data: bytes) -> list[tuple[int, int, bytes]]:
        """Feed raw bytes and return list of valid (type, seq, payload) tuples."""
        self._buf.extend(data)
        frames: list[tuple[int, int, bytes]] = []

        while len(self._buf) >= HEADER_SIZE + 1:
            if self._buf[0] != SYNC0 or self._buf[1] != SYNC1:
                del self._buf[0]
                continue

            pkt_type = self._buf[2]
            seq = self._buf[3]
            length = self._buf[4]
            if length > MAX_PAYLOAD_SIZE:
                del self._buf[0]
                continue

            frame_len = HEADER_SIZE + length + 1
            if len(self._buf) < frame_len:
                break

            body = bytes(self._buf[2 : 5 + length])
            rx_crc = self._buf[5 + length]
            if crc8(body) == rx_crc:
                payload = bytes(self._buf[5 : 5 + length])
                frames.append((pkt_type, seq, payload))
                del self._buf[:frame_len]
            else:
                del self._buf[0]

        return frames
