
#include <SPI.h>
#include <mcp2515.h>
#include <U8g2lib.h>
#include <string.h>

// NODE 2
#define NODE_ID 2

#define CAN_CS 53
#define BUTTON_PIN 3

// Change to MCP_8MHZ if crystal is 8 MHz
#define MCP_CLOCK MCP_16MHZ

// LCD: ST7920 128x64
U8G2_ST7920_128X64_F_SW_SPI lcd(
  U8G2_R0,
  13,  // E
  11,  // SID
  10,  // CS
  8    // RST
);

MCP2515 canController(CAN_CS);

struct can_frame txMsg;
struct can_frame rxMsg;

unsigned long lastHeartbeat = 0;
unsigned long lastReceived = 0;
unsigned long lastButtonTime = 0;
unsigned long lastDisplay = 0;

const unsigned long HEARTBEAT_INTERVAL = 500;
const unsigned long FAULT_TIMEOUT = 2500;
const unsigned long DEBOUNCE_TIME = 50;

bool previousButton = HIGH;
bool canFault = true;
bool sendFault = false;

char receivedText[22] = "WAITING FOR NODE 1";


// SEND CAN MESSAGE
bool sendCAN(uint16_t id, byte value) {
  txMsg.can_id = id;
  txMsg.can_dlc = 1;
  txMsg.data[0] = value;

  return canController.sendMessage(&txMsg)
         == MCP2515::ERROR_OK;
}


// LCD DISPLAY
void updateLCD() {
  lcd.clearBuffer();

  lcd.setFont(u8g2_font_5x8_tf);

  lcd.drawStr(25, 9, "CAN BUS SYSTEM");
  lcd.drawHLine(0, 12, 128);

  lcd.drawStr(0, 23, "NODE 2");

  lcd.drawStr(0, 34, "RX MESSAGE:");

  lcd.drawStr(0, 45, receivedText);

  lcd.drawHLine(0, 50, 128);

  if (canFault) {
    lcd.drawStr(0, 60, "CAN: COMMUNICATION FAULT");
  }
  else if (sendFault) {
    lcd.drawStr(0, 60, "CAN: TX ERROR");
  }
  else {
    lcd.drawStr(0, 60, "CAN: COMMUNICATION OK");
  }

  lcd.sendBuffer();
}


// SETUP
void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // Hardware SPI setup for MCP2515
  pinMode(CAN_CS, OUTPUT);
  digitalWrite(CAN_CS, HIGH);
  SPI.begin();

  lcd.begin();

  lcd.clearBuffer();
  lcd.setFont(u8g2_font_6x10_tf);
  lcd.drawStr(15, 25, "NODE 2 STARTING");
  lcd.drawStr(15, 42, "PLEASE WAIT...");
  lcd.sendBuffer();

  // Reset MCP2515
  if (canController.reset() != MCP2515::ERROR_OK) {
    lcd.clearBuffer();
    lcd.drawStr(5, 30, "MCP RESET ERROR");
    lcd.sendBuffer();
    while (1);
  }

  // Configure CAN bitrate
  if (canController.setBitrate(
        CAN_500KBPS, MCP_CLOCK) != MCP2515::ERROR_OK) {
    lcd.clearBuffer();
    lcd.drawStr(5, 30, "BITRATE ERROR");
    lcd.sendBuffer();
    while (1);
  }

  // Normal CAN mode
  if (canController.setNormalMode() != MCP2515::ERROR_OK) {
    lcd.clearBuffer();
    lcd.drawStr(5, 30, "CAN MODE ERROR");
    lcd.sendBuffer();
    while (1);
  }

  lastReceived = millis();

  delay(500);
  updateLCD();
}


// MAIN LOOP
void loop() {
  unsigned long now = millis();

  // 1. SEND HEARTBEAT TO NODE 1
  if (now - lastHeartbeat >= HEARTBEAT_INTERVAL) {
    lastHeartbeat = now;

    if (!sendCAN(0x102, 0x01)) {
      sendFault = true;
    }
    else {
      sendFault = false;
    }
  }


  // 2. RECEIVE ALL AVAILABLE CAN MESSAGES
  for (byte i = 0; i < 10; i++) {

    if (canController.readMessage(&rxMsg)
        != MCP2515::ERROR_OK) {
      break;
    }

    // NODE 1 HEARTBEAT
    if (rxMsg.can_id == 0x101 && rxMsg.can_dlc >= 1) {
      lastReceived = now;
    }

    // NODE 1 BUTTON PRESSED
    else if (rxMsg.can_id == 0x201 && rxMsg.can_dlc >= 1) {
      lastReceived = now;
      strcpy(receivedText, "NODE 1 BUTTON PRESSED");
    }
  }


  // 3. CHECK COMMUNICATION
  canFault = (now - lastReceived > FAULT_TIMEOUT);


  // 4. CHECK NODE 2 BUTTON
  bool buttonState = digitalRead(BUTTON_PIN);

  if (buttonState == LOW &&
      previousButton == HIGH &&
      now - lastButtonTime >= DEBOUNCE_TIME) {

    lastButtonTime = now;

    if (sendCAN(0x202, 0x01)) {
      strcpy(receivedText, "SENT TO NODE 1");
      sendFault = false;
    }
    else {
      sendFault = true;
    }
  }

  previousButton = buttonState;


  // 5. UPDATE LCD
  if (now - lastDisplay >= 200) {
    lastDisplay = now;
    updateLCD();
  }
}
