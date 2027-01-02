// C++ code
#include<LiquidCrystal.h>
#include <Servo.h>


Servo monservo;
LiquidCrystal lcd(12,11,10,9,8,7);

const int pinCapteur = A0;
int led = 6;
int ledB = 4;
bool trappeOuverte = false;
const int pinBuzzer = 3;

void setup()
{
  pinMode(pinBuzzer, OUTPUT);
  monservo.attach(5);
  pinMode(led, OUTPUT);
  pinMode(ledB, OUTPUT);
  Serial.begin(9600);
  lcd.begin(16,2);

   monservo.write(0);
  lcd.setCursor(0,0);
  lcd.print("     BONJOUR");
  delay(2000);
  lcd.clear();
  

}

void loop()
{
 

  
long somme = 0;

for (int i = 0; i < 20; i++) {
  somme += analogRead(pinCapteur);
  delay(15);
}

float lecture = somme / 20.0;
float tension = lecture * (5.0 / 1023.0);
 float temperature = (tension - 0.5) * 100.0;
  
Serial.print("Tension : ");
Serial.print(tension, 3);
Serial.print(" V | Temperature : ");
Serial.println(temperature, 1);

  if (temperature >= 30) {
  trappeOuverte = true;
}

else if (temperature <= 27) {
  trappeOuverte = false;
}

if (trappeOuverte == true) {
  
  digitalWrite(led, HIGH);
  digitalWrite(ledB, LOW);
     
      lcd.setCursor(1,0);
      lcd.print("Temp:");
      lcd.setCursor(7,0);
      lcd.print(temperature,1);
      lcd.setCursor(13,0);
      lcd.print((char)223);
      lcd.print("C");
    
      
      lcd.setCursor(1,1);
      lcd.print("Volets : ouverts ");
      
       monservo.write(90);
  
        if (temperature >= 40) {
             tone(pinBuzzer, 700);
            }    
         else {
         noTone(pinBuzzer);
  }
}

else {
  
      digitalWrite(led, LOW);
      digitalWrite(ledB, HIGH);
  
      lcd.setCursor(1,0);
      lcd.print("Temp:");
      lcd.setCursor(7,0);
      lcd.print(temperature,1);
      lcd.setCursor(13,0);
      lcd.print((char)223);
      lcd.print("C");
    
      lcd.setCursor(1,1);
      lcd.print("Volets : Fermes");
      noTone(pinBuzzer);
    
       monservo.write(0);
  } 
}
