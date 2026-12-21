
# Two-Node CAN Bus Communication & Monitoring System (Arduino Mega 2560 + MCP2515)

![Platform](https://img.shields.io/badge/Platform-Arduino%20Mega%202560-00979D?logo=arduino) ![Protocol](https://img.shields.io/badge/Protocol-CAN%20Bus%20(500%20kbps)-007EC6) ![Controller](https://img.shields.io/badge/Controller-MCP2515%20(SPI)-E05D44) ![Academic Year](https://img.shields.io/badge/Academic%20Year-2026--2027-4C1)

---

## ðŸ“Œ Overview

This project implements a reliable **two-node Controller Area Network (CAN) communication system** using two **Arduino Mega 2560** boards interfaced with **MCP2515 CAN controllers** over SPI (operating at **500 kbps**). Designed as a foundation for industrial automation and diagnostics, the system supports bidirectional data exchange, push-button event triggering, real-time status display on graphical LCDs, and built-in communication fault detection.

---

## âœ¨ Features

* **Two-Node Bidirectional CAN Bus:** Reliable half-duplex differential communication at 500 kbps using MCP2515 controllers and TJA1050 transceivers.
* **Graphical LCD Status Display:** Both nodes feature dedicated graphical LCDs displaying live transmit/receive status, message payloads, and bus health.
* **Push-Button Communication Trigger:** Manual event-driven frame transmission demonstrating real-time node-to-node signaling.
* **Fault Diagnostics:** Detects bus errors, disconnected lines, missing ACK frames, and timeout conditions in real time.
* **Message Counters & EEPROM Logging:** Tracks TX/RX frame counts and persistently stores critical error/fault logs in the Arduino Mega's internal EEPROM.
* **Multi-Frame CAN Communication:** Supports transmitting longer data payloads by segmenting messages across multiple standard 8-byte CAN frames.
* **PC-Based Graphical Dashboard:** Extensible serial telemetry interface for real-time plotting, frame inspection, and monitoring on a PC.
* **Wireless Monitoring Support:** Architecture ready for Wi-Fi (ESP8266/ESP32) or Bluetooth (HC-05) bridge integration for remote mobile/web monitoring.
* **Industrial Automation Application:** Scalable multi-node architecture suitable for factory-floor sensor aggregation, actuator control, and predictive diagnostics.

---

## ðŸ› ï¸ Hardware Requirements

| Sr. No. | Component | Quantity | Function |
| :---: | :--- | :---: | :--- |
| 1 | Arduino Mega 2560 | 2 | Main microcontroller for Node 1 and Node 2 |
| 2 | MCP2515 CAN Bus Module (with TJA1050) | 2 | SPI-to-CAN controller and transceiver (500 kbps) |
| 3 | Graphical LCD Display (e.g., 128Ã—64 GLCD) | 2 | Displays live communication status & fault alerts |
| 4 | Push Button | 2 | Triggers test frames and fault/reset events |
| 5 | 120Î© Termination Resistor | 2 | Proper CAN bus impedance matching (at both ends) |
| 6 | Jumper Wires & Breadboard | As required | Circuit prototyping and interconnections |
| 7 | USB Cables / 5V Power Supply | 2 | Power and serial telemetry for both nodes |

---

## ðŸ”Œ Circuit Connections

### Arduino Mega 2560 â†” MCP2515 (Same for Node 1 & Node 2)

| MCP2515 Pin | Arduino Mega 2560 Pin | Description |
| :--- | :--- | :--- |
| `VCC` | `5V` | Module power supply |
| `GND` | `GND` | Common ground |
| `CS` | `Pin 53` (SS) | SPI Chip Select |
| `SCK` | `Pin 52` | SPI Serial Clock |
| `SI` (MOSI) | `Pin 51` | SPI Master Out Slave In |
| `SO` (MISO) | `Pin 50` | SPI Master In Slave Out |
| `INT` | `Pin 2` (or `18`/`19`) | Interrupt pin for RX/error events |

### CAN Bus Interconnection

| Node 1 (MCP2515) | Node 2 (MCP2515) | Note |
| :--- | :--- | :--- |
| `CAN_H` | `CAN_H` | Twisted-pair bus line (High) |
| `CAN_L` | `CAN_L` | Twisted-pair bus line (Low) |

> **Important:** Enable the **120Î© termination jumper** (or place a 120Î© resistor across `CAN_H` and `CAN_L`) on **both** Node 1 and Node 2, and ensure the MCP2515 crystal oscillator matches your library setting (typically `8 MHz` or `16 MHz`).

---

## ðŸ’» Software Requirements

* **Arduino IDE** (v2.x recommended)
* **Required Libraries:**
  * `SPI.h` (built-in)
  * `EEPROM.h` (built-in)
  * `mcp_can.h` (or `autowp/arduino-mcp2515` for MCP2515 CAN communication)
  * Graphical LCD library (e.g., `U8g2` or `openGLCD`, matching your LCD controller)
* **Optional PC Dashboard Tools:** Python (`pyserial`, `matplotlib`/`PyQt`) or Serial Plotter for real-time telemetry visualization.

---

## âš™ï¸ Working Principle

1. **Initialization:** Both Node 1 and Node 2 initialize SPI, configure their MCP2515 controllers to **500 kbps**, set up their graphical LCDs, and load previous TX/RX counters or fault logs from EEPROM.
2. **Standard & Event-Driven Communication:**
   * Pressing the push button on Node 1 triggers a CAN data frame containing the command/status payload.
   * Node 2 receives the frame via the MCP2515, updates its graphical LCD, increments its RX counter, and sends an acknowledgment or status response.
3. **Multi-Frame Data Transfer:** Messages longer than 8 bytes are split into sequential indexed frames on the sender side and reassembled on the receiver side.
4. **Fault Diagnostics & EEPROM Logging:**
   * Each node monitors bus error flags (TX/RX error counters, timeout, missing ACK).
   * When a fault is detected (e.g., disconnected `CAN_H`/`CAN_L` wire), the node displays a warning on its LCD and logs the error code and counter into EEPROM so records persist across power cycles.
5. **External Monitoring (PC / Wireless):** Serial telemetry streams live counters, payloads, and fault flags to a PC-based graphical dashboard or an optional Wi-Fi/Bluetooth module.

---

## ðŸ“‚ Suggested Repository Structure

```text
arduino-mega-mcp2515-can-bus/
â”œâ”€â”€ node1_transmitter/
â”‚   â””â”€â”€ node1_transmitter.ino     # Node 1 firmware (TX/RX, GLCD, EEPROM)
â”œâ”€â”€ node2_receiver/
â”‚   â””â”€â”€ node2_receiver.ino        # Node 2 firmware (TX/RX, GLCD, EEPROM)
â”œâ”€â”€ dashboard/
â”‚   â””â”€â”€ can_monitor_dashboard.py  # Optional PC graphical dashboard script
â”œâ”€â”€ docs/
â”‚   â”œâ”€â”€ block_diagram.png         # System architecture diagram
â”‚   â””â”€â”€ wiring_diagram.png        # Pinout and bus termination schematic
â”œâ”€â”€ media/                        # Hardware photos & demo videos
â””â”€â”€ README.md
```

---

## ðŸš€ How to Run

1. Install the **Arduino IDE** and add the required CAN (`mcp_can` / `arduino-mcp2515`) and graphical LCD libraries via the Library Manager.
2. Wire **Node 1** and **Node 2** according to the pinout table above, connecting `CAN_H` to `CAN_H` and `CAN_L` to `CAN_L` with 120Î© termination on both ends.
3. Open `node1_transmitter.ino` and verify the MCP2515 crystal frequency (`MCP_8MHZ` or `MCP_16MHZ`) and baud rate (`CAN_500KBPS`).
4. Select **Arduino Mega or Mega 2560** and the correct COM port, then upload to Node 1.
5. Repeat the upload process for `node2_receiver.ino` on Node 2.
6. Power both nodes, observe communication status on the graphical LCDs, and press the push button to trigger live message exchanges.
7. Optionally disconnect one CAN line briefly to verify fault detection and EEPROM error logging.

---

## ðŸ”® Future Scope

* **Expanded Fault Diagnostics:** Full OBD-II / J1939-style diagnostic trouble code (DTC) reporting.
* **Advanced EEPROM Analytics:** Circular buffer ring-logging with RTC timestamps for historical fault review.
* **Multi-Frame Transport Protocol:** Full ISO-TP (ISO 15765-2) segmentation and flow control for large payloads.
* **PC Graphical Dashboard:** Real-time desktop dashboard displaying bus load, frame rates, error counts, and live graphs.
* **Wireless IoT Bridge:** Wi-Fi (ESP32) or Bluetooth (HC-05) gateway for cloud logging and mobile alerts.
* **Industrial Automation Deployment:** Integration with industrial sensors, relays, and motor drives over a multi-node CAN network.

---

## ðŸ“¸ Project Demonstration

Add photographs and videos of the completed hardware setup here.

**Suggested photographs:**
* Complete two-node CAN communication setup.
* Node 1 Arduino Mega and MCP2515 connections.
* Node 2 Arduino Mega and MCP2515 connections.
* Both graphical LCD displays showing communication status.
* Push-button communication demonstration.
* CAN communication fault detection demonstration.

---

## ðŸ“„ License

This project is open-source and intended for educational and academic use.
