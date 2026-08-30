#include <Servo.h>

// Servo objects
Servo baseServo;
Servo shoulderServo;
Servo elbowServo;
Servo gripperServo;

// Servo positions for picking and placing blocks
int placeBasePosition[] = {105, 70, 30};  // Base servo positions for placing blocks
int pickBasePosition = 177;             // Base servo position for picking blocks
int pickShoulderPosition = 40;          // Shoulder position for picking
int pickElbowPosition = 150;            // Elbow position for picking
int liftShoulderPosition = 100;         // Shoulder position for lifting
int liftElbowPosition = 60;            // Elbow position for lifting

// Gripper positions
int gripperOpen = 130;
int gripperClose = 80;

// Speed control for servo movements
int movementDelay = 15;  // Smaller value means slower movement

void setup() {
  Serial.begin(9600);

  // Attach servos
  baseServo.attach(9);
  shoulderServo.attach(5);
  elbowServo.attach(6);
  gripperServo.attach(10);

  // Initialize servos to default positions
  baseServo.write(180);
  shoulderServo.write(80);
  elbowServo.write(60);
  gripperServo.write(gripperOpen);

  Serial.println("Enter block number to pick and place (1, 2, or 3):");
}

void loop() {
  if (Serial.available()) {
    int block = Serial.parseInt();  // Read input as integer

    if (block >= 1 && block <= 3) {
      pickAndPlace(block);  // Execute pick and place
      Serial.println("Operation completed.");
    } else {
      Serial.println("Invalid block number. Please enter 1, 2, or 3.");
    }
  }
}

void pickAndPlace(int block) {
  // Move above pick position
  //moveServo(baseServo, pickBasePosition);
 // moveServo(shoulderServo, liftShoulderPosition);
 // moveServo(elbowServo, liftElbowPosition);

  // Move down to pick position
  moveServo(elbowServo, pickElbowPosition);
  moveServo(shoulderServo, pickShoulderPosition);
  
  // Close gripper to pick block
  gripperServo.write(gripperClose);
  delay(500);

  // Lift block
  moveServo(shoulderServo, liftShoulderPosition);
  moveServo(elbowServo, liftElbowPosition);

  // Rotate to place position
  moveServo(baseServo, placeBasePosition[block - 1]);

  // Move down to place position
  //moveServo(shoulderServo, pickShoulderPosition);
  //moveServo(elbowServo, pickElbowPosition);

  // Open gripper to release block
  gripperServo.write(gripperOpen);
  delay(500);

  // Lift back up
  moveServo(shoulderServo, liftShoulderPosition);
  moveServo(elbowServo, liftElbowPosition);

  // Return to pick position (160 degrees)
  moveServo(baseServo, pickBasePosition);
  moveServo(shoulderServo, 80);
  moveServo(elbowServo, 90);
}

void moveServo(Servo &servo, int targetPosition) {
  int currentPosition = servo.read();
  if (currentPosition < targetPosition) {
    for (int pos = currentPosition; pos <= targetPosition; pos++) {
      servo.write(pos);
      delay(movementDelay);
    }
  } else {
    for (int pos = currentPosition; pos >= targetPosition; pos--) {
      servo.write(pos);
      delay(movementDelay);
    }
  }
}
