#include <LiquidCrystal.h>
#include <EEPROM.h>

// LCD connection order: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Component pins
const int tempPin = A0;
const int redLed = 8;
const int greenLed = 9;
const int buzzer = 10;

// System settings
const float highLimit = 30.0;
const unsigned long readInterval = 2000;

// System variables
unsigned long lastReadTime = 0;
int highCount = 0;
int eepromAddress = 0;
int recordNo = 1;

void setup() {
  pinMode(redLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(buzzer, OUTPUT);

  lcd.begin(16, 2);
  Serial.begin(9600);

  Serial.println("Record,Time(s),Temperature(C),Status,EEPROM_Address");

  lcd.print("Smart Temp");
  lcd.setCursor(0, 1);
  lcd.print("Monitoring");

  delay(2000);
  lcd.clear();
}

void loop() {
  unsigned long currentTime = millis();

  if (currentTime - lastReadTime < readInterval) {
    return;
  }

  lastReadTime = currentTime;

  float temperature = readTemperature();

  if (temperature >= highLimit) {
    highCount++;
  } else {
    highCount = 0;
  }

  bool isHigh = highCount >= 2;
  const char* status = isHigh ? "HIGH" : "NORMAL";

  if (isHigh) {
    digitalWrite(redLed, HIGH);
    digitalWrite(greenLed, LOW);
    tone(buzzer, 1000);
  } else {
    digitalWrite(redLed, LOW);
    digitalWrite(greenLed, HIGH);
    noTone(buzzer);
  }

  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.print(temperature, 1);
  lcd.print(" C ");

  lcd.setCursor(0, 1);
  lcd.print("Status: ");
  lcd.print(status);
  lcd.print(" ");

  int savedAddress = saveTemperature(temperature);

  Serial.print(recordNo++);
  Serial.print(",");
  Serial.print(currentTime / 1000);
  Serial.print(",");
  Serial.print(temperature, 1);
  Serial.print(",");
  Serial.print(status);
  Serial.print(",");
  Serial.println(savedAddress);
}

float readTemperature() {
  long total = 0;

  for (int i = 0; i < 10; i++) {
    total += analogRead(tempPin);
    delay(5);
  }

  float average = total / 10.0;
  float voltage = average * 5.0 / 1023.0;
  float temperature = (voltage - 0.5) * 100.0;

  return temperature;
}

int saveTemperature(float temperature) {
  int savedAddress = eepromAddress;
  int storedValue = temperature * 10;

  EEPROM.put(savedAddress, storedValue);
  eepromAddress += sizeof(storedValue);

  if (eepromAddress > EEPROM.length() - sizeof(storedValue)) {
    eepromAddress = 0;
  }

  return savedAddress;
}
