// #include <Servo.h> //define the servo library
// Servo ssm; //create an instance of the servo object called ssm
// Servo esc; //create an instance of the servo object called esc
// int steering=90, throttle=90; //defining global variables to use later
// //
// #define trigPin1 13
// #define echoPin1 12
// #define trigPin2 11
// #define echoPin2 10
// #define redLed 9 //Red positive to Arduino pin 9
// #define greenLed 8 //Green positive to Arduino pin 8
// void setup() {
// Serial.begin (9600); //Serial communications at 9600 bps
// pinMode(trigPin1, OUTPUT); //Set the trigPin1 as output
// pinMode(echoPin1, INPUT); //Set the echoPin1 as input
// pinMode(trigPin2, OUTPUT); //Set the trigPin2 as output
// pinMode(echoPin2, INPUT); //Set the echoPin2 as input
// pinMode(redLed, OUTPUT); //Set the redLed as output
// pinMode(greenLed, OUTPUT); //Set the greenLed as output
// ssm.attach(5); //define that ssm is connected at pin 10
// esc.attach(6); //define that esc is connected at pin 11
// }
// void loop() {
// float time1, distance1, time2, distance2, distance,s,v;
// digitalWrite(trigPin1, LOW);
// delayMicroseconds(2);
// digitalWrite(trigPin1, HIGH);
// delayMicroseconds(10);
// digitalWrite(trigPin1, LOW);
// steering=95;
// throttle=95;
// // Call the setVehicle function to set the vehicle steering and throttle values
// //setVehicle(90, 100);
// //delay(2000);
// //setVehicle(90, 90);
// //delay(2000);
// //setVehicle(90, 80);
// //delay(2000);
// //setVehicle(90, 90);
// //delay(2000);

// time1 = pulseIn(echoPin1, HIGH, 10000); // Arduino will only wait 10000
// if (time1==0) {
//    time1=10000;
// }
// //microseconds for the echo pulse to be read.
// //Do filtering; 
// distance1 = 0.000343* time1/2;
// Serial.print(time1);
// Serial.print(" μs");
// Serial.print(distance1);
// Serial.print("m");
// delayMicroseconds(20);
// digitalWrite(trigPin2, LOW);
// delayMicroseconds(2);
// digitalWrite(trigPin2, HIGH);
// delayMicroseconds(10);
// digitalWrite(trigPin2, LOW);
// time2 = pulseIn(echoPin2, HIGH, 2000); // Arduino will only wait 2000
// //microseconds for the echo pulse to be read.
// //Do filtering; Do calibration: time2 = f2(time2);
// if (time2==0) {
//    time2=10000;
// }
// distance2 = 0.000343* time2/2;
// Serial.print(time2);
// Serial.print(" μs");
// Serial.print(distance2);
// Serial.println("m");
// delay(100);
// distance=(distance1+distance2)/2;
// if (distance< 0.2) {
// digitalWrite(redLed,HIGH);
// digitalWrite(greenLed,LOW);
// setVehicle(90, 90);}
// else {
// digitalWrite(redLed,LOW);
// digitalWrite(greenLed,HIGH);
// setVehicle(90, 100);}
// delay(100);


// }
// void setVehicle(int s, int v)
// {
// s=min(max(0,s),180); //saturate steering command
// v=min(max(70,v),110); //saturate velocity command
// ssm.write(s); //write steering value to steering servo
// esc.write(v); //write velocity value to the ESC unit
// }

#define trigPin 13 // Trig connected to Arduino pin 13
#define echoPin 12 // Echo connected to Arduino pin 12
#define redLed 9   // Red LED connected to pin 9
#define greenLed 8 // Green LED connected to pin 8

// Kalman filter parameters
float y_k = 0;         // Estimated state (distance in mm)
float z_k = 0;         // Measurement from the sensor (distance in mm)
float P_k = 1;         // Error covariance
float Q = 0;           // Process noise covariance (set to 0)
float R = 1;           // Measurement noise covariance
float K_k = 0;         // Kalman gain
float A = 1;           // State transition matrix
float H = 1;           // Observation matrix
float T = 0.1;         // Sampling time (adjust as needed)
float u = 0;           // Known speed of movement (mm/s, adjust as required)

void setup() {
    Serial.begin(9600);            // Initialize serial communication at 9600 bps
    pinMode(trigPin, OUTPUT);      // Set trigPin as an output
    pinMode(echoPin, INPUT);       // Set echoPin as an input
    pinMode(redLed, OUTPUT);       // Set red LED pin as output
    pinMode(greenLed, OUTPUT);     // Set green LED pin as output
    digitalWrite(redLed, LOW);     // Ensure LEDs are off initially
    digitalWrite(greenLed, LOW);
}

void loop() {
    float time1, distance1;

    // Send ultrasonic pulse
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // Measure the pulse duration
    time1 = pulseIn(echoPin, HIGH, 20000); // Wait up to 20 ms (20,000 µs) for the echo
    distance1=0.343*time1/2;
    if (time1 > 0) {
        // Convert time to distance (mm)
        z_k = 0.343 * time1 / 2;

        // Kalman filter implementation
        // 1. Prediction step
        y_k = A * y_k + T * u;          // Predict the next state
        P_k = A * P_k * A;              // Update error covariance (no Q since Q = 0)

        // 2. Correction step
        K_k = P_k * H / (H * P_k * H + R); // Calculate Kalman gain
        y_k = y_k + K_k * (z_k - H * y_k); // Update estimate with measurement
        P_k = (1 - K_k * H) * P_k;         // Update error covariance

        // Debugging: Print results
        Serial.print("Measured Distance: ");
        Serial.print(z_k);
        Serial.println(" mm");

        Serial.print("Kalman Estimated Distance: ");
        Serial.print(y_k);
        Serial.println(" mm");

    
    }
if (distance1< 200) {
digitalWrite(redLed,HIGH);
digitalWrite(greenLed,LOW);}
else {
digitalWrite(redLed,LOW);
digitalWrite(greenLed,HIGH);}
    delay(100); // Adjust sampling time as needed
}
