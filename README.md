# BLE Packet Library

A lightweight Bluetooth Low Energy (BLE) packet parsing library developed using Embedded C.

## Project Overview

This project implements basic BLE advertising data parsing, packet utility functions and selected ATT protocol parsing. It also includes automated unit tests to validate valid and invalid packet inputs.

## Features

### 1. BLE Advertising Data Parser
- Extracts BLE advertising flags.
- Parses shortened and complete local device names.
- Handles multiple advertising structures.
- Validates malformed and truncated data.
- Safely handles long device names.

### 2. BLE Packet Utilities
- Decodes legacy advertising header fields.
- Converts little-endian values.
- Calculates and validates 24-bit CRC values.

### 3. ATT Parser
Supports selected ATT PDU types:
- Handle Value Notification (0x1B)
- Write Request (0x12)
- Write Command (0x52)
- Error Response (0x01)

## Technologies Used

- C
- C++ (GoogleTest test suite)
- CMake
- GCC
- GoogleTest
- gcov

## Project Structure

```text
BLE-Packet-Library/
├── include/
│   ├── ble_parser.h
│   ├── ble_packet.h
│   └── ble_att.h
├── src/
│   ├── ble_parser.c
│   ├── ble_packet.c
│   └── ble_att.c
├── tests/
│   └── test_ble_parser.cpp
├── external/
│   └── googletest/
├── CMakeLists.txt
└── README.md
```

## Build Instructions

Configure the project:

```bash
cmake -S . -B build -G "MinGW Makefiles"
```

Build:

```bash
cmake --build build
```

## Run Unit Tests

```bash
ctest --test-dir build --output-on-failure
```

## Testing

The GoogleTest suite currently contains 22 test cases covering:

- Valid advertising data
- Invalid and truncated inputs
- Null pointer handling
- Device name boundaries
- Packet header decoding
- Little-endian conversion
- CRC utility behavior
- ATT PDU parsing

Latest test result: 22/22 tests passed.

## Code Coverage

GCC gcov is used to measure source-code line coverage and identify unexecuted lines.

## Learning Outcomes

- Embedded C programming
- BLE advertising data structures
- Packet parsing and validation
- Basic ATT protocol handling
- Unit testing and negative testing
- Debugging C/C++ integration
- Code coverage analysis

## Scope and Limitations

This is an educational BLE parsing library. It does not implement a complete Bluetooth stack, radio communication, connection management or full Bluetooth specification validation.