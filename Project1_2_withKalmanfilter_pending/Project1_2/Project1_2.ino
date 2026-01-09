
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// #define trigPin1 13 // Trigger pin for Sensor 1
// #define echoPin1 12 // Echo pin for Sensor 1
// #define trigPin2 11 // Trigger pin for Sensor 2
// #define echoPin2 10 // Echo pin for Sensor 2
// #define redLed 9    // Red LED pin
// #define greenLed 8  // Green LED pin

// // Calibration parameters
// //sensor 1 and sensor 4
// const float m1 = 0.0175, c1 = -1.4639; // Sensor 1 calibration
// const float m2 = 0.017488, c2 = -1.3574;  // Sensor 2 calibration


// // Kalman filter parameters
// float y_k = 1482;         // Estimated state (distance in cm)
// float P_k = 1;         // Error covariance
// float R1 = 1;          // Measurement noise covariance for Sensor 1
// float R2 =1;          // Measurement noise covariance for Sensor 2
// float K = 0;           // Kalman gain
// float Q = 0;           // Process noise covariance
// float y1_k = 1482;        // Corrected state after Sensor 1
// float z1_k = 0, z2_k = 0; // Measurements from sensors
// float P1_k = 1;        // Intermediate error covariance
// float y_prev = 0;      // Previous calibrated distance
// float P_prev = 1;      // Previous error covariance

// // Stopping criteria
// const float thresholdPk = 0.1;  // Threshold for P_k difference
// const float thresholdYk = 0.1;   // Threshold for calibrated distance difference
// bool isRunning = true;

// // Timer variables
// unsigned long tic = 0, toc = 0;

// void setup() {
//     Serial.begin(9600);
//     pinMode(trigPin1, OUTPUT);
//     pinMode(echoPin1, INPUT);
//     pinMode(trigPin2, OUTPUT);
//     pinMode(echoPin2, INPUT);
//     pinMode(redLed, OUTPUT);
//     pinMode(greenLed, OUTPUT);
//     digitalWrite(redLed, HIGH);
//     digitalWrite(greenLed, LOW);

//     tic = millis(); // Start timer
//     Serial.println("Kalman Filtering Started...");
// }
// void loop() {
//     if (!isRunning) return;

//     float time1, time2, distance1, distance2;
//     float rawTime1, rawTime2, rawDistance1, rawDistance2;

//     // Sensor 1 measurement
//     digitalWrite(trigPin1, LOW);
//     delayMicroseconds(2);
//     digitalWrite(trigPin1, HIGH);
//     delayMicroseconds(10);
//     digitalWrite(trigPin1, LOW);
//     rawTime1 = pulseIn(echoPin1, HIGH, 30000); // Measure raw time in microseconds
//     if (rawTime1 > 0) {
//         rawDistance1 = 0.343 * rawTime1 / 2; // Convert raw time to raw distance
//         z1_k = rawTime1; // Raw time as measurement
//         distance1 = m1 * z1_k + c1; // Calibrated distance

//         // Update R1 based on distance range
//         if (rawDistance1 <= 210) {
//             R1 = 103.5349495;
//         } else if (rawDistance1 <= 300) {
//             R1 = 5.896565657;
//         } else if (rawDistance1 <= 400) {
//             R1 = 8.456969697;
//         } else if (rawDistance1 <= 500) {
//             R1 = 12.54333333;
//         } else if (rawDistance1 <= 600) {
//             R1 = 11.95919192;
//         } else if (rawDistance1 <= 700) {
//             R1 = 1.545353535;
//         } else if (rawDistance1 <= 800) {
//             R1 = 8.892525253;
//         } else if (rawDistance1 <= 900) {
//             R1 = 15.05969697;
//         } else if (rawDistance1 <= 1000) {
//             R1 = 9.323131313;
//         } else if (rawDistance1 <= 1100) {
//             R1 = 10.00111111;
//         } else if (rawDistance1 <= 1200) {
//             R1 = 6.714646465;
//         } else if (rawDistance1 <= 1300) {
//             R1 = 12.51262626;
//         } else if (rawDistance1 <= 1400) {
//             R1 = 3.80969697;
//         } else if (rawDistance1 <= 1500) {
//             R1 = 12.37373737;
//         } else {
//             R1 = 12.37373737;
//         }
//         Serial.print("Selected R1: ");
//         Serial.println(R1);
//     } else {
//         rawTime1 = -1;   // Invalid time
//         rawDistance1 = -1; // Invalid distance
//         distance1 = -1; // Invalid calibrated distance
//     }

//     // Sensor 2 measurement
//     digitalWrite(trigPin2, LOW);
//     delayMicroseconds(2);
//     digitalWrite(trigPin2, HIGH);
//     delayMicroseconds(10);
//     digitalWrite(trigPin2, LOW);
//     rawTime2 = pulseIn(echoPin2, HIGH, 30000); // Measure raw time in microseconds
//     if (rawTime2 > 0) {
//         rawDistance2 = 0.343 * rawTime2 / 2; // Convert raw time to raw distance
//         z2_k = rawTime2; // Raw time as measurement
//         distance2 = m2 * z2_k + c2; // Calibrated distance

//         // Update R2 based on distance range
//         if (rawDistance2 <= 210) {
//             R2 = 7.657676768;
//         } else if (rawDistance2 <= 300) {
//             R2 = 355.8863636;
//         } else if (rawDistance2 <= 400) {
//             R2 = 11.09858586;
//         } else if (rawDistance2 <= 500) {
//             R2 = 59.38292929;
//         } else if (rawDistance2 <= 600) {
//             R2 = 107.9671717;
//         } else if (rawDistance2 <= 700) {
//             R2 = 2.663737374;
//         } else if (rawDistance2 <= 800) {
//             R2 = 24.29040404;
//         } else if (rawDistance2 <= 900) {
//             R2 = 6.585454545;
//         } else if (rawDistance2 <= 1000) {
//             R2 = 72.05444444;
//         } else if (rawDistance2 <= 1100) {
//             R2 = 15.56070707;
//         } else if (rawDistance2 <= 1200) {
//             R2 = 12.48191919;
//         } else if (rawDistance2 <= 1300) {
//             R2 = 8.524848485;
//         } else if (rawDistance2 <= 1400) {
//             R2 = 3.491313131;
//         } else if (rawDistance2 <= 1500) {
//             R2 = 10.03393939;
//         } else {
//             R2 = 10.03393939;
//         }
//         Serial.print("Selected R2: ");
//         Serial.println(R2);
//     } else {
//         rawTime2 = -1;   // Invalid time
//         rawDistance2 = -1; // Invalid distance
//         distance2 = -1; // Invalid calibrated distance
//     }

//     // Prediction
//     float y_pred = y_k;         // Predicted state
//     float P_pred = P_k + Q;     // Predicted error covariance

//     // Correction 1 (Sensor 1)
//     if (distance1 > 0) { // Valid reading from Sensor 1
//         K = P_pred / (P_pred + R1);                  // Kalman gain
//         y1_k = y_pred + K * (distance1 - y_pred);    // Updated estimate
//         P1_k = (1 - K) * P_pred;                     // Updated error covariance
//     } else {
//         y1_k = y_pred; // No update
//         P1_k = P_pred;
//     }

//     // Correction 2 (Sensor 2)
//     if (distance2 > 0) { // Valid reading from Sensor 2
//         K = P1_k / (P1_k + R2);                      // Kalman gain
//         y_k = y1_k + K * (distance2 - y1_k);         // Final updated estimate
//         P_k = (1 - K) * P1_k;                        // Final error covariance
//     } else {
//         y_k = y1_k; // No update
//         P_k = P1_k;
//     }



//     // Print final results on the same line
//     Serial.print("Raw Time 1: "); Serial.print(rawTime1); Serial.print(" µs, ");
//     Serial.print("Raw Distance 1: "); Serial.print(rawDistance1); Serial.print(" mm, ");
//     Serial.print("Raw Time 2: "); Serial.print(rawTime2); Serial.print(" µs, ");
//     Serial.print("Raw Distance 2: "); Serial.print(rawDistance2); Serial.print(" mm, ");
//     Serial.print("Sensor 1 Calibrated Distance: "); Serial.print(distance1); Serial.print(" cm, ");
//     Serial.print("Sensor 2 Calibrated Distance: "); Serial.print(distance2); Serial.print(" cm, ");
//     Serial.print("Fused Distance (Kalman Filter): "); Serial.println(y_k);

//     // Stopping criteria: Check if differences are below thresholds
//     if (abs(P_k - P_prev) < thresholdPk && abs(y_k - y_prev) < thresholdYk) {
//         toc = millis(); // Stop timer
//         unsigned long elapsedTime = toc - tic;

//         Serial.println("Convergence Achieved!");
//         Serial.print("Elapsed Time to Converge: ");
//         Serial.print(elapsedTime);
//         Serial.println(" ms");

//         digitalWrite(redLed, LOW);
//         digitalWrite(greenLed, HIGH);
//         isRunning = false; // Stop the loop
//     }

//     // Update previous values
//     P_prev = P_k;
//     y_prev = y_k;

//     delay(100); // Adjust sampling time
// }
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#define trigPin1 13 // Trigger pin for Sensor 1
#define echoPin1 12 // Echo pin for Sensor 1
#define trigPin2 11 // Trigger pin for Sensor 2
#define echoPin2 10 // Echo pin for Sensor 2
#define redLed 9    // Red LED pin
#define greenLed 8  // Green LED pin

// Calibration parameters
//sensor 1 and sensor 5
const float m1 = 0.017501, c1 = -1.467; // Sensor 1 calibration
const float m2 = 0.017628, c2 = -1.5581;  // Sensor 2 calibration


// Kalman filter parameters
float y_k;             // Estimated state (distance in cm)
float P_k = 1;         // Error covariance
float R1 = 1;          // Measurement noise covariance for Sensor 1
float R2 =1;           // Measurement noise covariance for Sensor 2
float K = 0;           // Kalman gain
float Q = 0.1;           // Process noise covariance
float y1_k;            // Corrected state after Sensor 1
float z1_k = 0, z2_k = 0; // Measurements from sensors
float P1_k = 1;        // Intermediate error covariance
float y_prev = 0;      // Previous calibrated distance
float P_prev = 1;      // Previous error covariance

// Stopping criteria
const float thresholdPk = 0.05;  // Threshold for P_k difference
const float thresholdYk = 0.05;   // Threshold for calibrated distance difference
bool isRunning = true;

// Timer variables
unsigned long tic = 0, toc = 0;

void setup() {
    Serial.begin(9600);
    pinMode(trigPin1, OUTPUT);
    pinMode(echoPin1, INPUT);
    pinMode(trigPin2, OUTPUT);
    pinMode(echoPin2, INPUT);
    pinMode(redLed, OUTPUT);
    pinMode(greenLed, OUTPUT);
    digitalWrite(redLed, HIGH);
    digitalWrite(greenLed, LOW);

    tic = millis(); // Start timer
    Serial.println("Kalman Filtering Started...");

    // Measure initial values for Sensor 1
    float rawTime1, rawDistance1;
    digitalWrite(trigPin1, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin1, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin1, LOW);
    rawTime1 = pulseIn(echoPin1, HIGH, 30000); // Measure raw time in microseconds
    if (rawTime1 > 0) {
        rawDistance1 = 0.343 * rawTime1 / 2; // Convert raw time to raw distance in mm
        //y_k = m1 * rawTime1 + c1;            // Convert raw time to calibrated distance in cm
        y_k = rawDistance1/10;   
        Serial.print("Initial Raw Time Sensor 1: ");
        Serial.print(rawTime1);
        Serial.println(" µs");
        Serial.print("Initial Calibrated Distance Sensor 1: ");
        Serial.print(y_k);
        Serial.println(" cm");
    } else {
        Serial.println("No valid echo received from Sensor 1 during setup.");
    }

    // Measure initial values for Sensor 2
    float rawTime2, rawDistance2;
    digitalWrite(trigPin2, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin2, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin2, LOW);
    rawTime2 = pulseIn(echoPin2, HIGH, 30000); // Measure raw time in microseconds
    if (rawTime2 > 0) {
        rawDistance2 = 0.343 * rawTime2 / 2; // Convert raw time to raw distance in mm
        // y1_k = m2 * rawTime2 + c2;           // Convert raw time to calibrated distance in cm
        y1_k = rawDistance2/10;
        Serial.print("Initial Raw Time Sensor 2: ");
        Serial.print(rawTime2);
        Serial.println(" µs");
        Serial.print("Initial Calibrated Distance Sensor 2: ");
        Serial.print(y1_k);
        Serial.println(" cm");
    } else {
        Serial.println("No valid echo received from Sensor 2 during setup.");
    }
}

void loop() {
    if (!isRunning) return;

    float time1, time2, distance1, distance2;
    float rawTime1, rawTime2, rawDistance1, rawDistance2;

    // Sensor 1 measurement
    digitalWrite(trigPin1, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin1, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin1, LOW);
    rawTime1 = pulseIn(echoPin1, HIGH, 15000); // Measure raw time in microseconds
    if (rawTime1 > 0) {
        rawDistance1 = 0.343 * rawTime1 / 2;   // Convert raw time to raw distance
        z1_k = rawTime1;                       // Raw time as measurement
        distance1 = m1 * z1_k + c1;            // Calibrated distance

        // Update R1 based on distance range
        if (rawDistance1 <= 200) {
            R1 = 103.5349495;
        } else if (rawDistance1 <= 300) {
            R1 = 5.896565657;
        } else if (rawDistance1 <= 400) {
            R1 = 8.456969697;
        } else if (rawDistance1 <= 500) {
            R1 = 12.54333333;
        } else if (rawDistance1 <= 600) {
            R1 = 11.95919192;
        } else if (rawDistance1 <= 700) {
            R1 = 1.545353535;
        } else if (rawDistance1 <= 800) {
            R1 = 8.892525253;
        } else if (rawDistance1 <= 900) {
            R1 = 15.05969697;
        } else if (rawDistance1 <= 1000) {
            R1 = 9.323131313;
        } else if (rawDistance1 <= 1100) {
            R1 = 10.00111111;
        } else if (rawDistance1 <= 1200) {
            R1 = 6.714646465;
        } else if (rawDistance1 <= 1300) {
            R1 = 12.51262626;
        } else if (rawDistance1 <= 1400) {
            R1 = 3.80969697;
        } else if (rawDistance1 <= 1500) {
            R1 = 12.37373737;
        } else {
            R1 = 12.37373737;
        }
        Serial.print("Selected R1: ");
        Serial.println(R1);
    } else {
        rawTime1 = -1;   // Invalid time
        rawDistance1 = -1; // Invalid distance
        distance1 = -1; // Invalid calibrated distance
    }

    // Sensor 2 measurement
    digitalWrite(trigPin2, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin2, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin2, LOW);
    rawTime2 = pulseIn(echoPin2, HIGH, 15000); // Measure raw time in microseconds
    if (rawTime2 > 0) {
        rawDistance2 = 0.343 * rawTime2 / 2; // Convert raw time to raw distance
        z2_k = rawTime2; // Raw time as measurement
        distance2 = m2 * z2_k + c2; // Calibrated distance

        // Update R2 based on distance range
        if (rawDistance2 <= 200) {
            R2 = 172.353535353535;
        } else if (rawDistance2 <= 300) {
            R2 = 150.285252525253;
        } else if (rawDistance2 <= 400) {
            R2 = 9.82383838383838;
        } else if (rawDistance2 <= 500) {
            R2 = 5.54;
        } else if (rawDistance2 <= 600) {
            R2 = 76.6;
        } else if (rawDistance2 <= 700) {
            R2 = 2.5;
        } else if (rawDistance2 <= 800) {
            R2 = 13.71;
        } else if (rawDistance2 <= 900) {
            R2 = 4.68;
        } else if (rawDistance2 <= 1000) {
            R2 = 129.65;
        } else if (rawDistance2 <= 1100) {
            R2 = 101.35;
        } else if (rawDistance2 <= 1200) {
            R2 = 13.97;
        } else if (rawDistance2 <= 1300) {
            R2 = 93.75;
        } else if (rawDistance2 <= 1400) {
            R2 = 4.35;
        } else if (rawDistance2 <= 1500) {
            R2 = 12.52;
        } else {
            R2 = 12.52;
        }
        Serial.print("Selected R2: ");
        Serial.println(R2);
    } else {
        rawTime2 = -1;   // Invalid time
        rawDistance2 = -1; // Invalid distance
        distance2 = -1; // Invalid calibrated distance
    }

    // Prediction
    float y_pred = y_k;         // Predicted state
    float P_pred = P_k + Q;     // Predicted error covariance

    // Correction 1 (Sensor 1)
    if (distance1 > 0) { // Valid reading from Sensor 1
        K = P_pred / (P_pred + R1);                  // Kalman gain
        y1_k = y_pred + K * (distance1 - y_pred);    // Updated estimate
        P1_k = (1 - K) * P_pred;                     // Updated error covariance
    } else {
        y1_k = y_pred; // No update
        P1_k = P_pred;
    }

    // Correction 2 (Sensor 2)
    if (distance2 > 0) { // Valid reading from Sensor 2
        K = P1_k / (P1_k + R2);                      // Kalman gain
        y_k = y1_k + K * (distance2 - y1_k);         // Final updated estimate
        P_k = (1 - K) * P1_k;                        // Final error covariance
    } else {
        y_k = y1_k; // No update
        P_k = P1_k;
    }



    // Print final results on the same line
    Serial.print("Raw Time 1: "); Serial.print(rawTime1); Serial.print(" µs, ");
    Serial.print("Raw Distance 1: "); Serial.print(rawDistance1); Serial.print(" mm, ");
    Serial.print("Raw Time 2: "); Serial.print(rawTime2); Serial.print(" µs, ");
    Serial.print("Raw Distance 2: "); Serial.print(rawDistance2); Serial.print(" mm, ");
    Serial.print("Sensor 1 Calibrated Distance: "); Serial.print(distance1); Serial.print(" cm, ");
    Serial.print("Sensor 2 Calibrated Distance: "); Serial.print(distance2); Serial.print(" cm, ");
    Serial.print("Filtered Distance: "); Serial.println(y_k);

    // Stopping criteria: Check if differences are below thresholds
    if (abs(P_k - P_prev) < thresholdPk && abs(y_k - y_prev) < thresholdYk) {
        toc = millis(); // Stop timer
        unsigned long elapsedTime = toc - tic;

        Serial.println("Convergence Achieved!");
        Serial.print("Elapsed Time to Converge: ");
        Serial.print(elapsedTime);
        Serial.println(" ms");

        digitalWrite(redLed, LOW);
        digitalWrite(greenLed, HIGH);
        isRunning = false; // Stop the loop
    }

    // Update previous values
    P_prev = P_k;
    y_prev = y_k;

    delay(100); // Adjust sampling time
}
