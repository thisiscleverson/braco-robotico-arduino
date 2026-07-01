#include <Wire.h>
#include <Servo.h>
#include <SoftwareSerial.h>
#include <Adafruit_PWMServoDriver.h>

SoftwareSerial bluetooth = SoftwareSerial(2, 3);
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();


void writeServos(int nServo, int position);
void beginServos();

// posições inicias do servos
int pos1 = 0;
int pos2 = 80;
int pos3 = 20;
int pos4 = 0;

// servos motores
unsigned int servo1 = 1;
unsigned int servo2 = 2;
unsigned int servo3 = 3;
unsigned int servo4 = 4;

byte range = 30;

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
      case 82: // giro  
        pos1 = pos1 + range;
			  if(pos1 > 180) pos1 = 180;
        writeServos(servo1, pos1);
        delay(50);
      break;

      case 76: // giro
        pos1 = pos1 - range;
			  if(pos1 < 0) pos1 = 0;
        writeServos(servo1, pos1);
        delay(50);
      break;

      case 70: // antebraço
        pos2 = pos2 + range;
			  if(pos2 > 180) pos2 = 180;
        writeServos(servo2, pos2);
      break;

      case 66: // antebraço
        pos2 = pos2 - range;
			  if(pos2 < 80) pos2 = 80;
        writeServos(servo2, pos2);
      break;

      case 88: // braco 
        pos3 = pos3 + range;
			  if(pos3 > 100) pos3 = 100;
        writeServos(servo3, pos3);
      break;

      case 84: // braco
        pos3 = pos3 - range;
			  if(pos3 < 0) pos3 = 0;
        writeServos(servo3, pos3);
      break;

      case 83: // guarra
        pos4 = pos4 + range;
			  if(pos4 > 90) pos4 = 90;
        writeServos(servo4, pos4);
      break;

      case 67: // guarra
        pos4 = pos4 - range;
			if(pos4 < 0) pos4 = 0;
        writeServos(servo4, pos4);
      break;
    }
  }
  delay(100);
}


// nServo = indentificador do servo mortor
void writeServos(int nServo, int position) {
  #define SERVOMIN  150 // VALOR PARA UM PULSO MAIOR QUE 1 mS
  #define SERVOMAX  600 // VALOR PARA UM PULSO MENOR QUE 2 mS

  int pos = map (position , 0 , 180 , SERVOMIN, SERVOMAX);
  pwm.setPWM(nServo , 0, pos);
}


void beginServos() {
  #define Frequencia 50 // VALOR DA FREQUENCIA DO SERVO 

  pwm.begin(); // INICIA O OBJETO PWM
  pwm.setPWMFreq(Frequencia); // DEFINE A FREQUENCIA DE TRABALHO DO SERVO
}






