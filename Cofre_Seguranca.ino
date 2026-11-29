#include <Keypad.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {2, 3, 4, 5};
byte colPins[COLS] = {6, 7, 8, A1};

Keypad keypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);

const String CORRECT_PIN = "1234";
String enteredPIN = "";

void setup() {
  lcd.init();
  lcd.backlight();
  showHomeScreen();
}

void loop() {
  char key = keypad.getKey();
  if (key) {
    if (key == '#') {
      checkPIN();
    } else if (key == '*') {
      enteredPIN = "";
      showHomeScreen();
    } else if (key >= '0' && key <= '9') {
      if (enteredPIN.length() < 4) {
        enteredPIN += key;
        lcd.setCursor(5 + enteredPIN.length() - 1, 1);
        lcd.print("*");
      }
    }
  }
}

void showHomeScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" DIGITAL SAFE ");
  lcd.setCursor(0, 1);
  lcd.print("PIN: ");
}

void checkPIN() {
  lcd.clear();
  lcd.setCursor(0, 0);
  if (enteredPIN == CORRECT_PIN) {
    lcd.print("ACCESS GRANTED");
  } else {
    lcd.print("WRONG PIN!");
    lcd.setCursor(0, 1);
    lcd.print("TRY AGAIN");
    delay(1500);
  }
  enteredPIN = "";
  showHomeScreen();
}