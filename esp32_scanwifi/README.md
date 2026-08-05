# ESP32 WiFi RSSI Scanner

## Overview

This project uses an ESP32 to scan WiFi Access Points (APs) on a specified channel, identify predefined APs by their MAC addresses, read their RSSI values, and transmit the results to another microcontroller via UART. It is designed for WiFi fingerprint-based indoor positioning systems.

## Features

* Scan WiFi networks on a specified channel.
* Filter target APs using MAC addresses.
* Read and transmit RSSI values through UART.
* Lightweight and suitable for real-time applications.

## Hardware

* ESP32 Development Board
* WiFi Access Points
* UART connection to another ESP32 or microcontroller (optional)

## Configuration

Configure the following parameters in the source code:

* UART pins (`RXD2`, `TXD2`)
* WiFi scan channel (`CHANNEL`)
* Scan duration (`SCAN_TIME_MS`)
* Target AP MAC addresses (`target_mac[]`)
* AP IDs (`id[]`)

## UART Output

Detected AP information is transmitted in the following format:

```text
<ID> <RSSI>
```

Example:

```text
1 -52
2 -61
3 -74
```

## Applications

* Indoor Positioning
* WiFi Fingerprinting
* RSSI Data Collection
* IoT Research

## License

This project is intended for educational and research purposes.
