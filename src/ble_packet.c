#include "ble_packet.h"

#define BLE_CRC_MASK 0xFFFFFF
#define BLE_CRC_POLYNOMIAL 0xDA6000

ble_packet_status_t ble_decode_header(
    uint8_t header_byte,
    uint8_t payload_length,
    ble_packet_header_t *out)
{
    if (out == NULL) {
        return BLE_PACKET_ERR_INVALID_ARGUMENT;
    }

    out->pdu_type = header_byte & 0x0F;
    out->tx_add = (header_byte >> 6) & 0x01;
    out->rx_add = (header_byte >> 7) & 0x01;
    out->length = payload_length;

    return BLE_PACKET_OK;
}

uint16_t ble_read_le16(const uint8_t *data)
{
    if (data == NULL) {
        return 0;
    }

    return (uint16_t)data[0] |
           ((uint16_t)data[1] << 8);
}

uint32_t ble_crc24(
    const uint8_t *data,
    size_t length,
    uint32_t initial_crc)
{
    if (data == NULL) {
        return 0;
    }

    uint32_t crc = initial_crc & BLE_CRC_MASK;

    for (size_t i = 0; i < length; i++) {
        uint8_t byte = data[i];

        for (int bit = 0; bit < 8; bit++) {
            uint32_t feedback = (crc & 1U) ^ (byte & 1U);

            crc >>= 1;

            if (feedback) {
                crc ^= BLE_CRC_POLYNOMIAL;
            }

            byte >>= 1;
        }
    }

    return crc & BLE_CRC_MASK;
}

bool ble_validate_crc24(
    const uint8_t *data,
    size_t length,
    uint32_t received_crc,
    uint32_t initial_crc)
{
    if (data == NULL) {
        return false;
    }

    uint32_t calculated_crc =
        ble_crc24(data, length, initial_crc);

    return calculated_crc == (received_crc & BLE_CRC_MASK);
}