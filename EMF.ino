#include <SPI.h>
#include <Wire.h>
#include <Preferences.h>

#define PIN_ANTENNA A0
int RedLED = 13;
int OrangeLED = 12;
int YellowLED = 11;
int GreenLED = 10;
int BlueLED = 9;
int buzzer = 8;
int switch1 = 7;
int DT = 6;
int CLK = 5;
int lastCLK = HIGH;

Preferences preferences;

float multiplier = 2.0f;

void setup()
{
  Serial.begin(9600);
  pinMode(PIN_ANTENNA, INPUT);
  pinMode(switch1 ,INPUT);
  pinMode(RedLED ,OUTPUT);
  pinMode(OrangeLED ,OUTPUT);
  pinMode(YellowLED ,OUTPUT);
  pinMode(GreenLED ,OUTPUT);
  pinMode(BlueLED ,OUTPUT);
  pinMode(CLK, INPUT_PULLUP);
  pinMode(DT,  INPUT_PULLUP);

  preferences.begin("emf", false);
  multiplier = preferences.getFloat("mult", 2.0f);

  delay(500);
}

void loop()
{
  static int avgEMF = 0, emfValue = 0, iterations = 0, iterationCap = 450, currentSwitchState =1, currentCLK = 0;
  static bool buttonPressed = false;
  static uint32_t  sum = 0;

  currentCLK = digitalRead(CLK);
  emfValue = constrain(analogRead(PIN_ANTENNA), 0, 1023);
  sum += emfValue;
  iterations++;
  currentSwitchState = digitalRead(switch1);

  if (currentCLK != lastCLK && currentCLK == LOW) {
    if (digitalRead(DT) != currentCLK) {
      multiplier = multiplier + 0.1f;
    } else {
      multiplier = multiplier - 0.1f;
      if (multiplier <= 0){
        multiplier = 0;
      }
    }
    preferences.putFloat("mult", multiplier);
  }
  lastCLK = currentCLK;

  if (currentSwitchState == 0){
    buttonPressed = !buttonPressed;
  }

  float threshold = 100.0f * multiplier;

  if (iterations == iterationCap) {
    avgEMF = sum/iterationCap;
    Serial.println(threshold);
    Serial.println(avgEMF);
    digitalWrite(RedLED, LOW);
    digitalWrite(OrangeLED, LOW);
    digitalWrite(YellowLED, LOW);
    digitalWrite(GreenLED, LOW);
    digitalWrite(BlueLED, LOW);

    if (avgEMF > threshold) { //EMF5
      tone(buzzer, 2000, 150);
      digitalWrite(RedLED, HIGH);
    }
    else if (avgEMF > threshold - 5) { //EMF4
      digitalWrite(OrangeLED, HIGH);
      tone(buzzer, 1200, 100);
    }
    else if (avgEMF > threshold - 10) { //EMF3
      digitalWrite(YellowLED, HIGH);
      tone(buzzer, 800, 100);
    }
    else if (avgEMF > threshold - 15) { //EMF2
      digitalWrite(GreenLED, HIGH);
      tone(buzzer, 400, 100);
    }
    else { //EMF1
      digitalWrite(BlueLED, HIGH);
    }

    iterations = 0;  
    sum = 0;
    avgEMF = 0;
  }
}
