#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);   // address may be 0x3F on some modules

#define SS_PIN     10
#define RST_PIN    9
#define SERVO_PIN  6
#define GREEN_LED  2
#define RED_LED    3
#define BUZZER     7
//SDA HIYA A4

#define LOCKED_ANGLE    90
#define UNLOCKED_ANGLE  180
#define OPEN_TIME       5000  // how long the door stays open (ms)
#define GRANTED_BEEP    200 
#define DENIED_BEEP     1500
#define DENIED_LCDM     2000

MFRC522 rfid(SS_PIN, RST_PIN);
Servo doorServo;

const byte authorizedUIDs[][4] = {
  {0xD2, 0xE7, 0xB3, 0x2E}   
};
const byte NUM_CARDS = sizeof(authorizedUIDs) / sizeof(authorizedUIDs[0]);


bool isAuthorized() {
  if (rfid.uid.size != 4) return false;
  for (byte c = 0; c < NUM_CARDS; c++) {
    bool match = true;
    for (byte i = 0; i < 4; i++) {
      if (rfid.uid.uidByte[i] != authorizedUIDs[c][i]) {
        match = false;
        break;
      }
    }
    if (match) return true;
  }
  return false;
}

void accessGranted() {
  Serial.println("Access granted");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Access Granted");
  lcd.setCursor(0, 1);
  lcd.print("Door opening...");

  doorServo.attach(SERVO_PIN);
  for (int angle = LOCKED_ANGLE; angle <= UNLOCKED_ANGLE; angle++) {
    doorServo.write(angle);
    delay(20);
  }
  
  digitalWrite(GREEN_LED, HIGH);

  digitalWrite(BUZZER, HIGH);
  delay(GRANTED_BEEP);
  digitalWrite(BUZZER, LOW);

  delay(OPEN_TIME - GRANTED_BEEP);   // keep door open

   for (int angle = UNLOCKED_ANGLE; angle >= LOCKED_ANGLE; angle--) {
    doorServo.write(angle);
    delay(20);
  }

  delay(400);
  doorServo.detach();                // stops jitter and saves power
  digitalWrite(GREEN_LED, LOW);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Scan your card");
  lcd.setCursor(0, 1);
  lcd.print("to enter");
}

void accessDenied() {
  Serial.println("Access denied");
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Access Denied");
  lcd.setCursor(0, 1);
  lcd.print("Try again");
 
  digitalWrite(RED_LED, HIGH);
  digitalWrite(BUZZER, HIGH);
  delay(DENIED_BEEP);
  digitalWrite(BUZZER, LOW);
  digitalWrite(RED_LED, LOW);
  delay(DENIED_LCDM - DENIED_BEEP);
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Scan your card");
  lcd.setCursor(0, 1);
  lcd.print("to enter");
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Scan your card");
  lcd.setCursor(0, 1);
  lcd.print("to enter");

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  // start locked
  doorServo.attach(SERVO_PIN);
  doorServo.write(LOCKED_ANGLE);
  delay(500);
  doorServo.detach();

  Serial.println("Scan a card...");
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

 
  Serial.print("UID: ");
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) Serial.print("0");
    Serial.print(rfid.uid.uidByte[i], HEX);
    Serial.print(" ");
  }
  Serial.println();

  if (isAuthorized()) accessGranted();
  else accessDenied();

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}
