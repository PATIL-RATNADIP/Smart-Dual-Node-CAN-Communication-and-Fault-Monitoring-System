Smart Dual-Node CAN Communication and Fault Monitoring System

!Arduino !Protocol !Controller !Display !Academic Year

Design and Implementation of a Bidirectional CAN Bus Communication and Fault Monitoring System Using Arduino Mega 2560

Submitted by Ratnadip Sanjay Patil
Department of Electrical Engineering

📌 Overview

This project implements a bidirectional Controller Area Network (CAN) Bus Communication and Fault Monitoring System using two Arduino Mega 2560 boards and two MCP2515 CAN controller modules.

Each Arduino operates as an independent CAN node connected through a shared CAN Bus (CANH and CANL) operating at 500 kbps.

The system uses two 128×64 graphical LCD displays (ST7920), allowing each node to display received messages and communication status in real time.

Two push buttons are provided to initiate communication between the nodes. When a button is pressed on one node, a CAN message is transmitted to the other node, where the received message is displayed on its graphical LCD.

The system also implements heartbeat monitoring to detect communication loss between the two nodes.

✨ Features
Bidirectional CAN Communication: Both Node 1 and Node 2 can independently transmit and receive messages.
Dual-Node Architecture: Uses two Arduino Mega 2560 controllers as independent CAN nodes.
Real-Time LCD Display: Displays received messages and CAN communication status using 128×64 graphical LCDs.
Push-Button Communication: Each node has an individual push button to initiate CAN message transmission.
Heartbeat Monitoring: Periodic heartbeat messages are exchanged between both nodes.
Communication Fault Detection: Displays a communication fault when a valid heartbeat is not received within the configured timeout.
CAN Controller Initialization Check: Checks MCP2515 reset, bitrate configuration and operating-mode setup.
SPI Interfacing: Uses the Arduino Mega hardware SPI interface for MCP2515 communication.
Scalable Architecture: Can be extended to support additional CAN nodes and sensor-based communication.
🛠️ Hardware Requirements
Component	Quantity	Description
Arduino Mega 2560	2	Main microcontrollers (Node 1 and Node 2)
MCP2515 CAN Modules	2	CAN controller and transceiver modules (8 MHz crystal configuration)
128×64 Graphical LCD	2	ST7920 graphical displays
10kΩ Potentiometer	2	LCD contrast adjustment
Push Buttons	2	Communication trigger buttons
120Ω Termination Resistors	2	CAN bus termination at both physical ends
Jumper Wires	As required	Hardware connections
USB Cables	2	Programming and power supply
Breadboard	As required	Circuit assembly
💻 Software Requirements
Arduino IDE
SPI Library (built-in Arduino library)
MCP_CAN Library (MCP2515 CAN controller)
U8g2 Library (128×64 graphical LCD)
C/C++ programming language
Library Installation

Install the following libraries through Arduino IDE Library Manager:

Search for MCP_CAN and install the compatible MCP_CAN library.
Search for U8g2 and install the library by olikraus.
SPI is included with the Arduino IDE.

Important: The firmware uses mcp_can.h for CAN communication. Both node programs must use the same compatible library.

🔌 Hardware Connections
1. MCP2515 to Arduino Mega 2560

The following connections are identical for both nodes.

MCP2515 Pin	Arduino Mega 2560 Pin
VCC	5V (subject to module voltage requirements)
GND	GND
CS	Digital Pin 53
SO (MISO)	Digital Pin 50
SI (MOSI)	Digital Pin 51
SCK	Digital Pin 52
INT	Digital Pin 2 (not used by the polling firmware)
2. ST7920 128×64 LCD Connections

Both graphical LCDs use the same serial-mode wiring.

LCD Pin	Arduino Mega 2560 Pin
GND	GND
VCC	5V
V0	Middle pin of 10kΩ potentiometer
RS/CS	Digital Pin 10
RW/SID	Digital Pin 11
E	Digital Pin 13
PSB	GND
RST	Digital Pin 8
VOUT	LCD contrast circuit as specified by module
LED+	Backlight supply (as specified by module)
LED-	GND

LCD Contrast Potentiometer:

One outside pin → 5V
Other outside pin → GND
Middle pin → LCD V0
3. Push Button Connections

Each Arduino has one push button.

Node	Arduino Pin	Connection
Node 1	Digital Pin 3	Push button to GND
Node 2	Digital Pin 3	Push button to GND

The firmware uses INPUT_PULLUP, so an external pull-up resistor is not required.

4. CAN Bus Connections

Connect both MCP2515 CAN transceiver modules using the following arrangement:

Node 1	Node 2
CANH	CANH
CANL	CANL
GND	GND

CAN Bus Termination:

Connect a 120Ω resistor between CANH and CANL at each physical end of the CAN bus.

With both termination resistors connected, the expected resistance measured between CANH and CANL (with power OFF) is approximately 60Ω.

⚙️ CAN Communication Configuration
Parameter	Configuration
CAN Controller	MCP2515
CAN Transceiver	Module-integrated CAN transceiver
Communication Speed	500 kbps
CAN Frame Type	Standard CAN (11-bit)
Oscillator Frequency	8 MHz (verify module crystal)
Interface	SPI
Node 1 Heartbeat ID	0x101
Node 2 Heartbeat ID	0x102
Node 1 Button Message ID	0x201
Node 2 Button Message ID	0x202
Heartbeat Interval	500 ms
Communication Fault Timeout	2500 ms
CAN Message Identification
CAN ID	Message Description
0x101	Node 1 heartbeat
0x102	Node 2 heartbeat
0x201	Node 1 button event
0x202	Node 2 button event
Heartbeat Monitoring

Both nodes periodically transmit heartbeat messages to indicate that they are active.

Each receiving node monitors the time since the last valid heartbeat.

If no heartbeat is received within 2500 milliseconds, the LCD displays:

CAN: COMMUNICATION FAULT

When heartbeat communication resumes, the status changes back to:

CAN: COMMUNICATION OK

Note: Heartbeat timeout detects loss of received heartbeat messages. It does not independently identify every physical-layer fault or CAN controller error.

📂 Suggested Repository Structure
text
Smart-Dual-Node-CAN-Communication/
│
├── node1/
│   └── node1.ino
│
├── node2/
│   └── node2.ino
│
├── images/
│   ├── project_setup.jpg
│   ├── node1_lcd.jpg
│   ├── node2_lcd.jpg
│   ├── block_diagram.png
│   └── wiring_diagram.png
│
├── documentation/
│   └── project_report.pdf
│
└── README.md

🚀 How to Run the Project
Step 1: Install Required Libraries

Install the MCP_CAN and U8g2 libraries through Arduino IDE Library Manager.

Step 2: Assemble the Hardware
Connect the first Arduino Mega 2560 to its MCP2515 module.
Connect the second Arduino Mega 2560 to its MCP2515 module.
Connect each 128×64 LCD to its respective Arduino.
Connect one push button to Digital Pin 3 on each Arduino.
Connect CANH, CANL and common GND between the two MCP2515 modules.
Install 120Ω termination resistors at both ends of the CAN bus.
Step 3: Upload Firmware

Upload the separate firmware files:

node1.ino → First Arduino Mega 2560.
node2.ino → Second Arduino Mega 2560.

Both programs use the same CAN bitrate and the correct oscillator setting for their respective MCP2515 modules.

Step 4: Power the System

Power both Arduino boards and verify that the graphical LCDs initialize correctly.

Step 5: Test Bidirectional Communication
Press the push button on Node 1.
Node 1 sends a CAN message with identifier 0x201.
Node 2 receives the message and displays NODE 1 BUTTON PRESSED.
Press the push button on Node 2.
Node 2 sends a CAN message with identifier 0x202.
Node 1 receives the message and displays NODE 2 BUTTON PRESSED.
Step 6: Test Communication Fault Detection

Disconnect one node from the CAN communication network.

The other node should detect the absence of heartbeat messages and display:

CAN: COMMUNICATION FAULT

Reconnect the CAN network and verify that communication resumes.

📊 Expected Output
Node 1 LCD Display
text
    CAN BUS SYSTEM
--------------------
NODE 1

RX MESSAGE:
NODE 2 BUTTON PRESSED

--------------------
CAN: COMMUNICATION OK

Node 2 LCD Display
text
    CAN BUS SYSTEM
--------------------
NODE 2

RX MESSAGE:
NODE 1 BUTTON PRESSED

--------------------
CAN: COMMUNICATION OK

Communication Fault Display
text
    CAN BUS SYSTEM
--------------------
NODE 1

RX MESSAGE:
WAITING FOR NODE 2

--------------------
CAN: COMMUNICATION
FAULT

🔍 Troubleshooting
Problem	Possible Solution
CAN communication fault	Check CANH, CANL and common GND
Incorrect oscillator configuration	Verify whether the MCP2515 crystal is 8 MHz or 16 MHz
CAN initialization failure	Check SPI connections and MCP2515 power
LCD blank display	Check LCD contrast potentiometer and PSB connection
LCD displays incorrect characters	Verify LCD wiring and U8g2 constructor
Button does not work	Check Digital Pin 3 and GND connection
Communication works in only one direction	Check both node programs, CAN IDs and wiring
CAN bus resistance is incorrect	Check the 120Ω termination resistors
⚠️ Limitations
The current implementation supports two CAN communication nodes.
Heartbeat monitoring uses a fixed 2500 ms timeout.
Message counters and communication states are stored in RAM.
Button messages are event-based.
Application-level acknowledgement and retransmission are not implemented.
Communication fault detection is based on heartbeat reception and does not provide complete CAN bus diagnostics.
The CAN communication speed is configured for 500 kbps.
🔮 Future Scope
Add multiple CAN nodes to create a larger distributed communication network.
Integrate temperature, voltage, current and other industrial sensors.
Implement application-level acknowledgement and retransmission.
Develop advanced CAN bus fault diagnostics.
Add message counters and error logging using EEPROM.
Implement longer data messages using multi-frame CAN communication.
Add real-time monitoring through a PC-based graphical dashboard.
Integrate wireless monitoring using Wi-Fi or Bluetooth.
Develop an industrial automation and monitoring application using CAN communication.
📸 Project Demonstration

Add photographs and videos of the completed hardware setup here.

Suggested photographs:

Complete two-node CAN communication setup.
Node 1 Arduino Mega and MCP2515 connections.
Node 2 Arduino Mega and MCP2515 connections.
Both graphical LCD displays showing communication status.
Push-button communication demonstration.
CAN communication fault detection demonstration.
📄 License

This project is intended for educational, academic and research purposes.

You may use, modify and extend this project with appropriate acknowledgement of the original work.

👨‍💻 Author

Ratnadip Sanjay Patil
Department of Electrical Engineering
Academic Year: 2026–2027

Project: Smart Dual-Node CAN Communication and Fault Monitoring System

Platform: Arduino Mega 2560
Communication Protocol: CAN Bus
CAN Controller: MCP2515
Display: ST7920 128×64 Graphical LCD

⭐ If you find this project useful, consider giving the repository a star on GitHub!
