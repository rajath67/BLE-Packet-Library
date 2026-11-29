#ifndef BLE_PARSER_H
#define BLE_PARSER_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef enum {
    BLE_OK = 0,
    BLE_ERR_INVALID_ARGUMENT,
    BLE_ERR_MALFORMED_DATA,
    BLE_ERR_NOT_FOUND
} ble_status_t;

typedef struct {
    bool flags_present;
    uint8_t flags;
    bool name_present;
    char name[32];
} ble_advertising_info_t;

#ifdef __cplusplus
extern "C" {
#endif

ble_status_t ble_parse_advertising_data(
    const uint8_t *data,
    size_t data_len,
    ble_advertising_info_t *out
);

#ifdef __cplusplus
}
#endif

#endif