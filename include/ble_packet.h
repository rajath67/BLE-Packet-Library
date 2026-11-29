#ifndef BLE_PACKET_H
#define BLE_PACKET_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint8_t pdu_type;
    uint8_t tx_add;
    uint8_t rx_add;
    uint8_t length;
} ble_packet_header_t;

typedef enum {
    BLE_PACKET_OK = 0,
    BLE_PACKET_ERR_INVALID_ARGUMENT,
    BLE_PACKET_ERR_TOO_SHORT,
    BLE_PACKET_ERR_BAD_CRC
} ble_packet_status_t;

ble_packet_status_t ble_decode_header(
    uint8_t header_byte,
    uint8_t payload_length,
    ble_packet_header_t *out
);

uint16_t ble_read_le16(const uint8_t *data);

uint32_t ble_crc24(
    const uint8_t *data,
    size_t length,
    uint32_t initial_crc
);

bool ble_validate_crc24(
    const uint8_t *data,
    size_t length,
    uint32_t received_crc,
    uint32_t initial_crc
);

#ifdef __cplusplus
}
#endif

#endif