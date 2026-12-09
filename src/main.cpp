#include <Arduino.h>
#include <Servo.h>

//  Pins concetados ao Arduino
const int SIG_PIN = 6;        
const int SELECTOR_PIN = 5;  
const int LID_PIN = 7;       


Servo selectorServo;
Servo lidServo;


const int DISTANCE_THRESHOLD = 20;
const unsigned long VISIBLE_TIME_MS = 3000; // Tempo em que a tampa esta aberta (3s = 3000ms)


// Angulos das 3 opcoes (Pedra / Papel / Tesoura)
const int angles[] = {0, 90, 180};
const int numAngles = sizeof(angles) / sizeof(angles[0]);
int lastAngle = 90;


// Angulo de abertura e fechamento da tampa
const int LID_CLOSED_ANGLE = 0;
const int LID_OPEN_ANGLE = 60;


void setup() {
  selectorServo.attach(SELECTOR_PIN);
  lidServo.attach(LID_PIN);


  lidServo.write(LID_CLOSED_ANGLE);
  selectorServo.write(lastAngle);


  randomSeed(analogRead(A0));
  Serial.begin(9600);
}


long readDistanceCm() {
  pinMode(SIG_PIN, OUTPUT);
  digitalWrite(SIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(SIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(SIG_PIN, LOW);


  pinMode(SIG_PIN, INPUT);
  long duration = pulseIn(SIG_PIN, HIGH, 30000);
  if (duration == 0) {
    return -1;
  }
  return duration * 0.034 / 2;
}


void loop() {
  long distance = readDistanceCm();


  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");


  if (distance > 0 && distance <= DISTANCE_THRESHOLD) {
    // Random entre pedra, papel e tesoura
    int targetAngle = lastAngle;
    while (targetAngle == lastAngle) {
      int randomIndex = random(0, numAngles);
      targetAngle = angles[randomIndex];
    }


    Serial.print("1) Selecionar opcao (angulo): ");
    Serial.println(targetAngle);
    selectorServo.write(targetAngle);
    lastAngle = targetAngle;


    delay(800);


    //Tampa
    // Abre
    Serial.println("2) Abrir tampa");
    lidServo.write(LID_OPEN_ANGLE);

    delay(VISIBLE_TIME_MS);

    //Fecha
    Serial.println("3) Fechar tampa");
    lidServo.write(LID_CLOSED_ANGLE);
    delay(800);


    delay(1000);
  }


  delay(100);
}



