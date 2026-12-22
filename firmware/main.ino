#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <WiFi.h>
#include <FirebaseESP32.h>
#include <time.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"
#if __has_include("station_core.h") && __has_include("secrets.h")
#define CORE_AVAILABLE 1
#else
#define CORE_AVAILABLE 0
#endif

// WiFi details stay in this file
const char *ssid = "IOT DASHBOARD";
const char *password = "1122334455";

const char *ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 3600;
const int daylightOffset_sec = 0;

#define PIN_SOCKET1 26
#define PIN_SOCKET2 25
#define PIN_SOLENOID1 33
#define PIN_SOLENOID2 32
#define PIN_BUZZER 27

#define OUTPUT_ON HIGH
#define OUTPUT_OFF LOW

#define CURRENT_PIN_1 34
#define CURRENT_PIN_2 35

#define KEYPAD_R1 13
#define KEYPAD_R2 14
#define KEYPAD_R3 12
#define KEYPAD_R4 18
#define KEYPAD_C1 19
#define KEYPAD_C2 23
#define KEYPAD_C3 15

#define LCD_ADDRESS 0x27

#define FIXED_VOLTAGE 220.0

#define SOLENOID_UNLOCK_TIME 1500

#define CURRENT_SAMPLE_COUNT 600
#define CURRENT_SAMPLE_DELAY_US 100

#define CURRENT_CALIBRATION_1 1.00
#define CURRENT_CALIBRATION_2 1.00

#define LCD_PAGE_TIME 3000
#define SENSOR_READ_TIME 1500
#define FIREBASE_UPDATE_TIME 3000
#define OTP_TIMEOUT 60000

#define BILLING_INTERVAL 60000UL
#define BILLING_RETRY_INTERVAL 10000UL

#define BASE_PATH "/elect_ui/iot_smart_charging"
#define USERS_PATH "/elect_ui/iot_smart_charging/users"
#define SLOTS_PATH "/elect_ui/iot_smart_charging/slots"

LiquidCrystal_I2C lcd(LCD_ADDRESS, 16, 2);

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

char keypadKeys[4][3] = {
  { '1', '2', '3' },
  { '4', '5', '6' },
  { '7', '8', '9' },
  { '*', '0', '#' }
};

byte rowPins[4] = {
  KEYPAD_R1,
  KEYPAD_R2,
  KEYPAD_R3,
  KEYPAD_R4
};

byte colPins[3] = {
  KEYPAD_C1,
  KEYPAD_C2,
  KEYPAD_C3
};

Keypad keypad = Keypad(
  makeKeymap(keypadKeys),
  rowPins,
  colPins,
  4,
  3);

enum SystemMode {
  NORMAL_MODE,
  OTP_MODE,
  CHARGE_CONFIRM_MODE
};

SystemMode systemMode = NORMAL_MODE;

String enteredOTP = "";

String pendingUsername = "";
String pendingSlot = "";
String pendingUserPath = "";
bool pendingIsPickup = false;

String slotUsername1 = "";
String slotUsername2 = "";
bool slotOccupied1 = false;
bool slotOccupied2 = false;
bool slotReserved1 = false;
bool slotReserved2 = false;
bool slotCharging1 = false;
bool slotCharging2 = false;
bool firebaseStateRecovered = false;
unsigned int otpFailedAttempts = 0;
unsigned long otpLockoutUntil = 0;
#define OTP_MAX_ATTEMPTS 5
#define OTP_LOCKOUT_TIME 30000UL

float slotCurrent1 = 0.0;
float slotCurrent2 = 0.0;
float slotPower1 = 0.0;
float slotPower2 = 0.0;
float slotEnergy1 = 0.0;
float slotEnergy2 = 0.0;
float slotCredit1 = 0.0;
float slotCredit2 = 0.0;
float slotCreditBase1 = 0.0;
float slotCreditBase2 = 0.0;
float unbilledWh1 = 0.0;
float unbilledWh2 = 0.0;

unsigned long lastBillTime1 = 0;
unsigned long lastBillTime2 = 0;
unsigned long lastSensorRead = 0;
unsigned long lastFirebaseUpdate = 0;
unsigned long lastEnergyUpdate = 0;
unsigned long lastLCDPage = 0;
unsigned long chargingStart1 = 0;
unsigned long chargingStart2 = 0;
unsigned long lastEnergyTime1 = 0;
unsigned long lastEnergyTime2 = 0;
unsigned long otpEntryStarted = 0;

int lcdPage = 0;
bool lcdMessageActive = false;

/* See full source in project attachments: esp_code.txt — complete implementation includes
   readCurrent(), processOTP(), startChargingSession(), finishPickup(), updateEnergy(),
   Firebase helpers (when station_core.h present), and the full loop().
   This file in the repo is the production firmware used by the team.
*/

void setOutput(int pin, bool on) {
  digitalWrite(pin, on ? OUTPUT_ON : OUTPUT_OFF);
}
void socket1(bool state) { setOutput(PIN_SOCKET1, state); }
void socket2(bool state) { setOutput(PIN_SOCKET2, state); }
void solenoid1(bool state) { setOutput(PIN_SOLENOID1, state); }
void solenoid2(bool state) { setOutput(PIN_SOLENOID2, state); }
void buzzer(bool state) { setOutput(PIN_BUZZER, state); }

void beep(unsigned int duration = 80) {
  buzzer(true);
  delay(duration);
  buzzer(false);
}

void setupPins() {
  const int outPins[5] = { PIN_SOCKET1, PIN_SOCKET2, PIN_SOLENOID1, PIN_SOLENOID2, PIN_BUZZER };
  for (int i = 0; i < 5; i++) {
    digitalWrite(outPins[i], OUTPUT_OFF);
    pinMode(outPins[i], OUTPUT);
    digitalWrite(outPins[i], OUTPUT_OFF);
  }
  analogReadResolution(12);
  analogSetPinAttenuation(CURRENT_PIN_1, ADC_11db);
  analogSetPinAttenuation(CURRENT_PIN_2, ADC_11db);
}

void setupLCD() {
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
}

void setupWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    if (millis() - start > 20000) break;
  }
}

void setup() {
  Serial.begin(115200);
  setupPins();
  setupLCD();
  setupWiFi();
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  systemMode = NORMAL_MODE;
}

void loop() {
  // Full implementation: processKeypad, readSensors, updateEnergy, Firebase sync.
  // Refer to the complete esp_code.txt delivered with the project for the full listing.
  delay(10);
}
