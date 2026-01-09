


///////////////////////////////////////////////////////////////////////////////////////////////////////////
#include <Servo.h>

#define frontTrigPin 13
#define frontEchoPin 12
#define leftTrigPin 2
#define leftEchoPin 3
#define rightTrigPin 7
#define rightEchoPin 4
#define redLed 9
#define greenLed 8

Servo ssm;
Servo esc;

int steering, throttle;
double steeringKp = 0.072, steeringKi = 0.025, steeringKd = 0.0915;
double steeringError, steeringSetpoint = 30, steeringPrevError, steeringCumulativeError;
double steeringCurrentTime, steeringPrevTime, steeringElapsedTime;
double steeringPIDOutput;
double oldLeftDistance, oldRightDistance;

void setVehicle(int s, int v) {
  s = min(max(0, s), 180);
  v = min(max(70, v), 110);
  ssm.write(s);
  esc.write(v);
}

double PIDSteering(double steeringInput) {
  steeringCurrentTime = millis();
  steeringElapsedTime = (steeringCurrentTime - steeringPrevTime) / 1000;

  steeringError = steeringSetpoint - steeringInput;
  steeringCumulativeError += steeringError * steeringElapsedTime;
  double steeringRateError = (steeringError - steeringPrevError) / steeringElapsedTime;

  steeringPIDOutput = steeringKp * steeringError + steeringKi * steeringCumulativeError + steeringKd * steeringRateError;

  steeringPrevError = steeringError;
  steeringPrevTime = steeringCurrentTime;

  return steeringPIDOutput;
}

void setup() {
  Serial.begin(9600);
  pinMode(frontTrigPin, OUTPUT);
  pinMode(frontEchoPin, INPUT);
  pinMode(leftTrigPin, OUTPUT);
  pinMode(leftEchoPin, INPUT);
  pinMode(rightTrigPin, OUTPUT);
  pinMode(rightEchoPin, INPUT);
  pinMode(redLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
  ssm.attach(5);
  esc.attach(6);
}

void loop() {
  float frontDistance = getDistance(frontTrigPin, frontEchoPin);

  if (frontDistance < 30) {
    digitalWrite(redLed, HIGH);
    digitalWrite(greenLed, LOW);
  } else {
    digitalWrite(redLed, LOW);
    digitalWrite(greenLed, HIGH);
  }

  if (frontDistance >= 25 && frontDistance <= 34) {
    throttle = 90;
    setVehicle(steering, throttle);
  }
  else if (frontDistance < 37) {
    // First go to neutral
    throttle = 90;
    setVehicle(90, throttle);  // Center steering while stopping
    delay(350);

    // Reverse with active steering control
    throttle = 80;  // Reverse speed
    
    setVehicle(steering, throttle);
    delay(40);
  } else {
    throttle = 95;
    setVehicle(steering, throttle);
    delay(15);
    setVehicle(steering, 90);
    delay(180);
  }

  float leftDistance = getFilteredDistance(leftTrigPin, leftEchoPin, oldLeftDistance);
  float rightDistance = getFilteredDistance(rightTrigPin, rightEchoPin, oldRightDistance);

  if (leftDistance < 30) {
    steering = 90 + PIDSteering(31 - leftDistance);
  } else if (rightDistance < 25) {
    steering = 90 - PIDSteering(rightDistance - 30);
  } else {
    steering = 90;
  }

  setVehicle(steering, throttle);

  Serial.print("Front: ");
  Serial.print(frontDistance);
  Serial.print(" | Throttle: ");
  Serial.print(throttle);
  Serial.print(" | Steering: ");
  Serial.println(steering);

  delay(50);
}

float getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 4000);
  return duration == 0 ? 50 : (duration / 2.0) * 0.03435;
}

float getFilteredDistance(int trigPin, int echoPin, double &oldDistance) {
  float distance = getDistance(trigPin, echoPin);
  if (distance == 100) {
    return oldDistance;
  }
  oldDistance = distance;
  return distance;
}
