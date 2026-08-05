# ESP32 ScanBLE

This project runs on ESP32 to scan target BLE devices by fixed MAC addresses, measure RSSI values, and send the data through UART for downstream analysis or location tracking.

## Overview

This project mainly uses:

- ESP32 DevKit V1
- ESP-IDF / PlatformIO
- BLE passive scanning
- Beacon classification based on a predefined MAC list
- Sending data in `index rssi` format through UART

Whenever a device matching the target beacon list is detected, the firmware sends data in the following format:

```text
1 -62
2 -58
3 -49
```

Where:

- `1`, `2`, `3` are beacon index values
- `-62`, `-58`, `-49` are the measured RSSI values

---

## Main Features

- Initialize BLE and enable passive scan mode
- Filter target beacons using the MAC list defined in `src/ble_handle.c`
- Read RSSI values from each beacon
- Send data through UART at 115200 baud
- Support building with PlatformIO or ESP-IDF

---

## Project Structure

```text
esp32_scanble/
├── CMakeLists.txt
├── platformio.ini
├── sdkconfig.esp32doit-devkit-v1
├── include/
│   └── README
├── lib/
│   └── README
├── src/
│   ├── ble_handle.c
│   ├── ble_handle.h
│   ├── config.h
│   ├── CMakeLists.txt
│   └── main.c
├── test/
│   └── README
└── README.md
```

### Important Files

- `src/main.c`: application entry point
- `src/config.h`: shared configuration, ESP-IDF includes, UART, GPIO settings
- `src/ble_handle.c`: BLE initialization, beacon scanning, UART RSSI output
- `src/ble_handle.h`: function and variable declarations used across the project

---

## Working Principle

1. The firmware starts the ESP32 and initializes BLE.
2. The device begins scanning BLE advertisements in passive mode.
3. When a device is detected, the program compares its MAC address with the target beacon list.
4. If the MAC matches, the RSSI value is extracted.
5. The data is formatted into a string and written to UART.

---

## Hardware Requirements

- ESP32 DevKit V1
- USB cable for programming
- One or more BLE beacons whose MAC addresses are included in the target list
- UART receiver or monitoring device to read the output data

---

## Installation and Build

### 1. Using PlatformIO

From the project directory, run:

```bash
pio run
```

To upload the firmware to the board:

```bash
pio run --target upload
```

### 2. Using ESP-IDF

If you are using ESP-IDF directly:

```bash
idf.py build
idf.py flash monitor
```

> The `platformio.ini` file is configured for the `esp32doit-devkit-v1` board and uses the `espidf` framework.

---

## UART Configuration

The project currently configures UART as follows:

- Port: `UART_NUM_2`
- Baudrate: `115200`
- TXD pin: `GPIO17`
- RXD pin: `GPIO16`

These definitions are located in `src/config.h`.

If you need to change the UART port or GPIO pins, modify them in this file.

---

## Target Beacon List

The monitored beacons are defined in `src/ble_handle.c`:

```c
static const uint8_t BLE_TARGET_BEACON[4][6] = {
    {0xB0, 0xCB, 0xD8, 0xC8, 0x52, 0x4E},
    {0xA4, 0xF0, 0x0F, 0x64, 0xB7, 0x92},
    {0xB0, 0xCB, 0xD8, 0xC8, 0x29, 0x7A},
    {0xB0, 0xCB, 0xD8, 0xC8, 0x3E, 0x06},
};
```

You can update these values to monitor different beacon devices.

---

## Example UART Output

```text
1 -62
2 -58
3 -49
1 -59
4 -61
```

This is standard data that can be read from a terminal or processed by another MCU or host system.

---

## Notes

- The project scans BLE using a fixed MAC list, making it suitable for monitoring specific beacons.
- If a beacon does not match the MAC list, no UART output is generated.
- Ensure the ESP32 has access to BLE and that NVS flash is initialized correctly.
- In production environments, it is recommended to add filtering, debounce handling, timestamps, or communication via MQTT/HTTP if needed.

---

## License

No explicit license has been declared for this project yet. If needed, you can add a `LICENSE` file and define the appropriate license for the project according to your team requirements.

---

## Future Development Goals

- Expand scanning to support more beacons
- Estimate distance from RSSI values
- Analyze position using multi-source signal data
- Send data over Wi-Fi, MQTT, or Bluetooth
- Add logging and configuration security layers

---

If you want, I can also prepare a more polished version of this README, such as:

1. A short GitHub-friendly README
2. A detailed developer README
3. A professional English version for an open-source project
