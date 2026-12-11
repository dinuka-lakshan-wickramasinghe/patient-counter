#include <LiquidCrystal.h>
LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

const int tempPin = A0;
unsigned long lastTempRead = 0;
const unsigned long tempInterval = 30000; 


int segPins[7] = {A1, A2, A3, A4, A5, 2, 3}; 
int t1pin = 4 ;
int t2pin = 5 ; 
int downBtn = 2;
int upBtn = 3; 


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

volatile int patientCount = 0;
volatile unsigned long lastBtnPress = 0;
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

  attachInterrupt(digitalPinToInterrupt(upBtn), incrementISR, FALLING);
  attachInterrupt(digitalPinToInterrupt(downBtn), decrementISR, FALLING);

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


  int tens = patientCount / 10;
  int units = patientCount % 10;
  showDigit(tens, t1pin);
  showDigit(units, t2pin);
}

// ========== TEMPERATURE READ FUNCTION ==========
void readAndDisplayTemp() {
  int sensorValue = analogRead(tempPin);
  float voltage = sensorValue * 5.0 / 1023.0;
  float temperatureC = (voltage-0.5) * 100.0; 

  lcd.setCursor(11, 0); 
  lcd.print(temperatureC, 1);
  lcd.print((char)223); 
  lcd.print("C ");
}

// ========== 7-SEG DISPLAY FUNCTION ==========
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

// ========== INTERRUPT: COUNT UP ==========
void incrementISR()
{
  if (millis() - lastBtnPress > debounceDelay) {
    if (patientCount < 99)
      patientCount++;
    else
      patientCount = 0; 

    updatePatientLCD();
    lastBtnPress = millis();
  }
}

// ========== INTERRUPT: COUNT DOWN ==========
void decrementISR()
{
  if (millis() - lastBtnPress > debounceDelay) {
    if (patientCount > 0)
      patientCount--;
    else
      patientCount = 99; 

    updatePatientLCD();
    lastBtnPress = millis();
  }
}

// ========== LCD PATIENT COUNT UPDATE ==========
void updatePatientLCD() {
  lcd.setCursor(9, 1); 
  if(patientCount < 10) lcd.print("0"); 
  lcd.print(patientCount);
}
