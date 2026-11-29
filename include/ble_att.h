#ifndef BLE_ATT_H
#define BLE_ATT_H

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ATT_OK = 0,
    ATT_ERR_INVALID_ARGUMENT,
    ATT_ERR_MALFORMED
} att_status_t;

typedef struct {
    uint8_t opcode;
    uint16_t handle;
    uint8_t error_code;
} att_pdu_t;

att_status_t att_parse_pdu(
    const uint8_t *data,
    size_t length,
    att_pdu_t *out
);

#ifdef __cplusplus
}
#endif

#endif