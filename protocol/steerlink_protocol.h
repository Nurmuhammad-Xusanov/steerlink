#pragma once

#include <stdint.h>
#include <stddef.h>
#include <string.h>

/**
 * @file steerlink_protocol.h
 * @brief Shared binary wire protocol for SteerLink (PC <-> TX <-> RX).
 *
 * Frame layout (little-endian):
 *   [0]      SYNC0     (0xAA)
 *   [1]      SYNC1     (0x55)
 *   [2]      TYPE      (PacketType)
 *   [3]      SEQ       (rolling sequence counter 0..255)
 *   [4]      LEN       (payload byte length)
 *   [5..N-2] PAYLOAD   (LEN bytes)
 *   [N-1]    CRC8      (CRC-8/MAXIM over TYPE, SEQ, LEN, PAYLOAD)
 */

#define SL_SYNC0             0xAA
#define SL_SYNC1             0x55
#define SL_HEADER_SIZE       5
#define SL_MAX_PAYLOAD_SIZE  32
#define SL_MAX_FRAME_SIZE    (SL_HEADER_SIZE + SL_MAX_PAYLOAD_SIZE + 1)

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    SL_PKT_CONTROL   = 0x01,  /* PC/TX -> RX: steering, throttle, flags */
    SL_PKT_TELEMETRY = 0x02,  /* RX -> TX/PC: state, distance, battery  */
    SL_PKT_HEARTBEAT = 0x03,  /* Keep-alive ping                        */
    SL_PKT_ESTOP     = 0xFF   /* Immediate emergency stop               */
} sl_packet_type_t;

/* Control flags bitmask */
#define SL_FLAG_ARMED       (1u << 0)
#define SL_FLAG_HEADLIGHTS  (1u << 1)
#define SL_FLAG_HORN        (1u << 2)
#define SL_FLAG_AEB_ENABLE  (1u << 3)
#define SL_FLAG_ESTOP       (1u << 4)

/* Telemetry state flags */
#define SL_STATE_ARMED      (1u << 0)
#define SL_STATE_FAILSAFE   (1u << 1)
#define SL_STATE_AEB_ACTIVE (1u << 2)
#define SL_STATE_SIM_MODE   (1u << 3)
#define SL_STATE_BRAKING    (1u << 4)
#define SL_STATE_REVERSING  (1u << 5)

#pragma pack(push, 1)

typedef struct {
    int16_t  steering_deg_x10;  /* -300..+300  => -30.0..+30.0 deg */
    int16_t  throttle_pct_x10;  /* -1000..+1000 => -100.0..+100.0% */
    uint8_t  flags;             /* SL_FLAG_* bitmask */
    uint8_t  reserved;
} sl_control_payload_t;

typedef struct {
    int16_t  steering_deg_x10;  /* Applied steering angle * 10 */
    int16_t  throttle_pct_x10;  /* Applied throttle * 10 */
    uint16_t distance_cm;       /* Front HC-SR04 distance (0xFFFF = invalid) */
    uint16_t uptime_s;          /* Controller uptime in seconds */
    uint8_t  state_flags;       /* SL_STATE_* bitmask */
    uint8_t  link_rssi;         /* Optional RSSI / quality 0..100 */
} sl_telemetry_payload_t;

#pragma pack(pop)

/**
 * @brief CRC-8/SMBUS (poly 0x07, init 0x00). Matches Python implementation.
 */
static inline uint8_t sl_crc8(const uint8_t *data, size_t len) {
    uint8_t crc = 0x00;
    for (size_t i = 0; i < len; ++i) {
        crc ^= data[i];
        for (uint8_t b = 0; b < 8; ++b) {
            if (crc & 0x80u) {
                crc = (uint8_t)((crc << 1) ^ 0x07u);
            } else {
                crc = (uint8_t)(crc << 1);
            }
        }
    }
    return crc;
}

/**
 * @brief Encode a SteerLink frame into out_buf. Returns total bytes or 0 on error.
 */
static inline size_t sl_encode_frame(
    uint8_t type,
    uint8_t seq,
    const void *payload,
    uint8_t len,
    uint8_t *out_buf,
    size_t out_cap
) {
    const size_t total = (size_t)SL_HEADER_SIZE + len + 1u;
    if (!out_buf || len > SL_MAX_PAYLOAD_SIZE || out_cap < total) {
        return 0;
    }
    out_buf[0] = SL_SYNC0;
    out_buf[1] = SL_SYNC1;
    out_buf[2] = type;
    out_buf[3] = seq;
    out_buf[4] = len;
    if (len > 0 && payload != NULL) {
        memcpy(&out_buf[5], payload, len);
    }
    out_buf[5 + len] = sl_crc8(&out_buf[2], (size_t)(3u + len));
    return total;
}

/**
 * @brief Streaming byte-by-byte frame parser.
 */
typedef struct {
    uint8_t state;
    uint8_t type;
    uint8_t seq;
    uint8_t len;
    uint8_t idx;
    uint8_t payload[SL_MAX_PAYLOAD_SIZE];
} sl_parser_t;

static inline void sl_parser_reset(sl_parser_t *p) {
    if (p) {
        memset(p, 0, sizeof(*p));
    }
}

/**
 * @brief Feed one byte to the parser. Returns 1 when a valid frame completes.
 */
static inline int sl_parser_feed(sl_parser_t *p, uint8_t byte) {
    if (!p) return 0;

    switch (p->state) {
        case 0: /* Wait SYNC0 */
            if (byte == SL_SYNC0) p->state = 1;
            return 0;

        case 1: /* Wait SYNC1 */
            if (byte == SL_SYNC1) {
                p->state = 2;
            } else if (byte != SL_SYNC0) {
                p->state = 0;
            }
            return 0;

        case 2: /* TYPE */
            p->type = byte;
            p->state = 3;
            return 0;

        case 3: /* SEQ */
            p->seq = byte;
            p->state = 4;
            return 0;

        case 4: /* LEN */
            if (byte > SL_MAX_PAYLOAD_SIZE) {
                p->state = 0;
                return 0;
            }
            p->len = byte;
            p->idx = 0;
            p->state = (byte == 0) ? 6 : 5;
            return 0;

        case 5: /* PAYLOAD */
            p->payload[p->idx++] = byte;
            if (p->idx >= p->len) {
                p->state = 6;
            }
            return 0;

        case 6: { /* CRC8 */
            uint8_t check_buf[3 + SL_MAX_PAYLOAD_SIZE];
            check_buf[0] = p->type;
            check_buf[1] = p->seq;
            check_buf[2] = p->len;
            if (p->len > 0) {
                memcpy(&check_buf[3], p->payload, p->len);
            }
            uint8_t expected = sl_crc8(check_buf, (size_t)(3u + p->len));
            p->state = 0;
            return (expected == byte) ? 1 : 0;
        }

        default:
            p->state = 0;
            return 0;
    }
}

#ifdef __cplusplus
}
#endif
