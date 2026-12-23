#define enA 10      // Motor 1 speed control (L298)
#define in1 9       // Motor 1 direction control (L298)
#define in2 8       // Motor 1 direction control (L298)
#define in3 7       // Motor 2 direction control (L298)
#define in4 6       // Motor 2 direction control (L298)
#define enB 5       // Motor 2 speed control (L298)

#define ir_R A3     // Right flame sensor
#define ir_F A1     // Front flame sensor
#define ir_L A2     // Left flame sensor

#define relayPin 13  // Relay control pin
#define servoPin 11  // Servo control pin (using PWM)
#define buzzerPin 4 // Buzzer pin

int Speed = 120;  // Motor Speed (Duty Cycle: 0-255)
int s1, s2, s3;   // Flame sensor readings

void setup() {
  Serial.begin(9600);  // Start serial communication

  // Configure motor control pins
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enB, OUTPUT);

  // Configure flame sensors
  pinMode(ir_R, INPUT);
  pinMode(ir_F, INPUT);
  pinMode(ir_L, INPUT);

  // Configure relay pin
  pinMode(relayPin, OUTPUT);
  digitalWrite(relayPin, HIGH); // Ensure relay is off initially

  // Configure buzzer pin
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW); // Ensure buzzer is off initially

  // Set initial motor speed
  analogWrite(enA, Speed);
  analogWrite(enB, Speed);

  // Configure servo pin as output (for PWM control)
  pinMode(servoPin, OUTPUT);

  Serial.println("Fire Detecting Robot Initialized");
}

void loop() {
  // Read flame sensor values
  s1 = analogRead(ir_R);  // Right flame sensor
  s2 = analogRead(ir_F);  // Front flame sensor
  s3 = analogRead(ir_L);  // Left flame sensor

  // Print sensor readings for debugging
  Serial.print("Right: ");
  Serial.print(s1);
  Serial.print("\tForward: ");
  Serial.print(s2);
  Serial.print("\tLeft: ");
  Serial.println(s3);

  // Check for fire and control motors, relay, and buzzer accordingly
  if (s2 < 350) {  // Fire detected ahead
    Serial.println("Fire detected ahead! Moving forward.");
    digitalWrite(relayPin, LOW);  // Turn on relay
    digitalWrite(buzzerPin, HIGH); // Turn on buzzer
    moveServo();  // Move servo to extinguish the fire
    moveForward();
  } else if (s1 < 250) {  // Fire detected to the right
    Serial.println("Fire detected to the right! Turning right.");
    digitalWrite(relayPin, LOW);  // Turn on relay
    digitalWrite(buzzerPin, HIGH); // Turn on buzzer
    moveServo();  // Move servo to extinguish the fire
    turnRight();
    delay(500);  // Adjust for appropriate turn duration
    moveForward();
  } else if (s3 < 250) {  // Fire detected to the left
    Serial.println("Fire detected to the left! Turning left.");
    digitalWrite(relayPin, LOW);  // Turn on relay
    digitalWrite(buzzerPin, HIGH); // Turn on buzzer
    moveServo();  // Move servo to extinguish the fire
    turnLeft();
    delay(500);  // Adjust for appropriate turn duration
    moveForward();
  } else {
    Serial.println("No fire detected. Stopping motors.");
    digitalWrite(relayPin, HIGH);  // Turn off relay
    digitalWrite(buzzerPin, LOW);  // Turn off buzzer
    stopMotors();
  }

  delay(100);  // Short delay for stability
}

// Move the robot forward
void moveForward() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);  // Both motors move forward
}

// Stop the robot's motors
void stopMotors() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);  // Stop all motors
}

// Turn the robot right
void turnRight() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);  // Motor 1 backward
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);  // Motor 2 forward
}

// Turn the robot left
void turnLeft() {
  digitalWrite(in1, HIGH);  // Motor 1 forward
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);  // Motor 2 backward
  digitalWrite(in4, LOW);
}

// Move the servo to extinguish the fire (using PWM signal)
void moveServo() {
  static int currentAngle = 0;  // Tracks the current angle of the servo
  static bool movingUp = true; // Tracks the direction of movement
  int stepSize = 50;            // Increase step size for faster movement

  if (movingUp) {
    // Increment angle up to 120 degrees
    currentAngle += stepSize;
    if (currentAngle >= 120) {
      currentAngle = 120;      // Limit to 120 degrees
      movingUp = false;        // Change direction
    }
  } else {
    // Decrement angle down to 0 degrees
    currentAngle -= stepSize;
    if (currentAngle <= 0) {
      currentAngle = 0;        // Limit to 0 degrees
      movingUp = true;         // Change direction
    }
  }

  // Map the angle to the PWM value and write it to the servo
  analogWrite(servoPin, map(currentAngle, 0, 180, 0, 255));

  delay(5); // Smaller delay for faster updates
}
