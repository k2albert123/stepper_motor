#include <Stepper.h>

const int stepsPerRevolution = 2048;  // 28BYJ-48 full rotation steps
Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11); 
// Pins connected to IN1, IN3, IN2, IN4 (order matters)

String inputString = "";
boolean stringComplete = false;

void setup() {
  Serial.begin(9600);
  myStepper.setSpeed(10);  // RPM speed (adjust as needed)
  Serial.println("Enter command (example: rotate 180 or rotate -270):");
}

void loop() {
  if (stringComplete) {
    inputString.trim();  // Remove whitespace

    if (inputString.startsWith("rotate")) {
      int spaceIndex = inputString.indexOf(' ');
      if (spaceIndex > 0) {
        int angle = inputString.substring(spaceIndex + 1).toInt();
        Serial.print("Rotating ");
        Serial.print(angle);
        Serial.println(" degrees...");

        // Convert degrees to steps
        long steps = (long)(angle * (stepsPerRevolution / 360.0));
        
        // Rotate motor
        myStepper.step(steps);

        Serial.println("Rotation complete.");
      }
    } else {
      Serial.println("Invalid command. Use: rotate <angle>");
    }

    // Clear input buffer
    inputString = "";
    stringComplete = false;
  }
}

// Serial event handler
void serialEvent() {
  while (Serial.available()) {
    char inChar = (char)Serial.read();
    inputString += inChar;
    if (inChar == '\n') {
      stringComplete = true;
    }
  }
}
