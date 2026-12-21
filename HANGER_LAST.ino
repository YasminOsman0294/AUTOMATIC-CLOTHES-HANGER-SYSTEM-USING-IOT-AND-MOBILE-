#include <WiFi.h>
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>
#include <Firebase_ESP_Client.h>
#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"
/* WIFI */
#define WIFI_SSID "abdi"
#define WIFI_PASSWORD "12345678"
/* FIREBASE */
#define API_KEY "AIzaSyCJiAZqenf2S3heAMzTzE3N5726o7rvX9c"
#define DATABASE_URL "https://smart-clothes-hanger-default-rtdb.asia-southeast1.firebasedatabase.app/"
/* PINS */
#define DHTPIN 4
#define DHTTYPE DHT11
#define RAIN_SENSOR 34
#define LDR_SENSOR 35
#define GREEN_LED 25
#define RED_LED 26
#define BUZZER 27
#define MANUAL_SWITCH 14
#define SERVO_PIN 19

/* OBJECTS */
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo servoMotor;

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

/* VARIABLES */
float temperature = 0;
float humidity = 0;

int ldrValue = 0;
int rainValue = 0;

bool autoMode = true;
bool hangerOpen = true;

/* ALERT STATE — buzzer sounds once for 13 s then goes silent */
bool alertTriggered  = false;   // alert already fired for current close event
bool buzzerActive    = false;   // buzzer is currently timing
unsigned long buzzerStartTime = 0;
bool lastCondClosed  = false;   // previous state of auto-close condition

unsigned long sendDataPrevMillis = 0;

/* SERVO */

void setupServo()
{
  servoMotor.setPeriodHertz(50);
  servoMotor.attach(SERVO_PIN, 500, 2400);
}

void setServoAngle(int angle)
{
  servoMotor.write(angle);
  delay(500);
}

void openHanger()
{
  setServoAngle(0);

  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  hangerOpen = true;
}

/* Manual CLOSE — no buzzer, only servo + LED */
void closeHanger()
{
  setServoAngle(90);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);
  digitalWrite(BUZZER, LOW);

  hangerOpen = false;
}

/* LCD */

void updateLCD()
{
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temperature, 1);
  lcd.print("C");

  lcd.setCursor(9, 0);
  lcd.print("H:");
  lcd.print(humidity, 0);

  lcd.setCursor(0, 1);
  lcd.print("L:");
  lcd.print(ldrValue);

  lcd.print(" R:");
  lcd.print(rainValue);
}

/* SETUP */

void setup()
{
  Serial.begin(115200);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(MANUAL_SWITCH, INPUT_PULLUP);

  dht.begin();

  lcd.init();
  lcd.backlight();

  setupServo();

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected");

  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;

  if (Firebase.signUp(&config, &auth, "", ""))
  {
    Serial.println("Firebase Signup OK");
  }

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  Serial.println("Firebase Ready");
}

/* LOOP */

void loop()
{
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();
  int switchread = digitalRead(MANUAL_SWITCH);
  ldrValue =
  map(analogRead(LDR_SENSOR),
      0,
      4095,
      0,
      100);

  rainValue =
  map(analogRead(RAIN_SENSOR),
      0,
      4095,
      100,
      0);

  /* ── AUTO MODE: non-blocking 13-second buzzer alert ─────────────────────── */
  bool condClosed = (rainValue > 40 || ldrValue < 45 || switchread == 0);

  if (autoMode)
  {
    if (condClosed)
    {
      // Move servo only on rising edge (condition just became true)
      if (!lastCondClosed)
      {
        setServoAngle(90);
        hangerOpen = false;
        digitalWrite(GREEN_LED, LOW);
      }

      // Fire buzzer + red LED exactly once per event
      if (!alertTriggered)
      {
        digitalWrite(RED_LED, HIGH);
        digitalWrite(BUZZER, HIGH);
        buzzerStartTime = millis();
        buzzerActive    = true;
        alertTriggered  = true;
        Serial.println("Rain/dark alert started");
      }
    }
    else
    {
      // Conditions cleared — open hanger and reset for next event
      if (lastCondClosed)
      {
        openHanger();
        Serial.println("Conditions cleared, hanger opened");
      }
      alertTriggered = false;
    }
    lastCondClosed = condClosed;
  }

  /* ── Non-blocking 13-second buzzer shutoff ─────────────────────────────── */
  if (buzzerActive && millis() - buzzerStartTime >= 13000UL)
  {
    digitalWrite(BUZZER, LOW);
    digitalWrite(RED_LED, LOW);
    buzzerActive = false;
    Serial.println("Alert buzzer stopped after 13 s");
  }

  /* ── Firebase: push sensor data every 3 s ──────────────────────────────── */
  if (Firebase.ready() &&
      millis() - sendDataPrevMillis > 3000)
  {
    sendDataPrevMillis = millis();

    Firebase.RTDB.setFloat(
      &fbdo,
      "/temperature",
      temperature);

    Firebase.RTDB.setFloat(
      &fbdo,
      "/humidity",
      humidity);

    Firebase.RTDB.setInt(
      &fbdo,
      "/ldr",
      ldrValue);

    Firebase.RTDB.setInt(
      &fbdo,
      "/rain",
      rainValue);

    Firebase.RTDB.setString(
      &fbdo,
      "/mode",
      autoMode ? "AUTO" : "MANUAL");

    Firebase.RTDB.setString(
      &fbdo,
      "/status",
      hangerOpen ? "OPEN" : "CLOSE");

    Serial.println("Firebase Updated");
  }

  /* ── Read command from Firebase ─────────────────────────────────────────── */
  if (Firebase.RTDB.getString(&fbdo, "/command"))
  {
    String cmd = fbdo.stringData();

    if (cmd == "OPEN")
    {
      autoMode = false;
      lastCondClosed = false;
      alertTriggered = false;
      // Stop any ongoing buzzer immediately
      if (buzzerActive)
      {
        digitalWrite(BUZZER, LOW);
        digitalWrite(RED_LED, LOW);
        buzzerActive = false;
      }
      openHanger();

      Firebase.RTDB.setString(&fbdo, "/status", "OPEN");
      Firebase.RTDB.setString(&fbdo, "/command", "NONE");
    }

    else if (cmd == "CLOSE")
    {
      autoMode = false;
      lastCondClosed = false;
      alertTriggered = false;
      closeHanger();

      Firebase.RTDB.setString(&fbdo, "/status", "CLOSE");
      Firebase.RTDB.setString(&fbdo, "/command", "NONE");
    }

    else if (cmd == "AUTO")
    {
      autoMode = true;
      // Reset state so auto mode evaluates fresh
      lastCondClosed = false;
      alertTriggered = false;

      Firebase.RTDB.setString(&fbdo, "/mode", "AUTO");
      Firebase.RTDB.setString(&fbdo, "/command", "NONE");
    }
  }

  updateLCD();

  delay(800);
}
