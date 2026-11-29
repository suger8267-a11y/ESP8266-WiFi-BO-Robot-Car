
#include <AFMotor.h>
#include <SoftwareSerial.h>

SoftwareSerial espSerial(2, 10);

AF_DCMotor motor1(1);  // Front right
AF_DCMotor motor2(2);  // Front left
AF_DCMotor motor3(3);  // Rear left
AF_DCMotor motor4(4);  // Rear right

void stopCar() {
  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}

void setup() {
  espSerial.begin(9600);

  motor1.setSpeed(150);
  motor2.setSpeed(150);
  motor3.setSpeed(150);
  motor4.setSpeed(150);

  stopCar();
}

void loop() {
  if (espSerial.available()) {
    char command = espSerial.read();

    switch (command) {
      case 'F':
        motor1.run(FORWARD);
        motor2.run(FORWARD);
        motor3.run(FORWARD);
        motor4.run(FORWARD);
        break;

      case 'B':
        motor1.run(BACKWARD);
        motor2.run(BACKWARD);
        motor3.run(BACKWARD);
        motor4.run(BACKWARD);
        break;

      case 'L':
        motor1.run(BACKWARD);
        motor2.run(FORWARD);
        motor3.run(FORWARD);
        motor4.run(BACKWARD);
        break;

      case 'R':
        motor1.run(FORWARD);
        motor2.run(BACKWARD);
        motor3.run(BACKWARD);
        motor4.run(FORWARD);
        break;

      case 'S':
        stopCar();
        break;
    }
  }
}
