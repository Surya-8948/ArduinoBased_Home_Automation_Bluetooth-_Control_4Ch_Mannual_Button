/*
 * ============================================================
 *  4-CHANNEL HOME AUTOMATION - ARDUINO UNO + HC-05
 *  Mobile App (Bluetooth) + Manual Buttons
 *  Non-Blocking | Production Grade
 * ============================================================
 *
 * FEATURES:
 *  - 4 Relay Channels, controlled by Bluetooth OR button
 *  - Both controls stay in SYNC (button press updates app status)
 *  - 100% Non-Blocking: No delay() anywhere. Uses millis()
 *  - Button Debounce (40ms) - no false triggers
 *  - EEPROM Memory: Remembers last ON/OFF after power cut
 *  - Staggered Power-On: Relays turn ON one-by-one (no surge)
 *  - Watchdog Timer: Auto-reset if code ever hangs
 *  - Long-Press Any Button (1.5s) = ALL OFF (safety)
 *  - Heartbeat LED on Pin 13 (shows system is alive)
 *  - Safe Boot: Relays stay OFF during startup, no glitch
 *
 * WIRING:
 *  HC-05:  VCC -> 5V | GND -> GND | TX -> D0 | RX -> D1*
 *          * RX needs 1k + 2k voltage divider (5V -> 3.3V)
 *  Relays: IN1->D6  IN2->D7  IN3->D8  IN4->D9   (Active LOW)
 *  Buttons: D2,D3,D4,D5 -> Button -> GND (Internal Pull-up ON)
 *  LEDs:   A0,A1,A2,A3 -> 220 ohm resistor -> GND
 *  Heartbeat LED: D13 (Built-in LED on Uno)
 *
 * BLUETOOTH COMMANDS (from any Bluetooth Terminal app):
 *  1ON / 1OFF / 1TOGGLE   -> Channel 1 (same for 2,3,4)
 *  1 / 2 / 3 / 4          -> Toggle that channel (simple apps)
 *  ALLON / ALLOFF         -> All channels
 *  STATUS                 -> Get all 4 channel states
 *  PING                   -> Reply: PONG (test connection)
 *  HELP                   -> List all commands
 *
 * UPLOAD NOTE: Disconnect HC-05 TX/RX wires while uploading,
 *              or press RESET on Uno during upload.
 *
 * Author: Arena Agent | Version: 1.0 Production
 * ============================================================
 */

#include <EEPROM.h>
#include <avr/wdt.h>

// ---------------- CONFIGURATION ----------------
#define BAUD_RATE       9600
#define RELAY_ON        LOW    // Most relay modules are Active LOW
#define RELAY_OFF       HIGH
#define DEBOUNCE_MS     40     // Button debounce time
#define LONG_PRESS_MS   1500   // Hold button this long = ALL OFF
#define STARTUP_DELAY   300    // Stagger between relays at boot
#define BT_TIMEOUT_MS   120    // Process BT line if no newline in 120ms
#define EEPROM_ADDR     0      // EEPROM start address for states

const uint8_t RELAY_PINS[4]  = {6, 7, 8, 9};
const uint8_t BUTTON_PINS[4] = {2, 3, 4, 5};
const uint8_t LED_PINS[4]    = {A0, A1, A2, A3};
const uint8_t HEARTBEAT_PIN  = 13;

// ---------------- CHANNEL STATE ----------------
struct Channel {
  bool state;                 // true = ON, false = OFF
  uint8_t lastRawButton;      // last raw button reading
  uint8_t stableButton;       // debounced button state
  unsigned long lastChange;   // last debounce timer
  unsigned long pressStart;   // when button was pressed (for long-press)
  bool longPressDone;         // long-press already triggered
};

Channel ch[4];
char btBuffer[32];
uint8_t btIndex = 0;
unsigned long lastBtRx = 0;
unsigned long lastHeartbeat = 0;
bool heartbeatState = false;

// For staggered startup
unsigned long startupTime = 0;
uint8_t startupIndex = 0;
bool startupDone = false;

// ---------------- SETUP ----------------
void setup() {
  wdt_enable(WDTO_8S);  // Watchdog: reset if loop hangs >8s

  Serial.begin(BAUD_RATE);

  // 1. SAFETY FIRST: Set relay pins HIGH (OFF) BEFORE pinMode
  //    This prevents any relay glitch during boot
  for (int i = 0; i < 4; i++) 
  {
    digitalWrite(RELAY_PINS[i], RELAY_OFF);
  }

  // 2. Load saved states from EEPROM & init hardware
  for (int i = 0; i < 4; i++) 
  {
    ch[i].state = (EEPROM.read(EEPROM_ADDR + i) == 1);
    ch[i].lastRawButton = HIGH;
    ch[i].stableButton = HIGH;
    ch[i].lastChange = 0;
    ch[i].pressStart = 0;
    ch[i].longPressDone = false;

    pinMode(RELAY_PINS[i], OUTPUT);
    digitalWrite(RELAY_PINS[i], RELAY_OFF); // Keep OFF for now

    pinMode(BUTTON_PINS[i], INPUT_PULLUP);
    pinMode(LED_PINS[i], OUTPUT);
    digitalWrite(LED_PINS[i], LOW);
  }

  pinMode(HEARTBEAT_PIN, OUTPUT);

  // 3. Staggered startup begins (non-blocking, handled in loop)
  startupTime = millis();
  startupIndex = 0;
  startupDone = false;

  // Wait briefly for Bluetooth to be ready (non-blocking handled in loop,
  // but we send welcome after short time in loop via startupDone flag)
}

// ---------------- MAIN LOOP (100% Non-Blocking) ----------------
void loop()
 {
  wdt_reset(); // Feed watchdog every loop

  handleStartup();      // Staggered relay turn-on at boot
  handleButtons();      // Manual buttons with debounce + long-press
  handleBluetooth();    // Bluetooth commands
  handleHeartbeat();    // Built-in LED blink every 500ms
}

// ---------------- STAGGERED STARTUP ----------------
void handleStartup() {
  if (startupDone) return;

  if (millis() - startupTime >= STARTUP_DELAY) {
    startupTime = millis();

    // Turn ON next channel that was saved as ON in EEPROM
    while (startupIndex < 4 && !ch[startupIndex].state) {
      startupIndex++;
    }
    if (startupIndex < 4) {
      applyState(startupIndex, true);
      startupIndex++;
    } else {
      startupDone = true;
      sendWelcome();
    }
  }
}

void sendWelcome() {
  Serial.println("HOME-AUTO v1.0 READY");
  Serial.println("Send HELP for commands");
  sendStatus();
}

// ---------------- BUTTONS (Debounce + Long Press) ----------------
void handleButtons() {
  unsigned long now = millis();

  for (int i = 0; i < 4; i++) {
    uint8_t raw = digitalRead(BUTTON_PINS[i]);

    // Debounce: only accept if stable for DEBOUNCE_MS
    if (raw != ch[i].lastRawButton) {
      ch[i].lastRawButton = raw;
      ch[i].lastChange = now;
    }
    if (now - ch[i].lastChange < DEBOUNCE_MS) continue;

    if (raw != ch[i].stableButton) {
      ch[i].stableButton = raw;

      if (raw == LOW) { // Button PRESSED (falling edge)
        ch[i].pressStart = now;
        ch[i].longPressDone = false;
      } else { // Button RELEASED (rising edge) -> Toggle
        if (!ch[i].longPressDone) {
          toggleChannel(i, "BTN");
        }
      }
    }

    // Long-press detection: hold > LONG_PRESS_MS = ALL OFF
    if (ch[i].stableButton == LOW && !ch[i].longPressDone) {
      if (now - ch[i].pressStart >= LONG_PRESS_MS) {
        ch[i].longPressDone = true;
        setAll(false, "LONGPRESS");
      }
    }
  }
}

// ---------------- BLUETOOTH ----------------
void handleBluetooth() 
{
  while (Serial.available())
   {
    char c = Serial.read();
    lastBtRx = millis();

    if (c == '\n' || c == '\r') 
    {
      if (btIndex > 0) {
        btBuffer[btIndex] = '\0';
        processCommand(btBuffer);
        btIndex = 0;
      }
    } 
    else if (btIndex < sizeof(btBuffer) - 1)
     {
      btBuffer[btIndex++] = c;
    }
    // else: buffer full -> ignore extra chars (overflow protection)
  }

  // Timeout: if app didn't send newline, process after idle time
  if (btIndex > 0 && millis() - lastBtRx >= BT_TIMEOUT_MS) 
  {
    btBuffer[btIndex] = '\0';
    processCommand(btBuffer);
    btIndex = 0;
  }
}

void processCommand(const char* rawCmd)
 {
  // Clean command: uppercase, remove spaces/colons/dashes
  char cmd[32];
  uint8_t j = 0;
  for (uint8_t i = 0; rawCmd[i] != '\0' && j < sizeof(cmd) - 1; i++)
   {
    char c = rawCmd[i];
    if (c == ' ' || c == ':' || c == '-' || c == '_' || c == '\t') continue;
    if (c >= 'a' && c <= 'z') c -= 32; // to uppercase
    cmd[j++] = c;
  }
  cmd[j] = '\0';
  if (j == 0) return;

  // --- Single digit toggle: "1", "2", "3", "4" ---
  if (j == 1 && cmd[0] >= '1' && cmd[0] <= '4') 
  {
    toggleChannel(cmd[0] - '1', "BT");
    return;
  }

  // --- Channel ON/OFF/TOGGLE: "1ON", "2OFF", "3TOGGLE", "R1ON" ---
  // Support optional 'R' prefix: R1ON, R2OFF
  const char* p = cmd;
  if (p[0] == 'R') p++;
  if (p[0] >= '1' && p[0] <= '4')
   {
    uint8_t idx = p[0] - '1';
    if (strcmp(p + 1, "ON") == 0)       setChannel(idx, true, "BT");
    else if (strcmp(p + 1, "OFF") == 0) setChannel(idx, false, "BT");
    else if (strcmp(p + 1, "TOGGLE") == 0 || strcmp(p + 1, "T") == 0) toggleChannel(idx, "BT");
    else Serial.println("ERR: Use 1ON / 1OFF / 1TOGGLE");
    return;
  }

  // --- Global commands ---
  if (strcmp(cmd, "ALLON") == 0)       setAll(true, "BT");
  else if (strcmp(cmd, "ALLOFF") == 0) setAll(false, "BT");
  else if (strcmp(cmd, "STATUS") == 0) sendStatus();
  else if (strcmp(cmd, "PING") == 0)   Serial.println("PONG");
  else if (strcmp(cmd, "HELP") == 0)   sendHelp();
  else
   {
    Serial.print("ERR: Unknown command: ");
    Serial.println(rawCmd);
    Serial.println("Send HELP");
  }
}

void sendHelp()
 {
  Serial.println("--- COMMANDS ---");
  Serial.println("1ON 1OFF 1TOGGLE (use 1-4)");
  Serial.println("ALLON / ALLOFF");
  Serial.println("STATUS / PING / HELP");
  Serial.println("Hold any button 1.5s = ALL OFF");
}

void sendStatus()
 {
  Serial.print("STATUS:");
  for (int i = 0; i < 4; i++)
   {
    Serial.print(ch[i].state ? "1" : "0");
    if (i < 3) Serial.print(",");
  }
  Serial.println();
  for (int i = 0; i < 4; i++) 
  {
    Serial.print("CH");
    Serial.print(i + 1);
    Serial.print("=");
    Serial.println(ch[i].state ? "ON" : "OFF");
  }
}

// ---------------- CHANNEL CONTROL ----------------
void applyState(uint8_t idx, bool on) 
{
  ch[idx].state = on;
  digitalWrite(RELAY_PINS[idx], on ? RELAY_ON : RELAY_OFF);
  digitalWrite(LED_PINS[idx], on ? HIGH : LOW);
  EEPROM.update(EEPROM_ADDR + idx, on ? 1 : 0); // Save to memory
}

void setChannel(uint8_t idx, bool on, const char* src)
 {
  applyState(idx, on);
  Serial.print("CH");
  Serial.print(idx + 1);
  Serial.print(on ? " ON" : " OFF");
  Serial.print(" [");
  Serial.print(src);
  Serial.println("]");
}

void toggleChannel(uint8_t idx, const char* src) 
{
  setChannel(idx, !ch[idx].state, src);
}

void setAll(bool on, const char* src)
 {
  for (int i = 0; i < 4; i++) applyState(i, on);
  Serial.print(on ? "ALL ON" : "ALL OFF");
  Serial.print(" [");
  Serial.print(src);
  Serial.println("]");
  sendStatus();
}

// ---------------- HEARTBEAT ----------------
void handleHeartbeat() 
{
  if (millis() - lastHeartbeat >= 500) 
  {
    lastHeartbeat = millis();
    heartbeatState = !heartbeatState;
    digitalWrite(HEARTBEAT_PIN, heartbeatState ? HIGH : LOW);
  }
}
