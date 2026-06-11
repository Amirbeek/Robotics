#include <Arduino.h>

#define IR_USE_AVR_TIMER1
#include <IRremote.hpp>

#include <AFMotor.h>

#define IR_RECEIVE_PIN A5
#define trigPin A3
#define echoPin A4

AF_DCMotor motor1(1);
AF_DCMotor motor2(2);
AF_DCMotor motor3(3);
AF_DCMotor motor4(4);

int speedValue = 100;
String receivingString = "";

void receive_UI_DATA();

void apply_speed() {
  motor1.setSpeed(speedValue);
  motor2.setSpeed(speedValue);
  motor3.setSpeed(speedValue);
  motor4.setSpeed(speedValue);
}

void increase_speed() {
  speedValue += 20;
  if (speedValue > 255) speedValue = 255;

  apply_speed();

  Serial.print("Speed: ");
  Serial.println(speedValue);
}

void decrease_speed() {
  speedValue -= 20;
  if (speedValue < 0) speedValue = 0;

  apply_speed();

  Serial.print("Speed: ");
  Serial.println(speedValue);
}

void move_forward() {
  Serial.println("FORWARD");

  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

void move_backward() {
  Serial.println("BACKWARD");

  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}

void turn_left() {
  Serial.println("LEFT");

  motor1.run(BACKWARD);
  motor2.run(BACKWARD);
  motor3.run(FORWARD);
  motor4.run(FORWARD);
}

void turn_right() {
  Serial.println("RIGHT");

  motor1.run(FORWARD);
  motor2.run(FORWARD);
  motor3.run(BACKWARD);
  motor4.run(BACKWARD);
}

void stop_motors() {
  Serial.println("STOP");

  motor1.run(RELEASE);
  motor2.run(RELEASE);
  motor3.run(RELEASE);
  motor4.run(RELEASE);
}

float read_distance() {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  float distance = (duration * 0.0343) / 2;

  return distance;
}

void detectObstacle() {

  float distance = read_distance();

  Serial.print("Distance: ");
  Serial.println(distance);

  if (distance > 0 && distance < 10) {
    stop_motors();
  }
}

void setup() {

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.begin(115200);
  Serial.println("System Starting...");

  apply_speed();

  Serial.println("Testing Motors...");

  move_forward();
  delay(1500);
  stop_motors();

  Serial.println("Motor Test Completed");

  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);

  Serial.println("IR Receiver Ready");
}

void loop() {

  // detectObstacle();
  receive_UI_DATA();

  if (IrReceiver.decode()) {

    uint8_t command = IrReceiver.decodedIRData.command;

    Serial.print("Command: 0x");
    Serial.println(command, HEX);

    switch (command) {

      case 0x18:
        move_forward();
        break;

      case 0x52:
        move_backward();
        break;

      case 0x08:
        turn_left();
        break;

      case 0x5A:
        turn_right();
        break;

      case 0x1C:
        stop_motors();
        break;

      case 0x15:
        increase_speed();
        break;

      case 0x07:
        decrease_speed();
        break;

    }

    IrReceiver.resume();
  }

  delay(20);
}

void receive_UI_DATA(){
  if (Serial.available() > 0) {
    char rbyte = Serial.read();

    if (rbyte == '\n') {
      Serial.print("Received: ");
      Serial.println(receivingString);
      // Logic control Car from UI data

      if (receivingString == "F") {
        move_forward();
      } else if (receivingString == "B") {
        move_backward();
      } else if (receivingString == "L") {
        turn_left();
      } else if (receivingString == "R") {
        turn_right();
      } else if (receivingString == "S") {
        stop_motors();
      }

      receivingString = "";
    } 
    else {
      receivingString += rbyte;
    }
  }
}