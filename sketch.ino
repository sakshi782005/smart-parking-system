#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

const int buttons[4] = {2, 3, 4, 5};

bool slotState[4] = {0, 0, 0, 0};
bool lastButtonState[4] = {1, 1, 1, 1};

void setup() {
  lcd.begin(16, 2);

  for (int i = 0; i < 4; i++) {
    pinMode(buttons[i], INPUT_PULLUP);
  }

  lcd.print("SMART PARKING");
  delay(2000);
  lcd.clear();
}

void loop() {

  for (int i = 0; i < 4; i++) {
    bool currentState = digitalRead(buttons[i]);

    if (currentState == LOW && lastButtonState[i] == HIGH) {
      slotState[i] = !slotState[i];
      delay(200); // debounce
    }

    lastButtonState[i] = currentState;
  }

  int occupied = 0;

  for (int i = 0; i < 4; i++) {
    if (slotState[i]) occupied++;
  }

  int available = 4 - occupied;

  lcd.setCursor(0, 0);
  lcd.print("Available:");
  lcd.print(available);
  lcd.print(" ");

  lcd.setCursor(0, 1);

  if (available == 0)
    lcd.print("Parking Full  ");
  else
    lcd.print("Slots Free    ");

  delay(50);
}