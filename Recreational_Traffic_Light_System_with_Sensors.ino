
/*
 * Smart Traffic Light Control System
 * Arduino Uno R3
 * Ultrasonic Vehicle Detection
 * Pedestrian Crossing Control
 */

// Traffic light 1
const int red1 = 2;
const int yellow1 = 3;
const int green1 = 4;

// Traffic light 2
const int red2 = 5;
const int yellow2 = 6;
const int green2 = 7;

// Pedestrian signals
const int pedRed = 8;
const int pedWhite = 9;

// Ultrasonic sensor
const int trigPin = 10;
const int echoPin = 11;

// Pedestrian push button
const int buttonPin = 12;

// Vehicle detection threshold (cm)
const float threshold = 15.0;

void setup() {
  pinMode(red1, OUTPUT);
  pinMode(yellow1, OUTPUT);
  pinMode(green1, OUTPUT);

  pinMode(red2, OUTPUT);
  pinMode(yellow2, OUTPUT);
  pinMode(green2, OUTPUT);

  pinMode(pedRed, OUTPUT);
  pinMode(pedWhite, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(buttonPin, INPUT_PULLUP);

  Serial.begin(9600);

  normalTraffic();
}

// Measure distance using ultrasonic sensor
float measureDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration =
      pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2.0;
}

// Default traffic light configuration
void normalTraffic() {
  digitalWrite(red1, LOW);
  digitalWrite(yellow1, LOW);
  digitalWrite(green1, HIGH);

  digitalWrite(red2, HIGH);
  digitalWrite(yellow2, LOW);
  digitalWrite(green2, LOW);

  digitalWrite(pedRed, HIGH);
  digitalWrite(pedWhite, LOW);
}

// Switch traffic direction
void vehicleDetected() {
  digitalWrite(green1, LOW);
  digitalWrite(yellow1, HIGH);
  delay(2000);

  digitalWrite(yellow1, LOW);
  digitalWrite(red1, HIGH);
  delay(1000);

  digitalWrite(red2, LOW);
  digitalWrite(green2, HIGH);
  delay(5000);

  digitalWrite(green2, LOW);
  digitalWrite(yellow2, HIGH);
  delay(2000);

  digitalWrite(yellow2, LOW);
  digitalWrite(red2, HIGH);
  delay(1000);

  normalTraffic();
}

// Pedestrian crossing sequence
void pedestrianCrossing() {
  digitalWrite(green1, LOW);
  digitalWrite(yellow1, HIGH);
  delay(2000);

  digitalWrite(yellow1, LOW);
  digitalWrite(red1, HIGH);
  digitalWrite(red2, HIGH);
  digitalWrite(green2, LOW);
  digitalWrite(yellow2, LOW);

  delay(1000);

  digitalWrite(pedRed, LOW);
  digitalWrite(pedWhite, HIGH);
  delay(5000);

  // Flash pedestrian signal
  for (int i = 0; i < 5; i++) {
    digitalWrite(pedWhite, LOW);
    delay(300);
    digitalWrite(pedWhite, HIGH);
    delay(300);
  }

  digitalWrite(pedWhite, LOW);
  digitalWrite(pedRed, HIGH);

  delay(1000);
  normalTraffic();
}

void loop() {
  float distance = measureDistance();

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (digitalRead(buttonPin) == LOW) {
    pedestrianCrossing();
  }
  else if (distance > 0 && distance < threshold) {
    vehicleDetected();
  }
  else {
    normalTraffic();
  }

  delay(100);
}

