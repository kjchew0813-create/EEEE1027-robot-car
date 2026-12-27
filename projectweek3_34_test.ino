/*This is for part 3 and 4*/


#include <LiquidCrystal.h>
#include <SoftwareSerial.h>
int mr1=A3;  //motor right 1
int mr2=A4;  //motor right 2
int ml1=A1;   //motor left 1
int ml2=A2; //motor left 2
int sr;
//int sr=2;   //sensor right
int   sl;   //sensor left
int svr=0;
int svl=0;
int enr=11; 
int   enl=3;
int leftencoder;
int rightencoder;
int trigger = 13;
int echo = 12;

int vspeed=200;    
int tspeed=200;
int tdelay=20;
double seconds;
int isRunning = 0;
float holeL = 0, holeR = 0, distance = 0,distanceL = 0, distanceR = 0;
float changeL, changeR;
int initialL, initialR, currentL, currentR;
double time;
//double checksensor();
const int rs =8, en=9, d4=4, d5=5,d6=6,d7=7;
LiquidCrystal lcd(rs,en,d4,d5,d6,d7);

SoftwareSerial BT(10, 6);

void   setup()
{
  Serial.begin(9600);
  BT.begin(9600);
  lcd.begin(16,2);
  pinMode(mr1,OUTPUT);
  pinMode(mr2,OUTPUT);
  pinMode(ml1,OUTPUT);
  pinMode(ml2,OUTPUT);
  pinMode(sr,INPUT);
  pinMode(sl,INPUT);
  pinMode(trigger, OUTPUT);
  pinMode(echo, INPUT);
  Serial.println(" starting... ");
  
}

void loop()
{
 // updateLCD();
 // double obstacle = checksensor();
  
 //svr =! digitalRead(sr);
 //svl = digitalRead(sl);     

 while(BT.available() > 0){
  Serial.print(" connected ");
  char command = BT.read();
  Serial.println(command);
  switch(command){
    case 'F':
    isRunning = 1;
      Serial.println("forward");
      forward(); //berhenti
    break;

    case 'B':
    isRunning = 1;
      Serial.println("backward");
      backward(); //berhenti
    break;

    case 'R':
    isRunning = 1;
    Serial.println(" right");
    right(); //right
    break;

    case 'L':
    isRunning =1;
    Serial.println(" left");
    left();
    break;

    case 'G':
    isRunning = 0;
    Serial.println(" forward left");
    digitalWrite(mr1,HIGH);
    digitalWrite(mr2,LOW);
    digitalWrite(ml1,HIGH);
    digitalWrite(ml2,LOW);
    analogWrite (enr,vspeed);
    analogWrite (enl,vspeed/4);
    break;

    case 'H':
    isRunning = 0;
    Serial.println(" forward right");
    digitalWrite(mr1,HIGH);
    digitalWrite(mr2,LOW);
    digitalWrite(ml1,HIGH);
    digitalWrite(ml2,LOW);
    analogWrite (enr,vspeed/4);
    analogWrite (enl,vspeed);
    break;

    case 'I':
    isRunning = 0;
    Serial.println(" backward left");
    digitalWrite(mr1,LOW);
    digitalWrite(mr2,HIGH);
    digitalWrite(ml1,LOW);
    digitalWrite(ml2,HIGH);
    analogWrite (enr,vspeed);
    analogWrite (enl,vspeed/4);
    break;

    case 'J':
    isRunning = 0;
    Serial.println(" backward right");
    Serial.println(" backward left");
    digitalWrite(mr1,LOW);
    digitalWrite(mr2,HIGH);
    digitalWrite(ml1,LOW);
    digitalWrite(ml2,HIGH);
    analogWrite (enr,vspeed/4);
    analogWrite (enl,vspeed);
    break;

    case 'S':
    isRunning = 0;
    Serial.println(" STOP");
    stop();
    break;

  
  }
 }
   
  
  /*
  if(svl==HIGH   && svr==LOW)
  {
    isRunning = 1;
    Serial.println(" right");
     right(); //right
  }
  
  if(svl==LOW && svr==HIGH)
   { 
    isRunning =1;
    Serial.println(" left");
    left(); //belok kanan
  }
  */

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
    
    
    digitalWrite(mr1,LOW);
  digitalWrite(mr2,HIGH);
   digitalWrite(ml1,HIGH);
  digitalWrite(ml2,LOW);
  analogWrite (enr,tspeed);
   analogWrite (enl,tspeed);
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
}  

void stop()
 {
  analogWrite (enr,0);
  analogWrite   (enl,0);
 }

 /*double checksensor()
 {
  // trigger pulse
  digitalWrite(trigger,LOW);
  delayMicroseconds(2);
  digitalWrite(trigger,HIGH);
  delayMicroseconds(10);
  digitalWrite(trigger,LOW);
  delayMicroseconds(2);

  //Detect pulse
  time = pulseIn(echo, HIGH);
  distance = time*0.034;
  //Serial.println(distance);
  delay(150);
  return distance;
  //
 }

 /*Important
 we can either use d0 and d1 for bluetooth
 or SoftwareSerial.h and include SoftwareSerial BT(pin, pin);*/