#include <LiquidCrystal.h>
const int rs =8, en=9, d4=4, d5=5,d6=6,d7=7;
const int motor12_1 = A2;
const int motor12_2  = A3;
const int motor34_1 = A4, motor34_2= A5;

LiquidCrystal lcd(rs,en,d4,d5,d6,d7);

void setup() {
  //put your setup code here, to run once:
  lcd.begin(16, 2);
  lcd.print("hello world");
  pinMode(motor12_1,OUTPUT);
  pinMode(motor12_2,OUTPUT);
  pinMode(motor34_1,OUTPUT);
  pinMode(motor34_2,OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  lcd.setCursor(0,1);
  lcd.print(millis()/1000);
  analogWrite(11, 168);
  digitalWrite(motor12_1, HIGH);
  digitalWrite(motor12_2, LOW);
  digitalWrite(motor34_1, HIGH);
  digitalWrite(motor34_2, LOW);
  if(millis()/1000 > 10){
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("good job ^-^");
    digitalWrite(motor12_1, LOW);
    digitalWrite(motor12_2, LOW);
    digitalWrite(motor34_1, LOW);
    digitalWrite(motor34_2, LOW);
    delay(1000000);
  }
}
