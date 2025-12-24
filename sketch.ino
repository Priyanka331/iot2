#include <ESP32Servo.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <Password.h>

#define servoPin 15

Servo servo;
LiquidCrystal_I2C lcd(0x27, 16, 2);

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {23, 19, 18, 5};
byte colPins[COLS] = {17, 16, 4, 2};

Password password = Password("1234");

byte currentPasswordLength = 0;
byte maxPasswordLength = 4;
bool isDoorLocked = true;

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup() {
  Serial.begin(115200);

  servo.attach(servoPin);
  servo.write(10);  // locked position

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Door LOCK System");
  delay(2000);
  lcd.clear();
}

void loop() {
  lcd.setCursor(2, 0);
  lcd.print(isDoorLocked ? "DOOR LOCKED" : "DOOR OPEN  ");

  char key = keypad.getKey();
  if (key != NO_KEY) {
    delay(120);

    if (key == '#') {
      resetPassword();
    }
    else if (key == '*') {
      checkPassword();
    }
    else {
      enterDigit(key);
    }
  }
}

void enterDigit(char key) {
  if (currentPasswordLength < maxPasswordLength) {
    password.append(key);
    lcd.setCursor(currentPasswordLength + 6, 1);
    lcd.print("*");
    currentPasswordLength++;
  }
}

void checkPassword() {
  if (password.evaluate()) {
    openDoor();
  } else {
    displayMessage("Wrong Password", "Try Again");
  }
  resetPassword();
}

void openDoor() {
  servo.write(180); 
  isDoorLocked = false;
  displayMessage("Password Correct", "UNLOCKED");

  delay(5000);

  servo.write(10); 
  isDoorLocked = true;
  displayMessage("Door Closed", "Automatically");
}

void resetPassword() {
  password.reset();
  currentPasswordLength = 0;
  lcd.clear();
  lcd.setCursor(0, 0);
}

void displayMessage(const char *line1, const char *line2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.setCursor(2, 1);
  lcd.print(line2);
  delay(2500);
  lcd.clear();
}