#include <LiquidCrystal.h>
int mr1=A3;  //motor right 1
int mr2=12;  //motor right 2
int ml1=A1;   //motor left 1
int ml2=A2; //motor left 2
int sr=2;   //sensor right
int   sl=13;   //sensor left
int svr=0;
int svl=0;
int enr=11; 
int   enl=3;
int leftencoder = 13;
int rightencoder = 12;

int vspeed=100;    
int tspeed=150;
int tdelay=20;
double seconds;
int isRunning = 0;
float holeL = 0, holeR = 0, distance = 0,distanceL = 0, distanceR = 0;
float changeL, changeR;
int initialL, initialR, currentL, currentR;

const int rs =8, en=9, d4=4, d5=5,d6=6,d7=7;
LiquidCrystal lcd(rs,en,d4,d5,d6,d7);

//LCD
void updateLCD(){
  //lcd
  lcd.setCursor(0,0);
  
  if(isRunning == 1){
    seconds = millis()/1000.0;
  }
  lcd.print("Time: ");
  lcd.print(seconds, 2);

  //distance
  currentL = digitalRead(leftencoder);
  currentR = digitalRead(rightencoder);
  if(currentL != initialL){
    holeL++;
    initialL = currentL;
  }
  if(currentR != initialR){
    holeR++;
    initialR = currentR;
  }
  distanceL = (holeL/20.0) * 21.4;
  distanceR = (holeR/20.0) * 21.4;
  float diff = (distanceL - distanceR);
  distance = (distanceL + distanceR) / 2.0;
  /*Serial.print(" ");
  Serial.print(distanceL);
  Serial.print(" ");
  Serial.print(distanceR);
  Serial.print(" ");
  Serial.print(diff);
  Serial.print(" ");*/
  Serial.println(diff);
  lcd.setCursor(0,1);
  lcd.print("Distance: ");
  lcd.print(distance);
}

void   setup()
{
  Serial.begin(9600);
  lcd.begin(16,2);
 pinMode(mr1,OUTPUT);
 pinMode(mr2,OUTPUT);
 pinMode(ml1,OUTPUT);
   pinMode(ml2,OUTPUT);
 pinMode(sr,INPUT);
 pinMode(sl,INPUT);
  
}

void loop()
{
  updateLCD();
 svr=!digitalRead(sr);
 svl=digitalRead(sl);
   
  if(svl==LOW && svr==LOW)
  {
    isRunning = 0;
    Serial.println("stop");
    stop(); //forward
  }

  if(svl==HIGH   && svr==LOW)
  {
    isRunning = 1;
    Serial.println("right");
  right(); //right
  }
 
  if(svl==LOW && svr==HIGH)
   { 
    isRunning =1;
    Serial.println("left");
  left(); //left
  }
  
  if(svl==HIGH && svr==HIGH)
   {
    isRunning = 1;
    Serial.println("forward");
    forward(); //stop
  }
}

void forward()
 {
  digitalWrite(mr1,HIGH);
   digitalWrite(mr2,LOW);
  digitalWrite(ml1,HIGH);
  digitalWrite(ml2,LOW);
   analogWrite (enr,vspeed);
  analogWrite (enl,vspeed);
 } 

void backward()
   {
  digitalWrite(mr1,LOW);
  digitalWrite(mr2,HIGH);
  digitalWrite(ml1,LOW);
   digitalWrite(ml2,HIGH);
  analogWrite (enr,vspeed);
  analogWrite (enl,vspeed);
   }

void right()
 {
  while(digitalRead(sl) == HIGH){
    updateLCD();
    Serial.println("67");
    digitalWrite(mr1,LOW);
  digitalWrite(mr2,HIGH);
   digitalWrite(ml1,HIGH);
  digitalWrite(ml2,LOW);
  analogWrite (enr,tspeed);
   analogWrite (enl,tspeed);
  delay(tdelay);
  }
  stop();
  forward();
  //Normal turn right
  

  //if during turn right, it was not detected that it crossed a line, it continues
 } 

void left()
 {
   digitalWrite(mr1,HIGH);
  digitalWrite(mr2,LOW);
  digitalWrite(ml1,LOW);
   digitalWrite(ml2,HIGH);
  analogWrite (enr,tspeed);
  analogWrite (enl,tspeed);
   delay(tdelay);
}  

void stop()
 {
  analogWrite (enr,0);
  analogWrite   (enl,0);
 }