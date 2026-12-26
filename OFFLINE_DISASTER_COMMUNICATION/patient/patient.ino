/*
building/ patient

RA-02 / SX1278 → ESP32
RA-02 pin	ESP32 pin
3.3V / VCC	3.3V
GND	GND
SCK	GPIO 18
MISO	GPIO 19
MOSI	GPIO 23
NSS / CS	GPIO 13
RESET	GPIO 26
DIO0	GPIO 25
DIO1–DIO5	Leave unconnected for this test



the SPI pins are:
SCK → GPIO 18
MISO → GPIO 19
MOSI → GPIO 23

ESP32 → ILI9341 TFT
ILI9341 Pin	ESP32 Pin	Purpose

VCC	3.3V	Power
GND	GND	Ground
CS	GPIO 5	TFT Chip Select
RESET / RST	GPIO 4	TFT Reset
DC / RS	GPIO 2	Data/Command
MOSI / SDI	GPIO 23	SPI Data
MISO / SDO	GPIO 19	SPI Data Out
SCK / CLK	GPIO 18	SPI Clock
LED / BL	3.3V	Backlight

ESP32 → XPT2046 Touch
XPT2046 Pin	ESP32 Pin	Purpose

VCC	3.3V	Power
GND	GND	Ground
T_CLK	GPIO 18	SPI Clock
T_CS	GPIO 15	Touch Chip Select
T_DIN	GPIO 23	SPI MOSI
T_DO	GPIO 19	SPI MISO
T_IRQ GPIO 27
*/
#include <SPI.h>
#include <XPT2046_Touchscreen.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <LoRa.h>

// Existing TFT wiring
#define TFT_CS     5
#define TFT_DC     2
#define TFT_RST    4

// Existing touch wiring
#define TOUCH_CS   15
#define TOUCH_IRQ  27

// LoRa wiring
#define LORA_CS    13
#define LORA_RST   26
#define LORA_DIO0  25
#define LORA_FREQ  433E6

XPT2046_Touchscreen touch(TOUCH_CS, TOUCH_IRQ);
Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);

String messageText = "";
const int MAX_MESSAGE_LENGTH = 100;

bool keyboardOpen = false;
bool showingReplyPopup = false;

// ---------- ORIGINAL TOUCH CALIBRATION ----------
bool readTouch(int &sx, int &sy) {
  if (!touch.touched()) return false;

  TS_Point p = touch.getPoint();

  // Keep your working equations unchanged
  sx = (-0.09325 * p.y) + 362.18;
  sy = (0.07059 * p.x) - 22.17;

  sx = constrain(sx, 0, 319);
  sy = constrain(sy, 0, 239);

  return true;
}

void waitForRelease() {
  while (touch.touched()) delay(10);
  delay(50);
}

// ---------- STATUS & INCOMING REPLY POPUPS ----------
void showStatus(const char *status) {
  tft.fillRect(30, 95, 260, 50, ILI9341_BLACK);
  tft.drawRect(30, 95, 260, 50, ILI9341_WHITE);
  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(42, 113);
  tft.print(status);
  delay(900);
}

void showCaregiverReply(String reply, int rssi) {
  showingReplyPopup = true;
  keyboardOpen = false;

  tft.fillScreen(ILI9341_BLACK);

  // Top Header
  tft.fillRect(0, 0, 320, 38, ILI9341_GREEN);
  tft.setTextColor(ILI9341_BLACK);
  tft.setTextSize(2);
  tft.setCursor(12, 11);
  tft.print("CAREGIVER REPLY:");

  // Reply Box
  tft.drawRect(10, 50, 300, 125, ILI9341_GREEN);
  tft.setTextColor(ILI9341_WHITE);
  if (reply.length() <= 12) {
    tft.setTextSize(3);
    tft.setCursor(24, 95);
  } else {
    tft.setTextSize(2);
    tft.setCursor(18, 65);
  }
  tft.println(reply);

  // Footer instructions
  tft.fillRect(0, 190, 320, 50, ILI9341_DARKGREY);
  tft.setTextColor(ILI9341_YELLOW);
  tft.setTextSize(2);
  tft.setCursor(18, 207);
  tft.print("TAP SCREEN TO DISMISS");
}

// ---------- RADIO ----------
void sendMessage(String msg) {
  Serial.print("Sending: ");
  Serial.println(msg);

  LoRa.beginPacket();
  LoRa.print(msg);
  int result = LoRa.endPacket();

  if (result == 1) {
    Serial.println("LoRa packet transmitted.");
    showStatus("MESSAGE SENT");
  } else {
    Serial.println("LoRa transmission failed.");
    showStatus("SEND FAILED");
  }
}

// ---------- HOME SCREEN ----------
void drawHome() {
  keyboardOpen = false;
  showingReplyPopup = false;
  tft.fillScreen(ILI9341_BLACK);

  tft.fillRect(0, 0, 160, 120, ILI9341_BLUE);
  tft.fillRect(160, 0, 160, 120, ILI9341_RED);
  tft.fillRect(0, 120, 160, 120, ILI9341_GREEN);
  tft.fillRect(160, 120, 160, 120, ILI9341_ORANGE);

  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);

  tft.setCursor(22, 50);
  tft.print("NEED FOOD");

  tft.setCursor(174, 50);
  tft.print("EMERGENCY");

  tft.setCursor(43, 170);
  tft.print("SAFE");

  tft.setCursor(166, 155);
  tft.print("CUSTOM");
  tft.setCursor(166, 179);
  tft.print("MESSAGE");
}

// ---------- KEYBOARD HELPERS ----------
void drawKey(int x, int y, int w, int h, const char *label) {
  tft.fillRoundRect(x, y, w, h, 3, ILI9341_DARKGREY);
  tft.drawRoundRect(x, y, w, h, 3, ILI9341_WHITE);

  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(2);

  int textWidth = strlen(label) * 12;
  tft.setCursor(x + (w - textWidth) / 2, y + (h - 16) / 2);
  tft.print(label);
}

void drawKeyRow(const char *keys, int y, int startX) {
  int count = strlen(keys);
  int w = 30;
  int h = 25;
  int gap = 2;

  for (int i = 0; i < count; i++) {
    char label[2] = {keys[i], '\0'};
    drawKey(startX + i * (w + gap), y, w, h, label);
  }
}

void drawKeyboard() {
  keyboardOpen = true;
  tft.fillScreen(ILI9341_BLACK);

  tft.setTextColor(ILI9341_WHITE);
  tft.setTextSize(1);
  tft.setCursor(4, 3);
  tft.print("TYPE MESSAGE (MAX 100)");

  // Message preview
  tft.drawRect(3, 16, 314, 36, ILI9341_WHITE);
  tft.setTextSize(2);
  tft.setCursor(7, 25);

  if (messageText.length() > 25) {
    tft.print(messageText.substring(messageText.length() - 25));
  } else {
    tft.print(messageText);
  }

  // Full QWERTY letter rows
  drawKeyRow("QWERTYUIOP", 56, 4);
  drawKeyRow("ASDFGHJKL", 84, 20);
  drawKeyRow("ZXCVBNM", 112, 52);

  // Editing controls
  drawKey(4,   142, 94, 26, "SPACE");
  drawKey(102, 142, 64, 26, "DEL");
  drawKey(172, 142, 68, 26, "CLEAR");
  drawKey(246, 142, 70, 26, "SHIFT");

  // Bottom controls
  drawKey(20, 178, 130, 32, "SEND");
  drawKey(170, 178, 130, 32, "CANCEL");
}

// ---------- KEYBOARD TOUCH HANDLER ----------
void handleKeyboardTouch(int x, int y) {
  if (y >= 56 && y <= 81 && x >= 4 && x < 324) {
    const char *keys = "QWERTYUIOP";
    int index = (x - 4) / 32;
    if (index >= 0 && index < 10) messageText += keys[index];
  }
  else if (y >= 84 && y <= 109 && x >= 20 && x < 317) {
    const char *keys = "ASDFGHJKL";
    int index = (x - 20) / 32;
    if (index >= 0 && index < 9) messageText += keys[index];
  }
  else if (y >= 112 && y <= 137 && x >= 52 && x < 276) {
    const char *keys = "ZXCVBNM";
    int index = (x - 52) / 32;
    if (index >= 0 && index < 7) messageText += keys[index];
  }
  else if (y >= 142 && y <= 168 && x >= 4 && x < 98) {
    messageText += ' ';
  }
  else if (y >= 142 && y <= 168 && x >= 102 && x < 166) {
    if (messageText.length() > 0) messageText.remove(messageText.length() - 1);
  }
  else if (y >= 142 && y <= 168 && x >= 172 && x < 240) {
    messageText = "";
  }
  else if (y >= 178 && y <= 210 && x >= 20 && x < 150) {
    if (messageText.length() > 0) {
      String outgoing = messageText;
      keyboardOpen = false;
      drawHome();
      sendMessage(outgoing);
      drawHome();
      return;
    }
  }
  else if (y >= 178 && y <= 210 && x >= 170 && x < 300) {
    messageText = "";
    drawHome();
    return;
  }

  if (messageText.length() > MAX_MESSAGE_LENGTH) {
    messageText.remove(MAX_MESSAGE_LENGTH);
  }

  drawKeyboard();
}

// ---------- SETUP ----------
void setup() {
  Serial.begin(115200);
  delay(500);

  // Pull all SPI CS pins HIGH before initializing bus
  pinMode(TFT_CS, OUTPUT);
  digitalWrite(TFT_CS, HIGH);
  pinMode(TOUCH_CS, OUTPUT);
  digitalWrite(TOUCH_CS, HIGH);
  pinMode(LORA_CS, OUTPUT);
  digitalWrite(LORA_CS, HIGH);

  SPI.begin(18, 19, 23);

  tft.begin();
  tft.setRotation(1);

  touch.begin();
  touch.setRotation(0);

  LoRa.setPins(LORA_CS, LORA_RST, LORA_DIO0);

  Serial.println("Patient communication device");

  if (!LoRa.begin(LORA_FREQ)) {
    Serial.println("LoRa init failed. Check wiring.");
    tft.fillScreen(ILI9341_BLACK);
    tft.setTextColor(ILI9341_RED);
    tft.setTextSize(2);
    tft.setCursor(10, 70);
    tft.print("LORA FAILED");
    while (true) delay(1000);
  }

  Serial.println("LoRa initialized.");
  drawHome();
}

// ---------- MAIN LOOP ----------
void loop() {
  // 1. Listen for incoming reply from Caregiver
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String reply = "";
    while (LoRa.available()) {
      reply += (char)LoRa.read();
    }
    int rssi = LoRa.packetRssi();
    Serial.print("Reply from Caregiver: ");
    Serial.println(reply);

    showCaregiverReply(reply, rssi);
  }

  // 2. Check for Touch Input
  int x, y;
  if (!readTouch(x, y)) return;

  // If a caregiver reply popup is on screen, tapping anywhere dismisses it
  if (showingReplyPopup) {
    drawHome();
    waitForRelease();
    return;
  }

  if (keyboardOpen) {
    handleKeyboardTouch(x, y);
    waitForRelease();
    return;
  }

  // Home screen: four quadrants
  if (x < 160 && y < 120) {
    sendMessage("NEED FOOD");
    drawHome();
  }
  else if (x >= 160 && y < 120) {
    sendMessage("EMERGENCY");
    drawHome();
  }
  else if (x < 160 && y >= 120) {
    sendMessage("SAFE");
    drawHome();
  }
  else {
    messageText = "";
    drawKeyboard();
  }

  waitForRelease();
}