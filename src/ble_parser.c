#include "ble_parser.h"
#include <string.h>

#define AD_TYPE_FLAGS          0x01
#define AD_TYPE_SHORT_NAME     0x08
#define AD_TYPE_COMPLETE_NAME  0x09

ble_status_t ble_parse_advertising_data(
    const uint8_t *data,
    size_t data_len,
    ble_advertising_info_t *out)
{
    if (data == NULL || out == NULL || data_len == 0) {
        return BLE_ERR_INVALID_ARGUMENT;
    }

    memset(out, 0, sizeof(*out));

    size_t offset = 0;

    while (offset < data_len) {

        uint8_t field_len = data[offset];

        if (field_len == 0) {
            break;
        }

        if ((size_t)field_len > data_len - offset - 1) {
            return BLE_ERR_MALFORMED_DATA;
        }

        uint8_t ad_type = data[offset + 1];

        const uint8_t *payload = &data[offset + 2];

        size_t payload_len = field_len - 1;

        if (ad_type == AD_TYPE_FLAGS && payload_len >= 1) {

            out->flags = payload[0];
            out->flags_present = true;

        } else if (ad_type == AD_TYPE_SHORT_NAME ||
                   ad_type == AD_TYPE_COMPLETE_NAME) {

            size_t copy_len = payload_len;

            if (copy_len >= sizeof(out->name)) {
                copy_len = sizeof(out->name) - 1;
            }

            memcpy(out->name, payload, copy_len);
            out->name[copy_len] = '\0';
            out->name_present = true;
        }

        offset += (size_t)field_len + 1;
    }

    return BLE_OK;
}