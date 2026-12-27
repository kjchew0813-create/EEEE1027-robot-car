#include <LiquidCrystal.h>
#include <Wire.h>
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
int leftencoder;
int rightencoder;

//mpu6050
const int MPU = 0x68;
int16_t accelX, accelY, accelZ;
int16_t gyroX, gyroY, gyroZ;
int16_t tempRaw;


int rest = 0;
int vspeed=255;    
int tspeed=250;
int tdelay=20;
double seconds;
int isRunning = 0;
float holeL = 0.00, holeR = 0.00, distance = 0.00,distanceL = 0, distanceR = 0;
float changeL, changeR;
int initialL, initialR, currentL, currentR;

//PID
double kp;
double ki;
double kd;
double error, ideal, real, sum = 0, change, prev_error, prev_time;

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
  if(currentL == HIGH && initialL == LOW){
    holeL++;
  }
  initialL = currentL;
  
  if(currentR == HIGH && initialR == LOW){
    holeR++;
  }
  initialR = currentR;
  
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
  //Serial.println(diff);
  lcd.setCursor(0,1);
  lcd.print("Distance: ");
  lcd.print(distance);
  lcd.print("cm");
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
 pinMode(leftencoder, INPUT);
 pinMode(rightencoder, INPUT);

 Wire.begin();
 Wire.beginTransmission(MPU);
 Wire.write(0x6B);
 Wire.write(0);
 Wire.endTransmission(true);
 Serial.println("MPU has started");
  
}

void loop()
{
  if(distance <= 30 && rest == 0 || distance >=30 && rest == 1){
  updateLCD();
  forward();
  return;
 svr=!digitalRead(sr);
 svl=digitalRead(sl);
   
  if(svl==LOW && svr==LOW)
  {
    isRunning = 0;
    Serial.println("stop");
    stop(); //maju
  }

  if(svl==HIGH   && svr==LOW)
  {
    isRunning = 1;
    Serial.println("right");
  right(); //belok kiri
  }
 
  if(svl==LOW && svr==HIGH)
   { 
    isRunning =1;
    Serial.println("left");
  left(); //belok kanan
  }
  
  if(svl==HIGH && svr==HIGH)
   {
    isRunning = 1;
    Serial.println("forward");
    forward(); //berhenti
  }
}
if(distance >= 30 && rest == 0){
  stop();
  rest = 1;// if 30 reached, motor 0 0,delay 2000, exit
  delay(2000);
}
  mpu();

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
    if(distance >= 30 && rest == 0){
    stop();
    rest = 1;// if 30 reached, motor 0 0,delay 2000, exit
    delay(2000);
}
    //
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
  mpu();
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


//PID
int pid()
 {
  double now = millis();  
  double dt = (now - prev_time)/1000.0;
  error = ideal - real;
  sum += error;
  change = (error - prev_error)/dt;
  double pid = (kp * error) + (ki * sum) + (kd * change);
  prev_error = error;
  prev_time = now;
  return pid;
}

void mpu(){
  //MPU6050
  // Point to the first data register (ACCEL_XOUT_H)
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);  
  Wire.endTransmission(false);
  
  // Request 14 bytes total (6 for accel, 2 for temp, 6 for gyro)
  Wire.requestFrom(MPU, 14, true);  
  
  // Combine high and low bytes for each reading
  accelX = Wire.read() << 8 | Wire.read(); 
  accelY = Wire.read() << 8 | Wire.read(); 
  accelZ = Wire.read() << 8 | Wire.read(); 
  tempRaw = Wire.read() << 8 | Wire.read(); 
  gyroX = Wire.read() << 8 | Wire.read(); 
  gyroY = Wire.read() << 8 | Wire.read(); 
  gyroZ = Wire.read() << 8 | Wire.read(); 

  // Convert raw values to standard units (using default +/- 2g and +/- 250 deg/s scales)
  float ax = accelX / 16384.0; // in g's
  float ay = accelY / 16384.0;
  float az = accelZ / 16384.0;

  float gx = gyroX / 131.0;    // in degrees/sec
  float gy = gyroY / 131.0;
  float gz = gyroZ / 131.0;

  /* Print results
  Serial.print("Accel (g): X="); Serial.print(ax);
  Serial.print(" Y="); Serial.print(ay);
  Serial.print(" Z="); Serial.println(az);

  Serial.print("Gyro (deg/s): X="); Serial.print(gx);
  Serial.print(" Y="); Serial.print(gy);
  Serial.print(" Z="); Serial.println(gz);

  Serial.println("--------------------");
  delay(500);*/
}