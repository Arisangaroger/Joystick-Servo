#include <Servo.h>

Servo gateServo;

int trigPin = 7;  // ultrasonic trigger
int echoPin = 6;  // ultrasonic echo
long duration;
int distance;

void setup() {
  gateServo.attach(9); // servo controlling the gate
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  Serial.begin(9600);
}

void loop() {
  // Measure distance
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2; // convert to cm
  Serial.print("Distance: ");
  Serial.println(distance);
  
  // Gate control
  if (distance < 20) { // object detected within 20 cm
    gateServo.write(90); // lift the gate
  } else {
    gateServo.write(0);  // lower the gate
  }
  
  delay(100);
}
