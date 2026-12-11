#include <LiquidCrystal.h>
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

const int tempPin = A0;
unsigned long lastTempRead = 0;
const unsigned long tempInterval = 300000; // 5 min

int segPins[7] = {A1, A2, A3, A4, A5, 2, 3}; 
int t1pin = 4 ;
int t2pin = 5 ; 
int downBtn = 6;
int upBtn = 13; 

int digit[10][7] = {
  {1,1,1,1,1,1,0}, // 0
  {0,1,1,0,0,0,0}, // 1
  {1,1,0,1,1,0,1}, // 2
  {1,1,1,1,0,0,1}, // 3
  {0,1,1,0,0,1,1}, // 4
  {1,0,1,1,0,1,1}, // 5
  {1,0,1,1,1,1,1}, // 6
  {1,1,1,0,0,0,0}, // 7
  {1,1,1,1,1,1,1}, // 8
  {1,1,1,1,0,1,1}, // 9
};

int patientCount = 0;
int lastDisplayedCount = -1;
unsigned long lastBtnPress = 0;
const unsigned long debounceDelay = 200; 

void setup()
{
  lcd.begin(16, 2);
  lcd.print("Room Temp:");
  lcd.setCursor(0, 1);
  lcd.print("Patient: 00");

  for (int i = 0; i < 7; i++) {
    pinMode(segPins[i], OUTPUT);
  }
  pinMode(t1pin, OUTPUT);
  pinMode(t2pin, OUTPUT);
  pinMode(downBtn, INPUT_PULLUP);
  pinMode(upBtn, INPUT_PULLUP);

  digitalWrite(t1pin, LOW);
  digitalWrite(t2pin, LOW);
  readAndDisplayTemp();
}

void loop()
{
  if (millis() - lastTempRead >= tempInterval) {
    readAndDisplayTemp();
    lastTempRead = millis();
  }

  // Buttons check karanne loop eken - Interrupt one na
  if (millis() - lastBtnPress > debounceDelay) {
    if (digitalRead(upBtn) == LOW) {
      if (patientCount < 99) patientCount++;
      else patientCount = 0;
      lastBtnPress = millis();
    }
    if (digitalRead(downBtn) == LOW) {
      if (patientCount > 0) patientCount--;
      else patientCount = 99;
      lastBtnPress = millis();
    }
  }

  if (patientCount != lastDisplayedCount) {
    updatePatientLCD();
    lastDisplayedCount = patientCount;
  }

  int tens = patientCount / 10;
  int units = patientCount % 10;
  showDigit(tens, t1pin);
  showDigit(units, t2pin);
}

void readAndDisplayTemp() {
  int sensorValue = analogRead(tempPin);
  float voltage = sensorValue * 5.0 / 1023.0;
  float temperatureC = (voltage-0.5) * 100.0; 
  lcd.setCursor(11, 0); 
  lcd.print(temperatureC, 1);
  lcd.print((char)223); 
  lcd.print("C ");
}

void showDigit(int num, int transistorPin)
{
  digitalWrite(t1pin, LOW); 
  digitalWrite(t2pin, LOW);
  for (int i = 0; i < 7; i++) {
    digitalWrite(segPins[i], digit[num][i]); 
  }
  digitalWrite(transistorPin, HIGH); 
  delay(2); 
  digitalWrite(transistorPin, LOW); 
}

void updatePatientLCD() {
  lcd.setCursor(9, 1); 
  if(patientCount < 10) lcd.print("0"); 
  lcd.print(patientCount);
}
