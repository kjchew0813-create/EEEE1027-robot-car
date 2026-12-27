#include <LiquidCrystal.h>
#include <Wire.h>
#include <math.h>

// ---------------- Pins ----------------
const int mr1 = A3;
const int mr2 = 12;
const int ml1 = A1;
const int ml2 = A2;
const int sr  = 2;
const int sl  = 13;
const int enr = 11;
const int enl = 3;

int svr = 0;
int svl = 0;

// ---------------- Motion settings ----------------
int normalSpeed = 120;
int climbSpeed  = 255;
int vspeed      = 255;
int tspeed      = 170;
int spinSpeed   = 170;
int tdelay      = 20;

// ---------------- Ramp settings ----------------
const float RAMP_ON_DEG  = 12;
const float RAMP_OFF_DEG = 5;

const unsigned long RAMP_ON_MS  = 200;
const unsigned long RAMP_OFF_MS = 50;

const float SPIN_TARGET = 360;
const float SPIN_EARLY  = 15;
const unsigned long SPIN_TIMEOUT = 6000;

// climbing: 0 = waiting
//           1 = climbing
//           2 = ramp finished
int climbing = 0;

float tiltAvg = 0;
unsigned long climbStart = 0;

// ---------------- State ----------------
double seconds = 0;
int isRunning = 0;

// ---------------- MPU6050 ----------------
const int MPU = 0x68;
const float GYRO_SCALE = 65.5;

float gyroOffsetZ = 0;
float gyroOffsetPitch = 0;
float angle = 0;
float pitch = 0;

unsigned long prevTime = 0;
unsigned long prevTiltTime = 0;

float axf = 0, ayf = 0, azf = 0;
float tiltBase = 0;
float tilt = 0;
float showtilt = 0;

// ---------------- LCD ----------------
const int rs = 8, en = 9, d4 = 4, d5 = 5, d6 = 6, d7 = 7;

LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// =====================================================
// MPU6050 GYRO
// =====================================================

int16_t readGyroZRaw() {
  Wire.beginTransmission(MPU);
  Wire.write(0x47); // Gyro Z-axis (yaw)
  if (Wire.endTransmission(false) != 0) return 0;

  if (Wire.requestFrom((uint8_t)MPU, (uint8_t)2, (uint8_t)true) != 2) return 0;

  uint8_t hi = Wire.read();
  uint8_t lo = Wire.read();

  return (int16_t)((hi << 8) | lo);
}

int16_t readGyroPitchRaw() {
  Wire.beginTransmission(MPU);
  Wire.write(0x43); // Gyro X-axis (pitch when Y points forward)
  if (Wire.endTransmission(false) != 0) return 0;

  if (Wire.requestFrom((uint8_t)MPU, (uint8_t)2, (uint8_t)true) != 2) return 0;

  uint8_t hi = Wire.read();
  uint8_t lo = Wire.read();

  return (int16_t)((hi << 8) | lo);
}

void calibrateMPU() {
  long totalZ = 0;
  long totalPitch = 0;

  for (int i = 0; i < 1000; i++) {
    totalZ += readGyroZRaw();
    totalPitch += readGyroPitchRaw();
    delay(2);
  }

  gyroOffsetZ = (totalZ / 1000.0) / GYRO_SCALE;
  gyroOffsetPitch = (totalPitch / 1000.0) / GYRO_SCALE;
}

void updateAngle() {
  float gz = readGyroZRaw() / GYRO_SCALE - gyroOffsetZ;

  unsigned long now = micros();
  float dt = (now - prevTime) / 1000000.0;
  prevTime = now;

  angle += gz * dt;
}

// =====================================================
// MPU6050 ACCELEROMETER & COMPLEMENTARY FILTER
// =====================================================

bool readAccel(float &ax, float &ay, float &az) {
  Wire.beginTransmission(MPU);
  Wire.write(0x3B);

  if (Wire.endTransmission(false) != 0) {
    return false;
  }

  if (Wire.requestFrom((uint8_t)MPU, (uint8_t)6, (uint8_t)true) != 6) {
    return false;
  }

  uint8_t b[6];
  for (int i = 0; i < 6; i++) {
    b[i] = Wire.read();
  }

  ax = (int16_t)((b[0] << 8) | b[1]) / 16384.0;
  ay = (int16_t)((b[2] << 8) | b[3]) / 16384.0;
  az = (int16_t)((b[4] << 8) | b[5]) / 16384.0;

  return true;
}

float rawTiltDeg() {
  float ax, ay, az;

  if (!readAccel(ax, ay, az)) {
    return pitch + tiltBase;
  }

  axf = 0.9 * axf + 0.1 * ax;
  ayf = 0.9 * ayf + 0.1 * ay;
  azf = 0.9 * azf + 0.1 * az;

  // Pitch with Y-axis pointing forward
  return atan2(-ayf, sqrt(axf * axf + azf * azf)) * 57.2958;
}

void updateTilt() {
  unsigned long now = micros();
  float dt = (now - prevTiltTime) / 1000000.0;
  prevTiltTime = now;

  float accPitch = rawTiltDeg() - tiltBase;
  float gyroPitchRate = (readGyroPitchRaw() / GYRO_SCALE) - gyroOffsetPitch;

  // If tilt dips before rising when you lift the front by hand, change + to -
  pitch = 0.96 * (pitch + gyroPitchRate * dt) + 0.04 * accPitch;
  tilt = fabs(pitch);
  // slow average (about 0.5 s at typical loop rates)
  tiltAvg = 0.98 * tiltAvg + 0.02 * tilt;

// ignore the first 500 ms of the climb (base bump, settling)
if (climbing == 1 && millis() - climbStart > 500 && tiltAvg > showtilt) {
  showtilt = tiltAvg;
}

  /* Only latch peak tilt while actively climbing
  if (climbing == 1 && tilt > showtilt) {
    showtilt = tilt;
  }*/
}

// =====================================================
// LCD
// =====================================================

void updateLCD() {
  static unsigned long last = 0;

  if (millis() - last < 200) return;
  last = millis();

  if (isRunning == 1) {
    seconds = millis() / 1000.0;
  }

  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(seconds, 1);
  lcd.print(" A:");
  lcd.print(angle, 0);
  lcd.print("     ");

  lcd.setCursor(0, 1);
  lcd.print("Tilt:");
  lcd.print(showtilt, 0);
  lcd.print(" C:");
  lcd.print(climbing);
  lcd.print("     ");

  Serial.print("Angle: ");
  Serial.print(angle);
  Serial.print(" Tilt: ");
  Serial.print(tilt);
  Serial.print(" Climbing: ");
  Serial.println(climbing);
}

// =====================================================
// SENSING
// =====================================================

void sense() {
  updateAngle();
  updateTilt();
  updateLCD();
}

// =====================================================
// 360 DEGREE SPIN
// =====================================================

void spin360() {
  stop();
  delay(10000);

  prevTime = micros();

  float startAngle = angle;
  unsigned long t0 = millis();

  digitalWrite(mr1, LOW);
  digitalWrite(mr2, HIGH);
  digitalWrite(ml1, HIGH);
  digitalWrite(ml2, LOW);

  analogWrite(enr, spinSpeed);
  analogWrite(enl, spinSpeed);

  while (fabs(angle - startAngle) < (SPIN_TARGET - SPIN_EARLY)) {
    updateAngle();

    if (millis() - t0 > SPIN_TIMEOUT) {
      break;
    }
  }

  stop();
  delay(300);

  prevTime = micros();
  prevTiltTime = micros();
}

// =====================================================
// RAMP DETECTION
// =====================================================

void handleRamp() {
  static unsigned long since = 0;

  // WAITING FOR RAMP
  if (climbing == 0) {
    if (tilt > RAMP_ON_DEG) {
      if (since == 0) {
        since = millis();
      }

      if (millis() - since >= RAMP_ON_MS) {
        climbing = 1;
        climbStart = millis();
        vspeed = climbSpeed;
        since = 0;
      }
    } else {
      since = 0;
    }
  }

  // CLIMBING RAMP
  else if (climbing == 1) {
    if (tilt < RAMP_OFF_DEG) {
      if (since == 0) {
        since = millis();
      }

      if (millis() - since >= RAMP_OFF_MS) {
        // TOP DETECTED
        climbing = 2;
        vspeed = 0;
        since = 0;

        stop();
        delay(500);

        spin360();

        vspeed = normalSpeed;
      }
    } else {
      since = 0;
    }
  }
}

// =====================================================
// SETUP
// =====================================================

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);

  pinMode(mr1, OUTPUT);
  pinMode(mr2, OUTPUT);
  pinMode(ml1, OUTPUT);
  pinMode(ml2, OUTPUT);

  pinMode(sr, INPUT);
  pinMode(sl, INPUT);

  stop();

  Wire.begin();
  Wire.setClock(400000);
  Wire.setWireTimeout(25000, true);

  // Wake MPU6050
  Wire.beginTransmission(MPU);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission(true);

  // Gyro +/-500 degrees/s
  Wire.beginTransmission(MPU);
  Wire.write(0x1B);
  Wire.write(0x08);
  Wire.endTransmission(true);

  // Enable DLPF (~21 Hz) to filter motor vibration
  Wire.beginTransmission(MPU);
  Wire.write(0x1A);
  Wire.write(0x04);
  Wire.endTransmission(true);

  delay(100);

  lcd.setCursor(0, 0);
  lcd.print("Calibrating...");
  lcd.setCursor(0, 1);
  lcd.print("Keep still");

  calibrateMPU();

  // Seed accelerometer filter before averaging
  float ax, ay, az;
  if (readAccel(ax, ay, az)) {
    axf = ax;
    ayf = ay;
    azf = az;
  }

  // Calibrate flat baseline
  tiltBase = 0;
  for (int i = 0; i < 100; i++) {
    if (readAccel(ax, ay, az)) {
      axf = 0.9 * axf + 0.1 * ax;
      ayf = 0.9 * ayf + 0.1 * ay;
      azf = 0.9 * azf + 0.1 * az;
      tiltBase += atan2(-ayf, sqrt(axf * axf + azf * azf)) * 57.2958;
    }
    delay(5);
  }
  tiltBase /= 100.0;

  lcd.clear();

  prevTime = micros();
  prevTiltTime = micros();
}

// =====================================================
// MAIN LOOP
// =====================================================

void loop() {
  sense();
  handleRamp();

  svr = !digitalRead(sr);
  svl = digitalRead(sl);

  forward();
}

// =====================================================
// MOTOR FUNCTIONS
// =====================================================

void forward() {
  digitalWrite(mr1, HIGH);
  digitalWrite(mr2, LOW);
  digitalWrite(ml1, HIGH);
  digitalWrite(ml2, LOW);

  analogWrite(enr, vspeed);
  analogWrite(enl, vspeed);
}

void backward() {
  digitalWrite(mr1, LOW);
  digitalWrite(mr2, HIGH);
  digitalWrite(ml1, LOW);
  digitalWrite(ml2, HIGH);

  analogWrite(enr, vspeed);
  analogWrite(enl, vspeed);
}

void right() {
  while (digitalRead(sl) == HIGH) {
    sense();

    digitalWrite(mr1, LOW);
    digitalWrite(mr2, HIGH);
    digitalWrite(ml1, HIGH);
    digitalWrite(ml2, LOW);

    analogWrite(enr, tspeed);
    analogWrite(enl, tspeed);

    delay(tdelay);
  }

  stop();
  forward();
}

void left() {
  digitalWrite(mr1, HIGH);
  digitalWrite(mr2, LOW);
  digitalWrite(ml1, LOW);
  digitalWrite(ml2, HIGH);

  analogWrite(enr, tspeed);
  analogWrite(enl, tspeed);

  delay(tdelay);
}

void stop() {
  analogWrite(enr, 0);
  analogWrite(enl, 0);
}