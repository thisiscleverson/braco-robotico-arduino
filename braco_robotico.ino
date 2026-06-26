#include <Wire.h>
#include <Servo.h>
#include <SoftwareSerial.h>
#include <Adafruit_PWMServoDriver.h>

SoftwareSerial bluetooth = SoftwareSerial(2, 3);
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();


void writeServos(int posicao, int tempo);
void beginServos();

// posições inicias do servos
int pos1 = 0;
int pos2 = 0;
int pos3 = 0;
int pos4 = 0;

// servos motores
unsigned int servo1 = 1;
unsigned int servo2 = 2;
unsigned int servo3 = 3;
unsigned int servo4 = 4;

void setup() {
  Serial.begin(9600);
  bluetooth.begin(9600);
  beginServos(); // INCIA OS SERVOS
  delay(300);
}


void loop() {
  
  while(bluetooth.available()){
    int r = bluetooth.read();
    Serial.println(r); // imprimir os dados recebidos do bluetooth

    switch(r){
      case 70: // L - UP   
        pos1 = pos1 + 10;
			  if(pos1 > 180) pos1 = 180;
        writeServos(servo1, pos1);
      break;

      case 66: // L - down
        pos1 = pos1 - 10;
			if(pos1 < 0) pos1 = 0;
        writeServos(servo1, pos1);
      break;

      case 76: // L-  left
        pos2 = pos2 + 10;
			  if(pos2 > 180) pos2 = 180;
        writeServos(servo2, pos2);
      break;

      case 82: // L - right
        pos2 = pos2 - 10;
			  if(pos2 < 0) pos2 = 0;
        writeServos(servo2, pos2);
      break;

      case 85: // R - UP 
        pos3 = pos3 + 10;
			  if(pos3 > 180) pos3 = 180;
        writeServos(servo3, pos3);
      break;

      case 68: // R = down
        pos3 = pos3 - 10;
			  if(pos3 < 0) pos3 = 0;
        writeServos(servo3, pos3);
      break;

      case 65: // R = left
        pos4 = pos4 + 10;
			  if(pos4 > 180) pos4 = 180;
        writeServos(servo4, pos4);
      break;

      case 67: // R = down
        pos4 = pos4 - 10;
			if(pos4 < 0) pos4 = 0;
        writeServos(servo4, pos4);
      break;
    }
  }
  delay(100);
}


// nServo = indentificador do servo mortor
void writeServos(int nServo, int posicao) {
  #define SERVOMIN  205 // VALOR PARA UM PULSO MAIOR QUE 1 mS
  #define SERVOMAX  409 // VALOR PARA UM PULSO MENOR QUE 2 mS

  int pos = map (posicao , 0 , 180 , SERVOMIN, SERVOMAX);
  pwm.setPWM(nServo , 0, pos);
}


void beginServos() {
  #define Frequencia 50 // VALOR DA FREQUENCIA DO SERVO 

  pwm.begin(); // INICIA O OBJETO PWM
  pwm.setPWMFreq(Frequencia); // DEFINE A FREQUENCIA DE TRABALHO DO SERVO
}






