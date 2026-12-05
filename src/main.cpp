#include <Arduino.h>
#include <Servo.h>


// Pinos ligados aos componentes (conforme o circuito)
const int SIG_PIN = 6;        // Sensor ultrassonico PING))) (3 pinos)
const int SELECTOR_PIN = 5;   // Servo que seleciona uma das 3 opcoes
const int LID_PIN = 7;        // Servo que abre e fecha a tampa


Servo selectorServo;
Servo lidServo;


const int DISTANCE_THRESHOLD = 20;
const unsigned long VISIBLE_TIME_MS = 3000; // Tempo visivel com a tampa aberta (3 s)


// Angulos das 3 opcoes (Pedra / Papel / Tesoura)
const int angles[] = {0, 90, 180};
const int numAngles = sizeof(angles) / sizeof(angles[0]);
int lastAngle = 90;


// Angulos da tampa (ajusta estes valores ao teu mecanismo)
const int LID_CLOSED_ANGLE = 0;
const int LID_OPEN_ANGLE = 60;


void setup() {
  selectorServo.attach(SELECTOR_PIN);
  lidServo.attach(LID_PIN);


  // Estado inicial: tampa fechada e seletor numa posicao base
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
    // 1. Escolhe e move primeiro o servo das 3 fases
    int targetAngle = lastAngle;
    while (targetAngle == lastAngle) {
      int randomIndex = random(0, numAngles);
      targetAngle = angles[randomIndex];
    }


    Serial.print("1) Selecionar opcao (angulo): ");
    Serial.println(targetAngle);
    selectorServo.write(targetAngle);
    lastAngle = targetAngle;


    // Espera o seletor terminar de rodar antes de abrir a tampa
    delay(800);


    // 2. Só depois abre a tampa
    Serial.println("2) Abrir tampa");
    lidServo.write(LID_OPEN_ANGLE);


    // 3. Mantem visivel durante alguns segundos
    delay(VISIBLE_TIME_MS);


    // 4. Fecha a tampa
    Serial.println("3) Fechar tampa");
    lidServo.write(LID_CLOSED_ANGLE);
    delay(800);


    // Pequena pausa para evitar reabrir imediatamente
    delay(1000);
  }


  delay(100);
}



