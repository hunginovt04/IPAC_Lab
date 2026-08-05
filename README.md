# IPAC Lab - ESP32 Target Tracking Firmware

This repository contains multiple ESP32 firmware projects for a target tracking and positioning system based on Wi‑Fi and BLE signals. Each folder represents an independent module or firmware, serving different roles in the system such as RSSI measurement, signal scanning, beacon broadcasting, and central data collection.

## Overview

The system is built around a multi-node ESP32 architecture:

- Main node: collects RSSI data from Wi‑Fi and BLE, reads IMU data, displays information on an LCD, and connects to Wi‑Fi/MQTT.
- Wi‑Fi scanning node: reads RSSI values from target access points and sends them through UART.
- BLE scanning node: scans BLE devices using a predefined MAC list and sends RSSI values over UART.
- BLE beacon node: continuously broadcasts BLE advertisements so other devices can detect and measure signal strength.
- BLE MAC scanning test module: used to detect nearby BLE devices and inspect their names, MAC addresses, and RSSI values.

The system is intended for applications such as:

- Indoor positioning
- RSSI data collection
- Wireless localization analysis
- Real-time monitoring and data processing
- Research on ESP32-to-MQTT communication and signal-based tracking

## Folder structure

```text
Firmware_20252/
├── README.md                     # Workspace-level overview documentation
├── ESP32_main/                   # Main firmware: processing, MQTT, IMU, LCD
├── esp32_scanwifi/               # Wi‑Fi RSSI scanner firmware
├── esp32_scanble/                # BLE RSSI scanner firmware with fixed MAC matching
├── esp32_beaconble/              # BLE beacon broadcasting firmware
├── Scan_mac_ble/                 # BLE MAC scanning test module
└── ...
```

## Module descriptions

### 1. ESP32_main

This is the central firmware of the system.

Main functions:

- Read RSSI data from Wi‑Fi and BLE nodes through UART
- Read IMU sensor data from BNO055
- Control the LCD display
- Manage operating modes: default, training, and reality
- Connect to Wi‑Fi and MQTT to send data
- Generate JSON messages containing RSSI values, IMU data, and system status

Important files:

- `ESP32_main/include/config.h`: Wi‑Fi, MQTT, UART, I2C, LCD, and GPIO configuration
- `ESP32_main/src/apps/app_main.cpp`: initialization and main loop
- `ESP32_main/src/services/*`: sensor reading, MQTT handling, debug, and communication logic
- `ESP32_main/src/ui/*`: LCD display and user interface logic

### 2. esp32_scanwifi

This firmware scans Wi‑Fi access points on a selected channel, filters them by MAC address, and sends RSSI data over UART.

Use cases:

- Wi‑Fi fingerprinting
- Indoor localization
- Target access point RSSI collection

### 3. esp32_scanble

This firmware scans target BLE devices from a predefined MAC list, reads RSSI values, and sends them over UART in the following format:

```text
1 -62
2 -58
3 -49
```

Where:

- the number is the beacon ID
- the negative value is the measured RSSI

### 4. esp32_beaconble

This firmware acts as a BLE beacon and continuously broadcasts advertising packets so other devices can detect and measure signal strength.

Typical use cases:

- RSSI measurement
- Distance estimation
- BLE signal validation

### 5. Scan_mac_ble

This is a test or diagnostic module used to scan nearby BLE devices and display their names, MAC addresses, and RSSI values.

## Proposed system architecture

```text
[Wi‑Fi APs]   [BLE Beacons]
      |             |
      ├─ esp32_scanwifi ──┐
      │                   ├─> ESP32_main (central node) ──> Wi‑Fi/MQTT
      └─ esp32_scanble ───┘

[IMU + LCD + Valve + Button]
         └─ ESP32_main
```

## Hardware requirements

- ESP32 DevKit or compatible board
- IMU sensor (BNO055)
- ILI9341 LCD display (for the main module)
- Stable power supply for ESP32
- Target Wi‑Fi access points
- BLE beacons or target BLE devices
- Appropriate UART, I2C, and SPI wiring

## Software requirements

- PlatformIO (recommended for most projects)
- ESP-IDF (used in `esp32_scanble`)
- Arduino framework for ESP32
- Serial Monitor for debugging
- MQTT broker if publishing data externally

## Build and flash instructions

### 1. Build using PlatformIO

For projects using PlatformIO:

```bash
cd ESP32_main
pio run
pio run --target upload
pio device monitor
```

The same approach applies to other folders:

```bash
cd esp32_scanwifi
pio run
pio run --target upload
```

### 2. Build using ESP-IDF

Some projects support ESP-IDF builds:

```bash
cd esp32_scanble
idf.py build
idf.py flash monitor
```

## Configuration to check before building

Before compiling, review the key configuration files:

- `ESP32_main/include/config.h`
- `esp32_scanwifi/src/main.cpp`
- `esp32_scanble/src/config.h`
- `esp32_scanble/src/ble_handle.c`
- `esp32_beaconble/src/main.cpp`

Important parameters that may need adjustment:

- Wi‑Fi SSID and password
- MQTT broker address
- MQTT topics
- UART, I2C, and SPI GPIO pins
- Target BLE MAC addresses / Wi‑Fi AP MACs
- UART baud rate
- Wi‑Fi scan channel

## Example workflow

1. Flash `esp32_beaconble` or the signal scanning nodes to the relevant ESP32 boards.
2. Configure the target MAC/AP list to monitor.
3. Flash `ESP32_main` to the central board.
4. Power on the system and monitor data via the Serial Monitor or MQTT.
5. Process RSSI and IMU data for positioning or target analysis.

## Debugging and verification

- Use Serial Monitor to inspect input/output logs
- Verify UART communication between ESP32 modules
- Check Wi‑Fi SSID, MAC, RSSI, and MQTT connectivity status
- Observe IMU values and system mode behavior on the LCD

## Notes

- Some modules are still in prototype or research-oriented development.
- Network configuration and beacon/AP addresses should be updated to match the real environment.
- For production deployment, it is recommended to add robust error handling, security for configuration data, and more structured logging.

## License

This repository does not currently include a clear license file. If you plan to make the project public or share it in a team setting, it is recommended to add a suitable license such as MIT or Apache 2.0.

## Conclusion

This repository is a development toolkit for ESP32-based target tracking and localization systems using RSSI, BLE, and Wi‑Fi signals. Each module plays a distinct role but works together as a complete wireless data collection and analysis system.

If you want, I can continue by writing:

- a more polished GitHub-style README
- a professional English version for open-source release
- separate README files for each module such as `ESP32_main`, `esp32_scanble`, and `esp32_scanwifi`