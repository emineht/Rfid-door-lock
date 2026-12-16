# RFID Smart Door Lock System

An Arduino-based door lock that opens with an RFID card instead of a key. An RC522 reader scans the card, the Arduino checks its UID against a list of authorized cards, and a servo opens the barrier. A 16x2 I2C LCD, LEDs and a buzzer give feedback.

## Features

- Authorizes multiple cards through a simple UID list in the code
- Green LED and short beep for granted access, red LED and long beep for denied access
- 16x2 I2C LCD shows the current status
- Prints every scanned UID to the Serial Monitor, which makes adding new cards easy

## How It Works

1. The system starts locked and the LCD shows "Scan your card".
2. A card is held near the RC522 reader.
3. The Arduino reads the UID and compares it with the authorized list.
4. **Authorized:** green LED on, short beep (200 ms), LCD shows "Access Granted", servo slowly opens the barrier, waits 5 seconds, then slowly closes again.
5. **Unauthorized:** red LED on, long beep (2000 ms), LCD shows "Access Denied", barrier stays closed.

## Hardware

| Component | Quantity |
|---|---|
| Arduino Uno | 1 |
| RC522 RFID reader + card/tag | 1 |
| Servo motor | 1 |
| 16x2 LCD with I2C backpack | 1 |
| Green LED | 1 |
| Red LED | 1 |
| Buzzer | 1 |
| Resistors for the LEDs (about 220 Ω) | 2 |
| Jumper wires, breadboard | as needed |

## Wiring

| Component | Arduino pin |
|---|---|
| RC522 SDA (SS) | D10 |
| RC522 SCK | D13 |
| RC522 MOSI | D11 |
| RC522 MISO | D12 |
| RC522 RST | D9 |
| RC522 3.3V / GND | 3.3V / GND |
| Servo signal | D6 |
| Green LED | D2 |
| Red LED | D3 |
| Buzzer | D7 |
| LCD SDA | A4 |
| LCD SCL | A5 |
| LCD VCC / GND | 5V / GND |


## Libraries

Install these from the Arduino IDE Library Manager:

- `MFRC522`
- `LiquidCrystal I2C`
- `Servo` (included with the IDE)
