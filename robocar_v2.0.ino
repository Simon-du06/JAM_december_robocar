#include <SoftwareSerial.h>
#include "pitches.h"

const int in1 = 10;
const int in2 = 11;
const int in3 = 5;
const int in4 = 4;
const int rxPin = 2;
const int txPin = 3;
const int ENA = 9;
const int ENB = 6;
const int buzPin = 2;
const int ledPin = 12;

SoftwareSerial BT(rxPin, txPin);

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(rxPin, INPUT);
  pinMode(txPin, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  BT.begin(9600);
  Serial.println("bonjour monde");
}

void loop() {
  while (BT.available() > 0) {
    Serial.println("about to read");

    auto val = BT.read();
    Serial.println((char)val);

    analogWrite(ENA, 185);
    analogWrite(ENB, 255);

    if (val == 'F') {
      moveForward();
    } else if (val == 'B') {
      moveBackward();
    } else if (val == 'L') {
      turnLeft();
    } else if (val == 'R') {
      turnRight();
    } else if (val == 'S') {
      stopMove();
    } else if (val == 'G') {
      moveFL();
    } else if (val == 'H') {
      moveFR();
    } else if (val == 'I') {
      moveBL();
    } else if (val == 'J') {
      moveBR();
    } else if (val == 'Y') {
      playSound();
    } else if (val == 'X') {
      lightsOn();
    } else if (val == 'x') {
      lightsOff();
    } else {
      Serial.println("Commande inconnue");
      Serial.println((char)val);
      stopMove();
    }
  }
}

void moveForward() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void moveBackward() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void turnRight() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
}

void turnLeft() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
}

void stopMove() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
}

void moveFL() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(ENB, 100);
}

void moveFR() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  analogWrite(ENA, 100);
}

void moveBL() {
   digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  //analogWrite(ENB, 128);
}

void moveBR() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  analogWrite(ENA, 128);
}

void playSound() {
  int melodyOn[] = {NOTE_E5, NOTE_E5, NOTE_E5, NOTE_C5, NOTE_E5, NOTE_G5, NOTE_G4};
  int durationOn[] = {120, 120, 120, 120, 120, 240, 300};
  for (int thisNote = 0; thisNote < 7; thisNote++) {
    tone(buzPin, melodyOn[thisNote], durationOn[thisNote]);
    delay(durationOn[thisNote]);
    delay(55);
  }
}

void lightsOn() {
  digitalWrite(ledPin, HIGH);
}

void lightsOff() {
  digitalWrite(ledPin, LOW);
}
