#include <Servo.h>
#include <SoftwareSerial.h>

// Bluetooth HC-05
// D11 recibe datos desde TX del HC-05
// D12 transmite datos hacia RX del HC-05
SoftwareSerial BT(11, 12);

// Servomotores
Servo servoLeft;
Servo servoRight;

// Sensor ultrasonico HC-SR04
const byte TRIG_PIN = 7;
const byte ECHO_PIN = 8;

// LED delanteros blancos
const byte WHITE_LED_LEFT = 2;
const byte WHITE_LED_RIGHT = 3;

// LED direccionales verdes
const byte GREEN_LED_LEFT = 4;
const byte GREEN_LED_RIGHT = 5;

// LED traseros rojos
const byte RED_LED_LEFT = 13;
const byte RED_LED_RIGHT = 6;

// Pines de servos
const byte SERVO_LEFT_PIN = 10;
const byte SERVO_RIGHT_PIN = 9;

// CALIBRACION DE SERVOMOTORES

// Puntos de detencion calibrados.
const int STOP_LEFT = 87;
const int STOP_RIGHT = 93;

// Movimiento hacia adelante
const int LEFT_FORWARD = 0;
const int RIGHT_FORWARD = 180;

// Movimiento hacia atras
const int LEFT_BACKWARD = 180;
const int RIGHT_BACKWARD = 0;

// CONFIGURACION DEL SENSOR

const int OBSTACLE_DISTANCE = 20;

const unsigned long SENSOR_INTERVAL = 200;
const unsigned long SENSOR_TIMEOUT = 25000UL;

long distanceCm = 999;
bool obstacleDetected = false;

const unsigned long BLINK_INTERVAL = 300;
bool blinkState = false;
unsigned long previousBlinkMillis = 0;

char currentCommand = 'S';

unsigned long previousSensorMillis = 0;

// DECLARACION DE FUNCIONES

void stopMotors();
void executeMovement(char command);

void readBluetooth();
void processCommand(char command);

void updateSensor();
void updateBlinkTimer();

void controlLights();

bool validCommand(char command);

void setup() {
  Serial.begin(9600);

  BT.begin(9600);

  servoLeft.attach(SERVO_LEFT_PIN);
  servoRight.attach(SERVO_RIGHT_PIN);

  stopMotors();

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  pinMode(WHITE_LED_LEFT, OUTPUT);
  pinMode(WHITE_LED_RIGHT, OUTPUT);

  pinMode(GREEN_LED_LEFT, OUTPUT);
  pinMode(GREEN_LED_RIGHT, OUTPUT);

  pinMode(RED_LED_LEFT, OUTPUT);
  pinMode(RED_LED_RIGHT, OUTPUT);

  controlLights();

  previousSensorMillis = millis() - SENSOR_INTERVAL;

  previousBlinkMillis = millis();

  Serial.println("================================");
  Serial.println("AUTO ROBOTICO INICIADO");
  Serial.println("Bluetooth HC-05 listo");
  Serial.println("Estado inicial: DETENIDO");
  Serial.println("================================");
}

void loop() {
  updateSensor();
  readBluetooth();
  updateBlinkTimer();
  controlLights();
}

void stopMotors() {
  servoLeft.write(STOP_LEFT);
  servoRight.write(STOP_RIGHT);
}

void executeMovement(char command) {
  switch (command) {
    case 'F':
      servoLeft.write(LEFT_FORWARD);
      servoRight.write(RIGHT_FORWARD);
      break;

    case 'B':
      servoLeft.write(LEFT_BACKWARD);
      servoRight.write(RIGHT_BACKWARD);
      break;

    case 'L':
      servoLeft.write(LEFT_FORWARD);
      servoRight.write(RIGHT_BACKWARD);
      break;

    case 'R':
      servoLeft.write(LEFT_BACKWARD);
      servoRight.write(RIGHT_FORWARD);
      break;

    case 'S':
      stopMotors();
      break;
  }
}

void readBluetooth() {
  while (BT.available() > 0) {
    char received = BT.read();
    
    if (received == '\r' ||
        received == '\n' ||
        received == ' ' ||
        received == '\t') {
      continue;
    }

    if (received >= 'a' && received <= 'z') {
      received = received - 32;
    }

    if (!validCommand(received)) {
      Serial.print("Caracter ignorado: ");
      Serial.println(received);
      continue;
    }

    Serial.print("Comando recibido: ");
    Serial.println(received);

    processCommand(received);
  }
}

bool validCommand(char command) {
  return (
    command == 'F' ||
    command == 'B' ||
    command == 'L' ||
    command == 'R' ||
    command == 'S'
  );
}

void processCommand(char command) {
  if (command == 'F' && obstacleDetected) {
    currentCommand = 'S';
    stopMotors();
    Serial.println("AVANCE BLOQUEADO: OBSTACULO DETECTADO");
    return;
  }
  currentCommand = command;

  executeMovement(currentCommand);
}

void updateSensor() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousSensorMillis >= SENSOR_INTERVAL) {
    previousSensorMillis = currentMillis;
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);

    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);

    digitalWrite(TRIG_PIN, LOW);

   long duration = pulseIn(
      ECHO_PIN,
      HIGH,
      SENSOR_TIMEOUT
    );

    if (duration == 0) {
      distanceCm = 999;
    } else {
      distanceCm = duration * 0.0343 / 2;
    }

    obstacleDetected = (
      distanceCm > 0 &&
      distanceCm < OBSTACLE_DISTANCE
    );

    Serial.print("Distancia: ");
    Serial.print(distanceCm);
    Serial.println(" cm");

    if (obstacleDetected && currentCommand == 'F') {
      currentCommand = 'S';
      stopMotors();
      Serial.println("ALERTA: AUTO DETENIDO");
    }

    if (obstacleDetected) {
      Serial.println("Estado: OBSTACULO DETECTADO");
    } else {
      Serial.println("Estado: CAMINO LIBRE");
    }
  }
}

void updateBlinkTimer() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousBlinkMillis >= BLINK_INTERVAL) {
    previousBlinkMillis = currentMillis;
    blinkState = !blinkState;
  }
}

void controlLights() {
  if (obstacleDetected) {
    digitalWrite(WHITE_LED_LEFT, blinkState);
    digitalWrite(WHITE_LED_RIGHT, blinkState);
  } else if (currentCommand == 'F') {
    digitalWrite(WHITE_LED_LEFT, HIGH);
    digitalWrite(WHITE_LED_RIGHT, HIGH);
  } else {
    digitalWrite(WHITE_LED_LEFT, LOW);
    digitalWrite(WHITE_LED_RIGHT, LOW);
  }

  if (currentCommand == 'B') {
    digitalWrite(RED_LED_LEFT, HIGH);
    digitalWrite(RED_LED_RIGHT, HIGH);
  } else {
    digitalWrite(RED_LED_LEFT, LOW);
    digitalWrite(RED_LED_RIGHT, LOW);
  }

  if (currentCommand == 'L') {
    digitalWrite(GREEN_LED_LEFT, blinkState);
  } else {
    digitalWrite(GREEN_LED_LEFT, LOW);
  }

  if (currentCommand == 'R') {
    digitalWrite(GREEN_LED_RIGHT, blinkState);
  } else {
    digitalWrite(GREEN_LED_RIGHT, LOW);
  }
}
