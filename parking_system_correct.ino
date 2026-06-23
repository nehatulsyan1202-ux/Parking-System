#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

Servo gateServo;

const int IR_ENTRY = 2;
const int IR_EXIT = 3;
const int SERVO_PIN = 9;

const int TOTAL_SLOTS = 4;
int slotsAvailable = TOTAL_SLOTS;

bool entryDetected = false;
bool exitDetected = false;

void setup() {

  pinMode(IR_ENTRY, INPUT);
  pinMode(IR_EXIT, INPUT);

  gateServo.attach(SERVO_PIN);
  gateServo.write(0);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Parking System");
  delay(2000);

  lcd.clear();
}

void loop() {

  if (digitalRead(IR_ENTRY) == LOW && !entryDetected) {

    entryDetected = true;

    if (slotsAvailable > 0) {

      slotsAvailable--;

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Car Entered");

      gateServo.write(90);
      delay(2000);
      gateServo.write(0);

    } else {

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Parking Full");
      delay(2000);
    }
  }

  if (digitalRead(IR_EXIT) == LOW && !exitDetected) {

    exitDetected = true;

    if (slotsAvailable < TOTAL_SLOTS) {

      slotsAvailable++;

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Car Exited");

      gateServo.write(90);
      delay(2000);
      gateServo.write(0);
    }
  }

  if (digitalRead(IR_ENTRY) == HIGH) {
    entryDetected = false;
  }

  if (digitalRead(IR_EXIT) == HIGH) {
    exitDetected = false;
  }

  lcd.setCursor(0, 0);
  lcd.print("Slots Left: ");
  lcd.print(slotsAvailable);
  lcd.print("   ");

  delay(200);
}                                                                       
