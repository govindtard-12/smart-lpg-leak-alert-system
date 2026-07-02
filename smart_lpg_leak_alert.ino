/*
 * Smart LPG Leak Alert System
 * ----------------------------
 * Detects LPG/gas leaks using an MQ-135 sensor and alerts the user via:
 *   1. Buzzer (local audible alarm)
 *   2. 16x2 I2C LCD (visual status)
 *   3. SIM800L GSM Module (remote SMS alert)
 *
 * Author: Govind Tard (2022BTECE005)
 * Guide : Dr. Milan Sasmal
 * Dept  : Electronics and Communication Engineering
 *         Central University of Rajasthan, Ajmer
 */

#include <Wire.h>
#include <SoftwareSerial.h>
#include <LiquidCrystal_I2C.h>

// GSM module on pins D9 (RX) and D10 (TX) via SoftwareSerial
SoftwareSerial mySerial(9, 10);

// I2C LCD at address 0x27, 16 columns x 2 rows
LiquidCrystal_I2C lcd(0x27, 16, 2);

int gasSensorPin = A0;      // MQ-135 analog output
int buzzerPin = 8;          // Buzzer control pin
int gasValue = 0;           // Latest sensor reading
const int gasThreshold = 300; // Trigger threshold (tune as per calibration)

void setup() {
  Wire.begin();
  mySerial.begin(9600);
  Serial.begin(9600);

  pinMode(gasSensorPin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  lcd.begin();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print(" Gas Leakage ");
  lcd.setCursor(0, 1);
  lcd.print(" Detector Alarm ");
  delay(3000);
  lcd.clear();
}

void loop() {
  gasValue = analogRead(gasSensorPin);

  Serial.print("Gas Level: ");
  Serial.println(gasValue);

  lcd.setCursor(0, 0);
  lcd.print("Gas Scan is ON ");
  lcd.setCursor(0, 1);
  lcd.print("Level: ");
  lcd.print(gasValue);
  delay(1000);

  if (gasValue > gasThreshold) {
    digitalWrite(buzzerPin, HIGH);
    SendMessage();
    Serial.println("Gas detect alarm");

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Gas Level High!");
    lcd.setCursor(0, 1);
    lcd.print("SMS Sent");
    delay(2000);
  } else {
    digitalWrite(buzzerPin, LOW);
    Serial.println("Gas Level Normal");

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Gas Level Normal");
    lcd.setCursor(0, 1);
    lcd.print("Level: ");
    lcd.print(gasValue);
    delay(1000);
  }

  lcd.clear();
}

// Sends a predefined SMS alert via the SIM800L GSM module using AT commands
void SendMessage() {
  mySerial.println("AT+CMGF=1");                     // Set SMS text mode
  delay(1000);
  mySerial.println("AT+CMGS=\"+91XXXXXXXXXX\"");      // Replace with your number
  delay(1000);
  mySerial.println("Excess Gas Detected. Open Windows!");
  delay(500);
  mySerial.write(26);                                 // CTRL+Z to send
  delay(2000);
}
