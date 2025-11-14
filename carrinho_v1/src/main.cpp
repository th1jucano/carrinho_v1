#include <Arduino.h>
#include <Servo.h>
#include <HCSR04.h>

#define p1m1 4
#define p2m1 5
#define pvelm1 3
#define led 13

#define pservo 10
#define p_trigger 11
#define p_echo 12


#define p1m2 7
#define p2m2 8
#define pvelm2 6
#define tmp_giro 500 
//#define tmp 1000 


Servo servo;

UltraSonicDistanceSensor distanceSensor(p_trigger, p_echo);

int vel, situacao;
float dist_cm, distMinima = 30;

class Motor{
  public:
  int p1, p2, pv;
  Motor(int p1, int p2, int v){
    this->p1=p1;
    this->p2=p2;
    this->pv=v;
    pinMode(p1, OUTPUT);
    pinMode(p2, OUTPUT);
    pinMode(pv, OUTPUT);
    digitalWrite(p1, 0);
    digitalWrite(p2, 0);
    analogWrite(pv, 0);
  }
  void frente(int v){
    digitalWrite(p1, 1);
    digitalWrite(p2, 0);
    analogWrite(pv, v);
  }
  void tras(int v){
    digitalWrite(p1, 0);
    digitalWrite(p2, 1);
    analogWrite(pv, v);
  }
  void para(){
    digitalWrite(p1, 0);
    digitalWrite(p2, 0);
    analogWrite(pv, 0);
  }
  void freia(){
    digitalWrite(p1, 1);
    digitalWrite(p2, 1);
    analogWrite(pv, 255);
  }
};

Motor md(p1m1, p2m1, pvelm1);
Motor me(p1m2, p2m2, pvelm2);

void esquerda(int v){
  md.frente(v);
  me.tras(v);
  delay(500);
}

void direita(int v){
  md.tras(v);
  me.frente(v);
         delay(500);
}

void escolherLado(){ 
  float d1, d2; // d1 direita d2 esquerda 
  delay(500);
  servo.write(0);
  delay(500);
  d1 = distanceSensor.measureDistanceCm();
  delay(250);
  servo.write(180);
  delay(750);
  d2 = distanceSensor.measureDistanceCm();
  delay(250);
  servo.write(90);
  delay(250);
  Serial.print("Direita: "); Serial.println(d1);
  Serial.print("Esquerda: "); Serial.println(d2);

  if (d1 > d2){
    Serial.println("Virando para a direita");
    direita(vel);
    delay(tmp_giro);
  }else{
    Serial.println("Virando para a esquerda");
    esquerda(vel);
    delay(tmp_giro);
  }
  Serial.println("--------------------------------------");
}

void frente(int v){
  md.frente(v);
  me.frente(v);
}

void tras(int v){
  md.tras(v);
  me.tras(v);
}

void para(){
  md.para();
  me.para();
}

void setup() {

  servo.attach(pservo);
  servo.write(90);
  Serial.begin(9600);
  vel = 255;  // Configura velocidade
  //pinMode(led, OUTPUT);
  //digitalWrite(led, HIGH);

}

void loop() {

  dist_cm = distanceSensor.measureDistanceCm();
  Serial.print("Distancia: "); Serial.println(dist_cm);
  
  if (dist_cm < distMinima && dist_cm != -1){
    Serial.println("OBSTACULO DETECTADO!");
    para();
    delay(300);
    escolherLado();
    // Anda um pouco pra frente depois de virar
    Serial.println("Andando para frente...");
    frente(vel);
    delay(1000);
  }else{
    Serial.println("Seguindo em frente normal");
    frente(vel);
  }
  
  delay(50); // pequeno delay entre verificações

}
