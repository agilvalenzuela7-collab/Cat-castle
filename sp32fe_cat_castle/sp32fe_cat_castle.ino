// Bibliotecas en el sp32
#include <Arduino.h>
#include <ESP32Servo.h>
#include <BluetoothSerial.h>
//declsracion de variables generales
BluetoothSerial bluetu;
String dato = "";
unsigned long timer = 0;
bool comidas = false;
//retraso en la entrega de datos de los sliders
int lastX = -1;
int lastY = -1;
//servo
Servo servo1;
Servo servo2;
Servo servo3;
const int motores = 3;
const int ultra = 3;
int sonido[ultra] = { 22, 4, 5 };
int servos[motores] = { 18, 19, 21 };


//Declaraciones de un unico uso
void setup() {
  //buetooth
  bluetu.begin("ESP32");
  Serial.println("Butu ensendido");
  //frecuencia a moverse
  Serial.begin(115200);
  //Declaracion de servomotores
  servo1.attach(servos[0] );
  servo2.attach(servos[1] );
  servo3.attach(servos[2] );
  //Inclinacion incial de los servos
  servo1.write(90);
  servo2.write(90);
  servo3.write(90);
  //Declaracion de ultrasonido
  pinMode(sonido[0], OUTPUT);
  pinMode(sonido[1], INPUT);
  pinMode(sonido[2], OUTPUT);
}
//Funciones a usar

// ultrasonido
void son() {
  digitalWrite(sonido[0], LOW);
  delayMicroseconds(2);
  digitalWrite(sonido[0], HIGH);
  delayMicroseconds(10);
  digitalWrite(sonido[0], LOW);
  int duracion = pulseIn(sonido[1], HIGH, 30000);
  int distancia = duracion * 0.034 / 2;
  if (distancia <= 2) {
    digitalWrite(sonido[2], HIGH);
  } else {
    digitalWrite(sonido[2], LOW);
  }
}
//activar servo de comida
void activarcomida (){
  servo1.write(180);
  timer = millis();
  comidas = true;
}
//variable timer de retorno
void comida() {
  if(comidas == true){
  if (millis() - timer >= 3000){
    servo1.write(90);
    comidas = false;
  }
  }
}
//relacion del servo de comida
void joistick() {
  int com = dato.indexOf(',');
  if (com > 0) {
    int x = dato.substring(0, com).toInt();
    int y = dato.substring(com + 1).toInt();
    x = constrain(x, 0, 180);
    y = constrain(y, 0, 180);
    servo2.write(x);
    servo3.write(y);
    lastX = x;
    lastY = y;
    Serial.print("X: ");
    Serial.print(x);
    Serial.print(" Y: ");
    Serial.println(y);
    dato = "";
  }
}
void bloutu() {
  while (bluetu.available()) {
    char a = bluetu.read();
    Serial.println(a);
    if (a == 'A' && !comidas) {
      activarcomida();
    }else if (a == '\n') {
      joistick();
      dato = "";
    } else {
      dato += a;
    }
  }
}
void compilacion() {
  son();
  bloutu();
  comida();
}
//Gerente
void loop() {
  compilacion();
}
