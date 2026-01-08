# ESP32-C6 BLE Range Finder

This project turns an **ESP32-C6** into a proximity sensor using Bluetooth Low Energy (BLE). It measures the signal strength (RSSI) of nearby devices and uses a "Geiger counter" style blinking LED to show how close you are.

## What it does
- **Precision Tracking:** Uses Median and Kalman filters to smooth out noisy BLE signal data.
- **Visual Feedback:** The built-in RGB LED pulses faster as you get closer to the target. It turns solid Red if the signal is lost.
- **Hybrid Mode:** Acts as both a BLE scanner and a broadcaster simultaneously.

## How I work with it
I use a `Makefile` to keep the development loop fast:
- `make push`: Sends code to my remote build server.
- `make build`: Compiles the binary (RISC-V).
- `make pull`: Retrieves the firmware.
- `make flash`: Flashes the board at 2M baud for near-instant updates.
- `make monitor`: Opens the serial port at 921,600 baud.

## The Hardware
- **Board:** ESP32-C6-DevKitC-1.
- **Filter logic:** Custom C++ implementation of Kalman filtering for RSSI.
- **Baud Rate:** 921,600 (High-speed logging).

## Structure
- `src/main.cpp`: The BLE scanning and filtering logic.
- `platformio.ini`: Board configuration and library dependencies.