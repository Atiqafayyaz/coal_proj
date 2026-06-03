#include <Servo.h>
#include <NewPing.h>

#define SERVO_PIN 3
#define ULTRASONIC_SENSOR_TRIG 11
#define ULTRASONIC_SENSOR_ECHO 12
#define MAX_DISTANCE 400

#define DISTANCE_TO_CHECK 20

// 🔽 ULTRA SLOW SPEED (safe robotics level)
#define MAX_REGULAR_MOTOR_SPEED 20
#define MAX_MOTOR_ADJUST_SPEED 25

// Right motor
int enableRightMotor = 9;
int rightMotorPin1 = 7;
int rightMotorPin2 = 8;

// Left motor
int enableLeftMotor = 10;
int leftMotorPin1 = 5;
int leftMotorPin2 = 6;

NewPing mySensor(ULTRASONIC_SENSOR_TRIG, ULTRASONIC_SENSOR_ECHO, MAX_DISTANCE);
Servo myServo;

// 🔥 HARD SAFETY LIMIT (important fix)
int safeSpeed(int spd) {
  spd = constrain(spd, -30, 30);
  return spd;
}

void setup() {

  pinMode(enableRightMotor, OUTPUT);
  pinMode(rightMotorPin1, OUTPUT);
  pinMode(rightMotorPin2, OUTPUT);

  pinMode(enableLeftMotor, OUTPUT);
  pinMode(leftMotorPin1, OUTPUT);
  pinMode(leftMotorPin2, OUTPUT);

  myServo.attach(SERVO_PIN);
  myServo.write(90);

  rotateMotor(0, 0);
}

void loop() {

  int distance = mySensor.ping_cm();

  if (distance > 0 && distance < DISTANCE_TO_CHECK) {

    // STOP
    rotateMotor(0, 0);
    delay(300);

    // BACKWARD (slow)
    rotateMotor(-MAX_MOTOR_ADJUST_SPEED, -MAX_MOTOR_ADJUST_SPEED);
    delay(350);

    rotateMotor(0, 0);
    delay(250);

    // LOOK LEFT
    myServo.write(170);
    delay(500);
    int distanceLeft = mySensor.ping_cm();

    // LOOK RIGHT
    myServo.write(10);
    delay(500);
    int distanceRight = mySensor.ping_cm();

    // CENTER
    myServo.write(90);
    delay(300);

    // DECISION
    if (distanceLeft == 0 && distanceRight == 0) {
      rotateMotor(-MAX_MOTOR_ADJUST_SPEED, MAX_MOTOR_ADJUST_SPEED);
      delay(300);
    }
    else if (distanceLeft > distanceRight) {
      rotateMotor(MAX_MOTOR_ADJUST_SPEED, -MAX_MOTOR_ADJUST_SPEED);
      delay(300);
    }
    else {
      rotateMotor(-MAX_MOTOR_ADJUST_SPEED, MAX_MOTOR_ADJUST_SPEED);
      delay(300);
    }

    rotateMotor(0, 0);
    delay(200);
  }
  else {
    // FORWARD SLOW MOVE
    rotateMotor(MAX_REGULAR_MOTOR_SPEED, MAX_REGULAR_MOTOR_SPEED);
  }
}

void rotateMotor(int rightMotorSpeed, int leftMotorSpeed) {

  // safety clamp (MOST IMPORTANT FIX)
  rightMotorSpeed = safeSpeed(rightMotorSpeed);
  leftMotorSpeed = safeSpeed(leftMotorSpeed);

  // RIGHT motor
  if (rightMotorSpeed < 0) {
    digitalWrite(rightMotorPin1, HIGH);
    digitalWrite(rightMotorPin2, LOW);
  } else {
    digitalWrite(rightMotorPin1, LOW);
    digitalWrite(rightMotorPin2, HIGH);
  }

  // LEFT motor
  if (leftMotorSpeed < 0) {
    digitalWrite(leftMotorPin1, LOW);
    digitalWrite(leftMotorPin2, HIGH);
  } else {
    digitalWrite(leftMotorPin1, HIGH);
    digitalWrite(leftMotorPin2, LOW);
  }

  analogWrite(enableRightMotor, abs(rightMotorSpeed));
  analogWrite(enableLeftMotor, abs(leftMotorSpeed));
}
