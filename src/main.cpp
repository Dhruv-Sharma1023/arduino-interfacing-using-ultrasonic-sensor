#include <Arduino.h>
#define trigPin 9
#define echoPin 10
void setup() {
// write your initialization code here
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
}

void loop() {
// write your code here
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    long duration = pulseIn(echoPin, HIGH);
    long distance = duration * 0.034/2;
    serial.print("didtance: ");
    serial.println(distance);
    serial.println(" cm");
    delay(1000);
}