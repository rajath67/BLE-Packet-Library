#include "ble_att.h"

att_status_t att_parse_pdu(
    const uint8_t *data,
    size_t length,
    att_pdu_t *out)
{
    if (data == NULL || out == NULL || length == 0)
        return ATT_ERR_INVALID_ARGUMENT;

    out->opcode = data[0];
    out->handle = 0;
    out->error_code = 0;

    switch (data[0]) {
        case 0x1B:  // Notification
        case 0x12:  // Write Request
        case 0x52:  // Write Command
            if (length < 3)
                return ATT_ERR_MALFORMED;

            out->handle = data[1] | ((uint16_t)data[2] << 8);
            break;

        case 0x01:  // Error Response
            if (length < 5)
                return ATT_ERR_MALFORMED;

            out->handle = data[2] | ((uint16_t)data[3] << 8);
            out->error_code = data[4];
            break;

        default:
            return ATT_ERR_MALFORMED;
    }

    return ATT_OK;
}