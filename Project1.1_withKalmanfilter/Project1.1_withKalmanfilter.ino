



// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// #define trigPin 13 // Trig connected to Arduino pin 13
// #define echoPin 12 // Echo connected to pin 12
// #define redLed 9   // Red LED connected to pin 9
// #define greenLed 8 // Green LED connected to pin 8

// // Calibration parameters (determined experimentally)
// const float m = 0.0175;  // Slope (in cm/µs)
// const float c = -1.4639; // Intercept (in cm)

// // Kalman filter parameters
// float t_k;                // Estimated time (initialized in setup)
// float t_measured = 0;     // Measured time from sensor 
// float P_k = 1;            // Error covariance
// const float Q = 0;        // Process noise covariance
// float R;             // Measurement noise covariance (variable)
// float K_k = 0;            // Kalman gain
// const float A = 1;        // State transition matrix
// const float H = 1;        // Observation matrix

// // Stopping criteria
// const float threshold1 = 0.1; // Threshold for P_k difference
// const float threshold2 = 0.1; // Threshold for calibrated distance difference
// bool isRunning = true;         // Flag to check if the program is still running

// // Timer variables
// unsigned long tic = 0; // Start time
// unsigned long toc = 0; // Stop time

// // Variables for differences
// float prevCalibratedDistance = 0; // Previous calibrated distance
// float calibratedDistance = 0;     // Current calibrated distance
// float prevP_k = 1;                // Previous error covariance
// float distanceDifference = 0;     // Difference between consecutive distances
// float PkDifference = 0;           // Difference in error covariance
// float prevFilteredTime = 0;       // Previous filtered time
// float filteredTime = 0;           // Current filtered time

// void setup() {
//     Serial.begin(9600);            // Initialize serial communication at 9600 bps
//     pinMode(trigPin, OUTPUT);      // Set trigPin as an output
//     pinMode(echoPin, INPUT);       // Set echoPin as an input
//     pinMode(redLed, OUTPUT);       // Set red LED pin as output
//     pinMode(greenLed, OUTPUT);     // Set green LED pin as output
//     digitalWrite(redLed, LOW);     // Ensure LEDs are off initially
//     digitalWrite(greenLed, LOW);

//     // Turn on the red LED to indicate that the loop is running
//     digitalWrite(redLed, HIGH);

//     // Send ultrasonic pulse
//     digitalWrite(trigPin, LOW);
//     delayMicroseconds(2);
//     digitalWrite(trigPin, HIGH);
//     delayMicroseconds(10);
//     digitalWrite(trigPin, LOW);

//     // Measure the pulse duration
//     float rawTime = pulseIn(echoPin, HIGH, 20000); // Measure time in microseconds

//     if (rawTime > 0) {
//         // Calculate initial distance in mm and initialize t_k
//         float dist_initial = 0.343 * rawTime / 2; // Raw distance in mm
//         t_k = rawTime; // Initialize t_k with the measured time

//         Serial.print("Initial Raw Time: ");
//         Serial.print(rawTime);
//         Serial.println(" µs");

//         Serial.print("Initial Distance: ");
//         Serial.print(dist_initial);
//         Serial.println(" mm");
//     } else {
//         Serial.println("No valid echo received during setup.");
//     }

//     // Start timer
//     tic = millis();
//     Serial.println("Kalman Filtering Started...");
// }

// void loop() {
//     if (!isRunning) {
//         // Stop execution after convergence
//         return;
//     }

//     float rawDistance;

//     // Send ultrasonic pulse
//     digitalWrite(trigPin, LOW);
//     delayMicroseconds(2);
//     digitalWrite(trigPin, HIGH);
//     delayMicroseconds(10);
//     digitalWrite(trigPin, LOW);

//     // Measure the pulse duration
//     float rawTime = pulseIn(echoPin, HIGH, 20000); // Measure time in microseconds

//     if (rawTime > 0) {
//         t_measured = rawTime; // Directly use raw time in microseconds

//         // Calculate raw distance in mm
//         rawDistance = 0.343 * t_measured / 2;

//         // Update R based on distance range
//         if (rawDistance <= 210) {
//             R = 103.5349495;
//         } else if (rawDistance <= 300) {
//             R = 5.896565657;
//         } else if (rawDistance <= 400) {
//             R = 8.456969697;
//         } else if (rawDistance <= 500) {
//             R = 12.54333333;
//         } else if (rawDistance <= 600) {
//             R = 11.95919192;
//         } else if (rawDistance <= 700) {
//             R = 1.545353535;
//         } else if (rawDistance <= 800) {
//             R = 8.892525253;
//         } else if (rawDistance <= 900) {
//             R = 15.05969697;
//         } else if (rawDistance <= 1000) {
//             R = 9.323131313;
//         } else if (rawDistance <= 1100) {
//             R = 10.00111111;
//         } else if (rawDistance <= 1200) {
//             R = 6.714646465;
//         } else if (rawDistance <= 1300) {
//             R = 12.51262626;
//         } else if (rawDistance <= 1400) {
//             R = 3.80969697;
//         } else if (rawDistance <= 1500) {
//             R = 12.37373737;
//         } else {
//             R = 12.37373737;
//         }

//         // Kalman filter implementation
//         // 1. Prediction step
//         float t_pred = A * t_k;          // Predict the next time
//         float P_pred = A * P_k * A + Q;  // Predict the next error covariance

//         // 2. Correction step
//         K_k = P_pred * H / (H * P_pred * H + R);            // Calculate Kalman gain
//         t_k = t_pred + K_k * (t_measured - H * t_pred);     // Update estimate with measured time
//         prevP_k = P_k;                                      // Store the previous error covariance
//         P_k = (1 - K_k * H) * P_pred;                      // Update error covariance

//         // Calculate distances
//         prevFilteredTime = filteredTime;                   // Store the previous filtered time
//         filteredTime = t_k;                                // Filtered time (µs)
//         prevCalibratedDistance = calibratedDistance;       // Store the previous distance
//         calibratedDistance = (m * filteredTime + c);       // Current calibrated distance (cm)

//         // Calculate differences
//         distanceDifference = abs(calibratedDistance - prevCalibratedDistance); // Difference in distance
//         PkDifference = abs(P_k - prevP_k);                                      // Difference in error covariance

//         // Debugging: Print results in a single line

//         Serial.print("Raw Time: ");
//         Serial.print(rawTime);
//         Serial.print(" µs, Filtered Time: ");
//         Serial.print(filteredTime);
//         Serial.print(" µs, Raw Distance: ");
//         Serial.print(rawDistance);
//         Serial.print(" mm, Calibrated Distance: ");
//         Serial.print(calibratedDistance);
//         Serial.print(" cm, Distance Difference: ");
//         Serial.print(distanceDifference);
//         Serial.print(" cm, P_k Difference: ");
//         Serial.println(PkDifference);
        

//         // Stopping condition: P_k difference < threshold1 && calibrated distance difference < threshold2
//         if (PkDifference < threshold1 && distanceDifference < threshold2) {
//             toc = millis(); // Record the stop time
//             unsigned long elapsedTime = toc - tic; // Calculate elapsed time
//             Serial.println("Convergence Achieved!");
//             Serial.print("Elapsed Time to Converge: ");
//             Serial.print(elapsedTime);
//             Serial.println(" ms");
//             Serial.println("Stopping Execution...");

//             // Turn off the red LED and turn on the green LED
//             digitalWrite(redLed, LOW);
//             digitalWrite(greenLed, HIGH);

//             isRunning = false; // Stop further execution
//         }
//     } else {
//         Serial.println("No valid echo received.");
//     }

//     delay(100); // Adjust sampling time as needed
// }
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define trigPin 13 // Trig connected to Arduino pin 13
#define echoPin 12 // Echo connected to pin 12
#define redLed 9   // Red LED connected to pin 9
#define greenLed 8 // Green LED connected to pin 8

// Calibration parameters (determined experimentally)
const float m = 0.0175;  // Slope (in cm/µs)
const float c = -1.4639; // Intercept (in cm)

// Kalman filter parameters
float t_k;                // Estimated time (initialized in setup)
float t_measured = 0;     // Measured time from sensor 
float P_k = 1;            // Error covariance
const float Q = 0.1;        // Process noise covariance
float R = 50;             // Measurement noise covariance (variable)
float K_k = 0;            // Kalman gain
const float A = 1;        // State transition matrix
const float H = 1;        // Observation matrix

// Stopping criteria
const float threshold1 = 0.1; // Threshold for P_k difference
const float threshold2 = 0.1; // Threshold for calibrated distance difference
bool isRunning = true;         // Flag to check if the program is still running

// Timer variables
unsigned long tic = 0; // Start time
unsigned long toc = 0; // Stop time

// Variables for differences
float prevCalibratedDistance = 0; // Previous calibrated distance
float calibratedDistance = 0;     // Current calibrated distance
float prevP_k = 1;                // Previous error covariance
float distanceDifference = 0;     // Difference between consecutive distances
float PkDifference = 0;           // Difference in error covariance
float prevFilteredTime = 0;       // Previous filtered time
float filteredTime = 0;           // Current filtered time

void setup() {
    Serial.begin(9600);            // Initialize serial communication at 9600 bps
    pinMode(trigPin, OUTPUT);      // Set trigPin as an output
    pinMode(echoPin, INPUT);       // Set echoPin as an input
    pinMode(redLed, OUTPUT);       // Set red LED pin as output
    pinMode(greenLed, OUTPUT);     // Set green LED pin as output
    digitalWrite(redLed, LOW);     // Ensure LEDs are off initially
    digitalWrite(greenLed, LOW);

    // Turn on the red LED to indicate that the loop is running
    digitalWrite(redLed, HIGH);

    // Send ultrasonic pulse
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // Measure the pulse duration
    float rawTime = pulseIn(echoPin, HIGH, 20000); // Measure time in microseconds

    if (rawTime > 0) {
        // Calculate initial distance in mm and initialize t_k
        float dist_initial = 0.343 * rawTime / 2; // Raw distance in mm
        t_k = rawTime; // Initialize t_k with the measured time

        Serial.print("Initial Raw Time: ");
        Serial.print(rawTime);
        Serial.println(" µs");

        Serial.print("Initial Distance: ");
        Serial.print(dist_initial);
        Serial.println(" mm");
    } else {
        Serial.println("No valid echo received during setup.");
    }

    // Start timer
    tic = millis();
    Serial.println("Kalman Filtering Started...");
}

void loop() {
    if (!isRunning) {
        // Stop execution after convergence
        return;
    }

    float rawDistance;

    // Send ultrasonic pulse
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);

    // Measure the pulse duration
    float rawTime = pulseIn(echoPin, HIGH, 20000); // Measure time in microseconds

    if (rawTime > 0) {
        t_measured = rawTime; // Directly use raw time in microseconds

        // Calculate raw distance in mm
        rawDistance = 0.343 * t_measured / 2;

        // Update R based on distance range
        if (rawDistance <= 210) {
            R = 103.5349495;
        } else if (rawDistance <= 300) {
            R = 5.896565657;
        } else if (rawDistance <= 400) {
            R = 8.456969697;
        } else if (rawDistance <= 500) {
            R = 12.54333333;
        } else if (rawDistance <= 600) {
            R = 11.95919192;
        } else if (rawDistance <= 700) {
            R = 1.545353535;
        } else if (rawDistance <= 800) {
            R = 8.892525253;
        } else if (rawDistance <= 900) {
            R = 15.05969697;
        } else if (rawDistance <= 1000) {
            R = 9.323131313;
        } else if (rawDistance <= 1100) {
            R = 10.00111111;
        } else if (rawDistance <= 1200) {
            R = 6.714646465;
        } else if (rawDistance <= 1300) {
            R = 12.51262626;
        } else if (rawDistance <= 1400) {
            R = 3.80969697;
        } else if (rawDistance <= 1500) {
            R = 12.37373737;
        } else {
            R = 12.37373737;
        }

        // Print selected R value
        Serial.print("Selected Measurement Noise Covariance (R): ");
        Serial.println(R);

        // Kalman filter implementation
        // 1. Prediction step
        float t_pred = A * t_k;          // Predict the next time
        float P_pred = A * P_k * A + Q;  // Predict the next error covariance

        // 2. Correction step
        K_k = P_pred * H / (H * P_pred * H + R);            // Calculate Kalman gain
        t_k = t_pred + K_k * (t_measured - H * t_pred);     // Update estimate with measured time
        prevP_k = P_k;                                      // Store the previous error covariance
        P_k = (1 - K_k * H) * P_pred;                      // Update error covariance

        // Calculate distances
        prevFilteredTime = filteredTime;                   // Store the previous filtered time
        filteredTime = t_k;                                // Filtered time (µs)
        prevCalibratedDistance = calibratedDistance;       // Store the previous distance
        calibratedDistance = (m * filteredTime + c);       // Current calibrated distance (cm)

        // Calculate differences
        distanceDifference = abs(calibratedDistance - prevCalibratedDistance); // Difference in distance
        PkDifference = abs(P_k - prevP_k);                                      // Difference in error covariance

        // Debugging: Print results in a single line
        Serial.print("Raw Time: ");
        Serial.print(rawTime);
        Serial.print(" µs, Filtered Time: ");
        Serial.print(filteredTime);
        Serial.print(" µs, Raw Distance: ");
        Serial.print(rawDistance);
        Serial.print(" mm, Calibrated Distance: ");
        Serial.print(calibratedDistance);
        Serial.print(" cm, Distance Difference: ");
        Serial.print(distanceDifference);
        Serial.print(" cm, P_k Difference: ");
        Serial.println(PkDifference);

        // Stopping condition: P_k difference < threshold1 && calibrated distance difference < threshold2
        if (PkDifference < threshold1 && distanceDifference < threshold2) {
            toc = millis(); // Record the stop time
            unsigned long elapsedTime = toc - tic; // Calculate elapsed time
            Serial.println("Convergence Achieved!");
            Serial.print("Elapsed Time to Converge: ");
            Serial.print(elapsedTime);
            Serial.println(" ms");
            Serial.println("Stopping Execution...");

            // Turn off the red LED and turn on the green LED
            digitalWrite(redLed, LOW);
            digitalWrite(greenLed, HIGH);

            isRunning = false; // Stop further execution
        }
    } else {
        Serial.println("No valid echo received.");
    }

    delay(100); // Adjust sampling time as needed
}
