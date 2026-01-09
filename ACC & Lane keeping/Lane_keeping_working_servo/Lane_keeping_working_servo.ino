
// // ////////////////////////////////////////////////////////////////////////
// #include <Servo.h>

// #define frontTrigPin 13
// #define frontEchoPin 12
// #define leftTrigPin 2
// #define leftEchoPin 3
// #define rightTrigPin 7
// #define rightEchoPin 4

// Servo ssm;
// Servo esc;

// int steering, throttle;
// double steeringKp = 0.1, steeringKi = 0.07, steeringKd = 0.05;
// double steeringError, steeringSetpoint = 30, steeringPrevError, steeringCumulativeError;
// double steeringCurrentTime, steeringPrevTime, steeringElapsedTime;
// double steeringProportional, steeringIntegral, steeringDerivative;
// int steeringPIDOutput;
// double steeringInputDiff;

// double throttleKp = 0.1, throttleKi = 0, throttleKd = 0;
// double throttleError, throttleSetpoint = 35, throttlePrevError, throttleCumulativeError;
// double throttleCurrentTime, throttlePrevTime, throttleElapsedTime;
// double throttleProportional, throttleIntegral, throttleDerivative;
// int throttlePIDOutput;
// double throttleInputDiff;
// double throttleOutput;
// double oldLeftDistance, oldRightDistance;

// void setVehicle(int s, int v) 
// {
//   s = min(max(0, s), 180);
//   v = min(max(70, v), 110);
//   ssm.write(s);
//   esc.write(v);
// }

// double PIDSteering(double steeringInput) 
// {
//   steeringCurrentTime = millis();
//   steeringElapsedTime = (steeringCurrentTime - steeringPrevTime);

//   steeringError = steeringSetpoint - steeringInput;
//   steeringCumulativeError += steeringError * steeringElapsedTime;
//   double steeringRateError = (steeringError - steeringPrevError) / steeringElapsedTime;

//   steeringProportional = steeringError * steeringKp;
//   steeringIntegral = steeringCumulativeError * steeringKi;
//   steeringDerivative = steeringRateError * steeringKd;

//   steeringPIDOutput = steeringProportional + steeringIntegral + steeringDerivative;

//   steeringPrevError = steeringError;
//   steeringPrevTime = steeringCurrentTime;

//   return steeringPIDOutput;
// }

// double PIDThrottle(double throttleInput) {
//   throttleCurrentTime = millis();
//   throttleElapsedTime = (throttleCurrentTime - throttlePrevTime);

//   throttleError = throttleSetpoint - throttleInput;
//   throttleCumulativeError += throttleError * throttleElapsedTime;
//   double throttleRateError = (throttleError - throttlePrevError) / throttleElapsedTime;

//   throttleProportional = throttleError * throttleKp;
//   throttleIntegral = throttleCumulativeError * throttleKi;
//   throttleDerivative = throttleRateError * throttleKd;

//   throttlePIDOutput = throttleProportional + throttleIntegral + throttleDerivative;

//   throttlePrevError = throttleError;
//   throttlePrevTime = throttleCurrentTime;

//   return throttlePIDOutput;
// }

// void setup() {
//   Serial.begin(9600);
//   pinMode(frontTrigPin, OUTPUT);
//   pinMode(frontEchoPin, INPUT);
//   pinMode(leftTrigPin, OUTPUT);
//   pinMode(leftEchoPin, INPUT);
//   pinMode(rightTrigPin, OUTPUT);
//   pinMode(rightEchoPin, INPUT);
//   ssm.attach(5);
//   esc.attach(6);
// }

// void loop() {
//   float frontTime, frontDistance;
//   digitalWrite(frontTrigPin, LOW);
//   delayMicroseconds(6);
//   digitalWrite(frontTrigPin, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(frontTrigPin, LOW);

//   frontTime = pulseIn(frontEchoPin, HIGH, 4000);
//   frontDistance = ((frontTime / 2) * 0.03435);

//   if (frontDistance <= 0) 
//   {
//     frontDistance = 50;
//   }

//   if (frontDistance < 35) 
//   {
//     // Stop the vehicle if the front distance is less than 35 cm
//     setVehicle(90, 70);
//     return;
//   }

//   throttleOutput = PIDThrottle(frontDistance);

//   if (frontDistance < 25) 
//   {
//     throttle = 80 - 0.3*(throttleOutput);
//     delay(1000);
//   } else 
//   {
//     throttle = 97 - 0.3*throttleOutput;
//     delay(1000);
//   }

//   float leftTime, leftDistance;
//   digitalWrite(leftTrigPin, LOW);
//   delayMicroseconds(2);
//   digitalWrite(leftTrigPin, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(leftTrigPin, LOW);
//   leftTime = pulseIn(leftEchoPin, HIGH, 5500);

//   if (leftTime == 0) 
//   {
//     leftDistance = oldLeftDistance;
//   } 
//   else 
//   {
//     leftDistance = ((leftTime / 2) * 0.03435);
//   }

//   oldLeftDistance = leftDistance;

//   float rightTime, rightDistance;
//   digitalWrite(rightTrigPin, LOW);
//   delayMicroseconds(2);
//   digitalWrite(rightTrigPin, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(rightTrigPin, LOW);
//   rightTime = pulseIn(rightEchoPin, HIGH, 5500);

//   if (rightTime == 0) 
//   {
//     rightDistance = oldRightDistance;
//   } 
//   else 
//   {
//     rightDistance = ((rightTime / 2) * 0.03435);
//   }

//   oldRightDistance = rightDistance;

//   if (leftDistance < 25) 
//   {
//     steeringInputDiff = 30 - leftDistance;
//     steering = 90 + PIDSteering(steeringInputDiff);
//   } 
//   else if (rightDistance < 25) 
//   {
//     steeringInputDiff = rightDistance - 30;
//     steering = 90 - PIDSteering(steeringInputDiff);
//   } 
//   else 
//   {
//     steering = 90;
//   }

//   setVehicle(steering, throttle);

//   // Print information about the current state
//   Serial.print("Front Distance: ");
//   Serial.print(frontDistance);
//   Serial.print(" | Throttle Output: ");
//   Serial.print(throttleOutput);
//   Serial.print(" | Throttle: ");
//   Serial.print(throttle);
//   Serial.print(" | Left Distance: ");
//   Serial.print(leftDistance);
//   Serial.print(" | Right Distance: ");
//   Serial.print(rightDistance);
//   Serial.print(" | Steering Angle: ");
//   Serial.print(steering);
//   Serial.print(" | Throttle Error: ");
//   Serial.print(throttleError);
//   Serial.print(" | Left Pulse Time: ");
//   Serial.print(leftTime);
//   Serial.print(" | Right Pulse Time: ");
//   Serial.print(rightTime);
//   Serial.print(" | Front Pulse Time: ");
//   Serial.println(frontTime);

//   delay(100);
// }



// /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


// #include <Servo.h>

// #define frontTrigPin 13
// #define frontEchoPin 12
// #define leftTrigPin 2
// #define leftEchoPin 3
// #define rightTrigPin 7
// #define rightEchoPin 4

// Servo ssm;
// Servo esc;

// int steering, throttle;
// double steeringKp = 0.7, steeringKi = 0.07, steeringKd = 0.05;
// double steeringError, steeringSetpoint = 30, steeringPrevError, steeringCumulativeError;
// double steeringCurrentTime, steeringPrevTime, steeringElapsedTime;
// double steeringProportional, steeringIntegral, steeringDerivative;
// int steeringPIDOutput;
// double steeringInputDiff;

// double throttleKp = 0.8, throttleKi = 0, throttleKd = 0;
// double throttleError, throttleSetpoint = 35, throttlePrevError, throttleCumulativeError;
// double throttleCurrentTime, throttlePrevTime, throttleElapsedTime;
// double throttleProportional, throttleIntegral, throttleDerivative;
// int throttlePIDOutput;
// double throttleInputDiff;
// double throttleOutput;
// double oldLeftDistance, oldRightDistance;

// void setVehicle(int s, int v) {
//   s = min(max(0, s), 180);
//   v = min(max(70, v), 110);
//   ssm.write(s);
//   esc.write(v);
// }

// double PIDSteering(double steeringInput) {
//   steeringCurrentTime = millis();
//   steeringElapsedTime = (steeringCurrentTime - steeringPrevTime);

//   steeringError = steeringSetpoint - steeringInput;
//   steeringCumulativeError += steeringError * steeringElapsedTime;
//   double steeringRateError = (steeringError - steeringPrevError) / steeringElapsedTime;

//   steeringProportional = steeringError * steeringKp;
//   steeringIntegral = steeringCumulativeError * steeringKi;
//   steeringDerivative = steeringRateError * steeringKd;

//   steeringPIDOutput = steeringProportional + steeringIntegral + steeringDerivative;

//   steeringPrevError = steeringError;
//   steeringPrevTime = steeringCurrentTime;

//   return steeringPIDOutput;
// }

// double PIDThrottle(double throttleInput) {
//   throttleCurrentTime = millis();
//   throttleElapsedTime = (throttleCurrentTime - throttlePrevTime);

//   throttleError = throttleSetpoint - throttleInput;
//   throttleCumulativeError += throttleError * throttleElapsedTime;
//   double throttleRateError = (throttleError - throttlePrevError) / throttleElapsedTime;

//   throttleProportional = throttleError * throttleKp;
//   throttleIntegral = throttleCumulativeError * throttleKi;
//   throttleDerivative = throttleRateError * throttleKd;

//   throttlePIDOutput = throttleProportional + throttleIntegral + throttleDerivative;

//   throttlePrevError = throttleError;
//   throttlePrevTime = throttleCurrentTime;

//   return throttlePIDOutput;
// }

// void setup() {
//   Serial.begin(9600);
//   pinMode(frontTrigPin, OUTPUT);
//   pinMode(frontEchoPin, INPUT);
//   pinMode(leftTrigPin, OUTPUT);
//   pinMode(leftEchoPin, INPUT);
//   pinMode(rightTrigPin, OUTPUT);
//   pinMode(rightEchoPin, INPUT);
//   ssm.attach(5);
//   esc.attach(6);
// }

// void loop() {
//   float frontTime, frontDistance;
//   digitalWrite(frontTrigPin, LOW);
//   delayMicroseconds(6);
//   digitalWrite(frontTrigPin, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(frontTrigPin, LOW);

//   frontTime = pulseIn(frontEchoPin, HIGH, 4000);
//   frontDistance = ((frontTime / 2) * 0.03435);

//   if (frontDistance <= 0) {
//     frontDistance = 50;
//   }

//   if (frontDistance < 35) {
//     // Stop the vehicle if the front distance is less than 35 cm
//     setVehicle(90, 70);
//     return;
//   }

//   throttleOutput = PIDThrottle(frontDistance);

//   if (frontDistance < 25) {
//     throttle = 80 - 0.3 * throttleOutput;
//   } else {
//     throttle = 97 - 0.3 * throttleOutput;
//   }

//   // Implement PWM Throttle Control
//   setVehicle(steering, throttle);
//   delay(750); // Throttle for 75 milliseconds
//   setVehicle(steering, 90); // Neutral throttle for 25 milliseconds
//   delay(250); // Pause for 25 milliseconds

//   float leftTime, leftDistance;
//   digitalWrite(leftTrigPin, LOW);
//   delayMicroseconds(2);
//   digitalWrite(leftTrigPin, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(leftTrigPin, LOW);
//   leftTime = pulseIn(leftEchoPin, HIGH, 5500);

//   if (leftTime == 0) {
//     leftDistance = oldLeftDistance;
//   } else {
//     leftDistance = ((leftTime / 2) * 0.03435);
//   }

//   oldLeftDistance = leftDistance;

//   float rightTime, rightDistance;
//   digitalWrite(rightTrigPin, LOW);
//   delayMicroseconds(2);
//   digitalWrite(rightTrigPin, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(rightTrigPin, LOW);
//   rightTime = pulseIn(rightEchoPin, HIGH, 5500);

//   if (rightTime == 0) {
//     rightDistance = oldRightDistance;
//   } else {
//     rightDistance = ((rightTime / 2) * 0.03435);
//   }

//   oldRightDistance = rightDistance;

//   if (leftDistance < 25) {
//     steeringInputDiff = 30 - leftDistance;
//     steering = 90 + PIDSteering(steeringInputDiff);
//   } else if (rightDistance < 25) {
//     steeringInputDiff = rightDistance - 30;
//     steering = 90 - PIDSteering(steeringInputDiff);
//   } else {
//     steering = 90;
//   }

//   setVehicle(steering, throttle);

//   // Print information about the current state
//   Serial.print("Front Distance: ");
//   Serial.print(frontDistance);
//   Serial.print(" | Throttle Output: ");
//   Serial.print(throttleOutput);
//   Serial.print(" | Throttle: ");
//   Serial.print(throttle);
//   Serial.print(" | Left Distance: ");
//   Serial.print(leftDistance);
//   Serial.print(" | Right Distance: ");
//   Serial.print(rightDistance);
//   Serial.print(" | Steering Angle: ");
//   Serial.print(steering);
//   Serial.print(" | Throttle Error: ");
//   Serial.print(throttleError);
//   Serial.print(" | Left Pulse Time: ");
//   Serial.print(leftTime);
//   Serial.print(" | Right Pulse Time: ");
//   Serial.print(rightTime);
//   Serial.print(" | Front Pulse Time: ");
//   Serial.println(frontTime);

//   delay(10000);
// }


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// working steering

#include <Servo.h>

#define frontTrigPin 13
#define frontEchoPin 12
#define leftTrigPin 2
#define leftEchoPin 3
#define rightTrigPin 7
#define rightEchoPin 4

Servo ssm;
Servo esc;

int steering, throttle;
double steeringKp = 0.15, steeringKi = 0.05, steeringKd = 0.1; // Tuned values
double steeringError, steeringSetpoint = 30, steeringPrevError, steeringCumulativeError;
double steeringCurrentTime, steeringPrevTime, steeringElapsedTime;
double steeringPIDOutput;
double throttleKp = 0.1, throttleKi = 0, throttleKd = 0; // Tuned values
double throttleError, throttleSetpoint = 35, throttlePrevError, throttleCumulativeError;
double throttleCurrentTime, throttlePrevTime, throttleElapsedTime;
double throttlePIDOutput;
double oldLeftDistance, oldRightDistance;

void setVehicle(int s, int v) {
  s = min(max(0, s), 180);
  v = min(max(70, v), 110);
  ssm.write(s);
  esc.write(v);
}

double PIDSteering(double steeringInput) {
  steeringCurrentTime = millis();
  steeringElapsedTime = (steeringCurrentTime - steeringPrevTime) / 1000.0; // Convert to seconds

  steeringError = steeringSetpoint - steeringInput;
  steeringCumulativeError += steeringError * steeringElapsedTime;
  double steeringRateError = (steeringError - steeringPrevError) / steeringElapsedTime;

  steeringPIDOutput = steeringKp * steeringError + steeringKi * steeringCumulativeError + steeringKd * steeringRateError;

  steeringPrevError = steeringError;
  steeringPrevTime = steeringCurrentTime;

  return steeringPIDOutput;
}

double PIDThrottle(double throttleInput) {
  throttleCurrentTime = millis();
  throttleElapsedTime = (throttleCurrentTime - throttlePrevTime) / 1000.0; // Convert to seconds

  throttleError = throttleSetpoint - throttleInput;
  throttleCumulativeError += throttleError * throttleElapsedTime;
  double throttleRateError = (throttleError - throttlePrevError) / throttleElapsedTime;

  throttlePIDOutput = throttleKp * throttleError + throttleKi * throttleCumulativeError + throttleKd * throttleRateError;

  throttlePrevError = throttleError;
  throttlePrevTime = throttleCurrentTime;

  return throttlePIDOutput;
}

void setup() {
  Serial.begin(9600);
  pinMode(frontTrigPin, OUTPUT);
  pinMode(frontEchoPin, INPUT);
  pinMode(leftTrigPin, OUTPUT);
  pinMode(leftEchoPin, INPUT);
  pinMode(rightTrigPin, OUTPUT);
  pinMode(rightEchoPin, INPUT);
  ssm.attach(5);
  esc.attach(6);
}

void loop() {
  float frontDistance = getDistance(frontTrigPin, frontEchoPin);
  if (frontDistance < 35) {
    setVehicle(90, 80); // Stop vehicle
    return;
  }

  throttlePIDOutput = PIDThrottle(frontDistance);
  throttle = constrain(97 - 0.3 * throttlePIDOutput, 70, 110);

  float leftDistance = getFilteredDistance(leftTrigPin, leftEchoPin, oldLeftDistance);
  float rightDistance = getFilteredDistance(rightTrigPin, rightEchoPin, oldRightDistance);

  if (leftDistance < 25) {
    steering = 90 + PIDSteering(30 - leftDistance);
  } else if (rightDistance < 25) {
    steering = 90 - PIDSteering(rightDistance - 30);
  } else {
    steering = 90; // Centered steering
  }

  setVehicle(steering, throttle);

  Serial.print("Front: ");
  Serial.print(frontDistance);
  Serial.print(" | Throttle: ");
  Serial.print(throttle);
  Serial.print(" | Steering: ");
  Serial.println(steering);

  delay(1000); // Adjust based on system requirements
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
  if (distance == 50) {
    return oldDistance; // Use old value if no valid reading
  }
  oldDistance = distance;
  return distance;
}


//////////////////////////////////////////////////////////////////////


