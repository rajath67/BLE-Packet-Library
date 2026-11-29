#include <gtest/gtest.h>
#include "ble_parser.h"
#include "ble_packet.h"
#include <cstring>
#include "ble_att.h"

// Test 1: Valid BLE Flags
TEST(BLEParserTest, ParsesFlagsCorrectly)
{
    uint8_t packet[] = {0x02, 0x01, 0x06};
    ble_advertising_info_t result{};

    ble_status_t status =
        ble_parse_advertising_data(packet, sizeof(packet), &result);

    EXPECT_EQ(status, BLE_OK);
    EXPECT_TRUE(result.flags_present);
    EXPECT_EQ(result.flags, 0x06);
}

// Test 2: Complete Local Name
TEST(BLEParserTest, ParsesCompleteName)
{
    uint8_t packet[] = {
        0x05, 0x09, 'T', 'e', 's', 't'
    };

    ble_advertising_info_t result{};

    ble_status_t status =
        ble_parse_advertising_data(packet, sizeof(packet), &result);

    EXPECT_EQ(status, BLE_OK);
    EXPECT_TRUE(result.name_present);
    EXPECT_STREQ(result.name, "Test");
}

// Test 3: Null Input
TEST(BLEParserTest, RejectsNullInput)
{
    ble_advertising_info_t result{};

    EXPECT_EQ(
        ble_parse_advertising_data(nullptr, 3, &result),
        BLE_ERR_INVALID_ARGUMENT
    );
}

// Test 4: Empty Input
TEST(BLEParserTest, RejectsEmptyInput)
{
    uint8_t packet[] = {};

    ble_advertising_info_t result{};

    EXPECT_EQ(
        ble_parse_advertising_data(packet, 0, &result),
        BLE_ERR_INVALID_ARGUMENT
    );
}

// Test 5: Truncated Packet
TEST(BLEParserTest, RejectsTruncatedPacket)
{
    uint8_t packet[] = {0x05, 0x09, 'T', 'e'};

    ble_advertising_info_t result{};

    EXPECT_EQ(
        ble_parse_advertising_data(packet, sizeof(packet), &result),
        BLE_ERR_MALFORMED_DATA
    );
}

// Test 6: Unknown AD Type
TEST(BLEParserTest, IgnoresUnknownType)
{
    uint8_t packet[] = {0x02, 0xFF, 0xAA};

    ble_advertising_info_t result{};

    EXPECT_EQ(
        ble_parse_advertising_data(packet, sizeof(packet), &result),
        BLE_OK
    );

    EXPECT_FALSE(result.flags_present);
    EXPECT_FALSE(result.name_present);
}

// Test 7: Zero Length Terminator
TEST(BLEParserTest, HandlesZeroLength)
{
    uint8_t packet[] = {0x00};

    ble_advertising_info_t result{};

    EXPECT_EQ(
        ble_parse_advertising_data(packet, sizeof(packet), &result),
        BLE_OK
    );
}

// Test 8: Multiple AD Structures
TEST(BLEParserTest, ParsesMultipleStructures)
{
    uint8_t packet[] = {
        0x02, 0x01, 0x06,
        0x05, 0x09, 'T', 'e', 's', 't'
    };

    ble_advertising_info_t result{};

    EXPECT_EQ(
        ble_parse_advertising_data(packet, sizeof(packet), &result),
        BLE_OK
    );

    EXPECT_TRUE(result.flags_present);
    EXPECT_EQ(result.flags, 0x06);

    EXPECT_TRUE(result.name_present);
    EXPECT_STREQ(result.name, "Test");
}


// Test 9: Decode advertising header
TEST(BLEPacketTest, DecodesHeader)
{
    ble_packet_header_t header{};

    EXPECT_EQ(
        ble_decode_header(0x40, 10, &header),
        BLE_PACKET_OK
    );

    EXPECT_EQ(header.pdu_type, 0);
    EXPECT_EQ(header.tx_add, 1);
    EXPECT_EQ(header.rx_add, 0);
    EXPECT_EQ(header.length, 10);
}

// Test 10: Little-endian conversion
TEST(BLEPacketTest, ReadsLittleEndian)
{
    uint8_t data[] = {0x34, 0x12};

    EXPECT_EQ(ble_read_le16(data), 0x1234);
}

// Test 11: Reject null header output
TEST(BLEPacketTest, RejectsNullHeader)
{
    EXPECT_EQ(
        ble_decode_header(0x40, 10, nullptr),
        BLE_PACKET_ERR_INVALID_ARGUMENT
    );
}

// Test 12: CRC result fits 24 bits
TEST(BLEPacketTest, CRCIs24Bit)
{
    uint8_t data[] = {0x01, 0x02, 0x03};

    uint32_t crc = ble_crc24(data, sizeof(data), 0x555555);

    EXPECT_LE(crc, 0xFFFFFF);
}

// Test 13: CRC validation
TEST(BLEPacketTest, ValidatesMatchingCRC)
{
    uint8_t data[] = {0x01, 0x02, 0x03};

    uint32_t crc = ble_crc24(data, sizeof(data), 0x555555);

    EXPECT_TRUE(
        ble_validate_crc24(data, sizeof(data), crc, 0x555555)
    );
}
TEST(BLEPacketTest, RejectsIncorrectCRC)
{
    uint8_t data[] = {0x01, 0x02, 0x03};

    uint32_t crc = ble_crc24(
        data, sizeof(data), 0x555555
    );

    EXPECT_FALSE(
        ble_validate_crc24(
            data,
            sizeof(data),
            crc ^ 0x01,
            0x555555
        )
    );
}
TEST(BLEParserTest, TruncatesLongDeviceName)
{
    uint8_t data[] = {
        33, 0x09,
        'A','B','C','D','E','F','G','H',
        'I','J','K','L','M','N','O','P',
        'Q','R','S','T','U','V','W','X',
        'Y','Z','1','2','3','4','5','6'
    };

    ble_advertising_info_t result{};

    ble_status_t status =
        ble_parse_advertising_data(data, sizeof(data), &result);

    EXPECT_EQ(status, BLE_OK);
    EXPECT_TRUE(result.name_present);
    EXPECT_EQ(strlen(result.name), 31);
    EXPECT_EQ(result.name[31], '\0');
}
TEST(BLEPacketTest, RejectsNullLittleEndianInput)
{
    EXPECT_EQ(ble_read_le16(nullptr), 0);
}

TEST(BLEPacketTest, RejectsNullCRCInput)
{
    EXPECT_EQ(ble_crc24(nullptr, 4, 0x555555), 0);
}

TEST(BLEPacketTest, RejectsNullCRCValidationInput)
{
    EXPECT_FALSE(
        ble_validate_crc24(nullptr, 4, 0x123456, 0x555555)
    );
}
TEST(ATTTest, ParsesNotification)
{
    uint8_t data[] = {0x1B, 0x34, 0x12, 0xAA};

    att_pdu_t result{};

    EXPECT_EQ(att_parse_pdu(data, sizeof(data), &result), ATT_OK);
    EXPECT_EQ(result.opcode, 0x1B);
    EXPECT_EQ(result.handle, 0x1234);
}

TEST(ATTTest, ParsesWriteRequest)
{
    uint8_t data[] = {0x12, 0x01, 0x00, 0x55};

    att_pdu_t result{};

    EXPECT_EQ(att_parse_pdu(data, sizeof(data), &result), ATT_OK);
    EXPECT_EQ(result.handle, 0x0001);
}

TEST(ATTTest, ParsesErrorResponse)
{
    uint8_t data[] = {0x01, 0x12, 0x34, 0x12, 0x03};

    att_pdu_t result{};

    EXPECT_EQ(att_parse_pdu(data, sizeof(data), &result), ATT_OK);
    EXPECT_EQ(result.handle, 0x1234);
    EXPECT_EQ(result.error_code, 0x03);
}

TEST(ATTTest, RejectsMalformedNotification)
{
    uint8_t data[] = {0x1B, 0x34};

    att_pdu_t result{};

    EXPECT_EQ(
        att_parse_pdu(data, sizeof(data), &result),
        ATT_ERR_MALFORMED
    );
}