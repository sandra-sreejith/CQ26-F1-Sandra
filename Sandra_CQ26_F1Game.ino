#include <LiquidCrystal.h>

const int ledPins[5] = {2, 3, 4, 5, 6};
const int buttonPin = 8;
const int buzzerPin = 9;

//LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, A0, A1, A2, A3);

unsigned long lightsOutTime = 0;
unsigned long reactionTime = 0;
unsigned long bestTime = 999999;

void setup() 
{
  Serial.begin(9600);

  for (int i=0; i<5; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }

  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);

  randomSeed(analogRead(A4));

  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Welcome F1 Judge");
  lcd.setCursor(0, 1);
  lcd.print("Hope you like it");
  delay(5000);  //startup screen delay

  Serial.println();
  Serial.println("F1 Start Gantry Simulator");
  Serial.println("Press the button to begin.");
}

void loop() 
{
  waitForStartPress();
  runStartSequence();
}

void waitForStartPress() 
{
  allLightsOff();

  Serial.println("\nPress button to arm sequence...");

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Ready on grid");
  lcd.setCursor(0, 1);
  lcd.print("Press button");

  while (digitalRead(buttonPin) == HIGH) 
  {
    //wait for button press
  }
  delay(200);

  while (digitalRead(buttonPin) == LOW) 
  {
    //wait for button release
  }
  delay(200);
}

void runStartSequence() 
{
  Serial.println("Sequence starting...");

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Started");
  lcd.setCursor(0, 1);
  lcd.print("Watch lights!");

  for (int i=0; i<5; i++) 
  {
    digitalWrite(ledPins[i], HIGH);
    delay(1000);

    if (digitalRead(buttonPin) == LOW) 
    {
      jumpStart();
      return;
    }
  }

  int randomDelayTime = random(3000, 7000);
  unsigned long waitStart = millis();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("5 lights on.");
  lcd.setCursor(0, 1);
  lcd.print("Ready...");

  while (millis()-waitStart < randomDelayTime) 
  {
    if (digitalRead(buttonPin) == LOW) 
    {
      jumpStart();
      return;
    }
  }

  allLightsOff();
  tone(buzzerPin, 1200, 150);
  lightsOutTime = millis();

  Serial.println("GO! Press now!");

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("LIGHTS OUT!");
  lcd.setCursor(0, 1);
  lcd.print("GO GO GO");

  while (digitalRead(buttonPin) == HIGH) 
  {
    //waiting for reaction
  }

  reactionTime = millis() - lightsOutTime;

  Serial.print("Reaction Time: ");
  Serial.print(reactionTime);
  Serial.println(" ms");

  if (reactionTime < bestTime) 
  {
    bestTime = reactionTime;
    Serial.println("New best time!");

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("WELL DONE!");
    lcd.setCursor(0, 1);
    lcd.print("NEW HIGH SCORE!");
    delay(2000);
  }

  Serial.print("Best Time: ");
  Serial.print(bestTime);
  Serial.println(" ms");

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Time: ");
  lcd.print(reactionTime);
  lcd.print("ms");

  lcd.setCursor(0, 1);
  lcd.print("Best: ");
  lcd.print(bestTime);
  lcd.print("ms");

  flashSuccess();
  delay(5000);
}

void jumpStart() 
{
  Serial.println("JUMP START!");
  Serial.println("Penalty. Try Again!");

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("JUMP START!");
  lcd.setCursor(0, 1);
  lcd.print("Penalty");

  for (int i=0; i<3; i++) 
  {
    allLightsOn();
    tone(buzzerPin, 400, 150);
    delay(200);
    allLightsOff();
    delay(200);
  }

  delay(1500);
}

void allLightsOff() 
{
  for(int i=0; i<5; i++) 
  {
    digitalWrite(ledPins[i], LOW);
  }
}

void allLightsOn() 
{
  for(int i=0; i<5; i++) 
  {
    digitalWrite(ledPins[i], HIGH);
  }
}

void flashSuccess() 
{
  for (int i=0; i<2; i++) 
  {
    allLightsOn();
    delay(150);
    allLightsOff();
    delay(150);
  }
}