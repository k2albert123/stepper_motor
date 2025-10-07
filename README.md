# Stepper Motor Control with Arduino

This project demonstrates how to control a 28BYJ-48 stepper motor using an Arduino board via serial commands.

## Hardware Requirements

- Arduino board (Uno, Mega, or compatible)
- 28BYJ-48 stepper motor
- ULN2003 driver board
- USB cable for Arduino connection
- Jumper wires

## Wiring Connections

Connect the ULN2003 driver board to the Arduino as follows:
- **IN1** → Arduino Pin 8
- **IN2** → Arduino Pin 9
- **IN3** → Arduino Pin 10
- **IN4** → Arduino Pin 11
- **VCC** → 5V (from Arduino or external power supply)
- **GND** → GND

## Code Explanation

### Libraries and Constants

```cpp
#include <Stepper.h>
const int stepsPerRevolution = 2048;
```
- The `Stepper.h` library is included to control the stepper motor
- `stepsPerRevolution = 2048` defines the number of steps for a full 360° rotation of the 28BYJ-48 motor

### Motor Initialization

```cpp
Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11);
```
- Creates a `Stepper` object with pin order: IN1(8), IN3(10), IN2(9), IN4(11)
- The pin order is critical for proper motor operation

### Global Variables

```cpp
String inputString = "";
boolean stringComplete = false;
```
- `inputString` stores incoming serial data
- `stringComplete` flag indicates when a complete command is received

### setup() Function

```cpp
void setup() {
  Serial.begin(9600);
  myStepper.setSpeed(10);
  Serial.println("Enter command (example: rotate 180 or rotate -270):");
}
```
- Initializes serial communication at 9600 baud rate
- Sets motor speed to 10 RPM (adjustable based on your needs)
- Prints usage instructions to the serial monitor

### loop() Function

```cpp
void loop() {
  if (stringComplete) {
    inputString.trim();
    
    if (inputString.startsWith("rotate")) {
      int spaceIndex = inputString.indexOf(' ');
      if (spaceIndex > 0) {
        int angle = inputString.substring(spaceIndex + 1).toInt();
        long steps = (long)(angle * (stepsPerRevolution / 360.0));
        myStepper.step(steps);
      }
    }
    inputString = "";
    stringComplete = false;
  }
}
```
- Waits for complete commands from serial input
- Parses "rotate" commands followed by an angle value
- Converts degrees to motor steps using the formula: `steps = angle × (2048 / 360)`
- Executes the rotation with `myStepper.step(steps)`
- Positive angles rotate clockwise, negative angles rotate counterclockwise
- Clears the input buffer after processing

### serialEvent() Function

```cpp
void serialEvent() {
  while (Serial.available()) {
    char inChar = (char)Serial.read();
    inputString += inChar;
    if (inChar == '\n') {
      stringComplete = true;
    }
  }
}
```
- Automatically called when serial data is available
- Reads incoming characters one by one
- Builds the complete command string
- Sets `stringComplete` flag when newline character is detected

## How to Run in Arduino IDE

### Step 1: Install Arduino IDE
1. Download Arduino IDE from [https://www.arduino.cc/en/software](https://www.arduino.cc/en/software)
2. Install the IDE on your computer

### Step 2: Install Stepper Library
The Stepper library is built into Arduino IDE, so no additional installation is needed.

### Step 3: Connect the Hardware
1. Connect your Arduino board to your computer via USB
2. Wire the motor driver board according to the wiring diagram above
3. Ensure the motor is properly connected to the ULN2003 driver board

### Step 4: Open the Code
1. Launch Arduino IDE
2. Open the `stepper.ino` file:
   - Click **File** → **Open**
   - Navigate to the project folder
   - Select `stepper.ino`

### Step 5: Configure Board and Port
1. Select your Arduino board:
   - Click **Tools** → **Board** → Select your board (e.g., "Arduino Uno")
2. Select the correct COM port:
   - Click **Tools** → **Port** → Select the port with your Arduino

### Step 6: Upload the Code
1. Click the **Upload** button (right arrow icon) in the toolbar
2. Wait for the compilation and upload to complete
3. You should see "Done uploading" in the status bar

### Step 7: Open Serial Monitor
1. Click **Tools** → **Serial Monitor** (or press Ctrl+Shift+M)
2. Set the baud rate to **9600** in the bottom-right dropdown
3. Set line ending to **Newline** or **Both NL & CR**

### Step 8: Send Commands
In the Serial Monitor, type commands and press Enter:

**Example Commands:**
- `rotate 180` - Rotates motor 180 degrees clockwise
- `rotate 90` - Rotates motor 90 degrees clockwise
- `rotate -90` - Rotates motor 90 degrees counterclockwise
- `rotate 360` - Completes one full clockwise rotation
- `rotate -270` - Rotates 270 degrees counterclockwise

## Troubleshooting

**Motor doesn't move:**
- Check all wiring connections
- Verify power supply to the driver board
- Ensure correct COM port is selected
- Check if the motor is getting sufficient power (try external 5V supply)

**Motor moves erratically:**
- Try lowering the speed with `myStepper.setSpeed()` (lower RPM value)
- Check for loose wire connections
- Verify pin order in the Stepper initialization

**Serial commands not working:**
- Ensure baud rate is set to 9600 in Serial Monitor
- Check that line ending is set to "Newline"
- Verify the command format matches: `rotate <angle>`

## Customization

**Adjust Motor Speed:**
Change the value in `setup()`:
```cpp
myStepper.setSpeed(15);  // Increase for faster rotation (max ~15 RPM for 28BYJ-48)
```

**Change Pin Connections:**
Modify the Stepper initialization:
```cpp
Stepper myStepper(stepsPerRevolution, pin1, pin3, pin2, pin4);
```

**Different Stepper Motor:**
Update `stepsPerRevolution` based on your motor's specifications.

## License

This project is open source and available for educational purposes.