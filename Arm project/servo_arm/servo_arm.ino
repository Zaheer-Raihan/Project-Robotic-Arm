#include <ESP32Servo.h>

Servo myServo;

int servoPin = 13;
int currentAngle = 0;   // keep track of current position

void setup() {
  Serial.begin(115200);
  myServo.attach(servoPin, 500, 2400);
  myServo.write(currentAngle);  // start at 0
  Serial.println("Type angle (0-180):");
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');  // read until Enter
    input.trim();  // remove spaces/newlines
    int targetAngle = input.toInt();  // convert string to int

    if (targetAngle >= 0 && targetAngle <= 180) {
      Serial.print("Moving smoothly to: ");
      Serial.print(targetAngle);
      Serial.println("°");

      // Move gradually to the target
      if (targetAngle > currentAngle) {
        for (int pos = currentAngle; pos <= targetAngle; pos++) {
          myServo.write(pos);
          delay(15);  // adjust for speed (bigger = slower)
        }
      } else {
        for (int pos = currentAngle; pos >= targetAngle; pos--) {
          myServo.write(pos);
          delay(15);
        }
      }
      currentAngle = targetAngle;  // update current position
    } else {
      Serial.println("Invalid input! Enter 0-180.");
    }
  }
}
