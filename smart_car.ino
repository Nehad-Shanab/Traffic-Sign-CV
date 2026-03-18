#define IN1 5
#define IN2 6
#define IN3 9
#define IN4 10
#define ENA 3
#define ENB 11
#define TRIG_FRONT 2
#define ECHO_FRONT 4
#define TRIG_LEFT 7
#define ECHO_LEFT 8
#define TRIG_RIGHT 12
#define ECHO_RIGHT 13
int motor_speed = 75;
unsigned long lastCommandTime = 0;
const unsigned long autoDelay = 1000;
long frontDistance = 0;
long leftDistance = 0;
long rightDistance = 0;
long readUltrasonic (int trigpin ,int echopin);
void moveForward();
void moveBackward();
void turnLeft();
void turnRight();
void stopCar();
void handleSerial();
void sendSensorData();
void setup()
{
  // put your setup code here, to run once:
pinMode(IN1 , OUTPUT);
pinMode(IN2 , OUTPUT);
pinMode(IN3 , OUTPUT);
pinMode(IN4 , OUTPUT);
pinMode(ENA , OUTPUT);
pinMode(ENB , OUTPUT);
pinMode(ECHO_FRONT , INPUT);
pinMode(TRIG_FRONT , OUTPUT);
pinMode(ECHO_LEFT , INPUT);
pinMode(TRIG_LEFT , OUTPUT);
pinMode(ECHO_RIGHT , INPUT);
pinMode(TRIG_RIGHT , OUTPUT);
analogWrite(ENA ,motor_speed);
analogWrite(ENB ,motor_speed);
Serial . begin (9600);
}

void loop() {
  // put your main code here, to run repeatedly:
frontDistance =  readUltrasonic (TRIG_FRONT, ECHO_FRONT);
  leftDistance =  readUltrasonic (TRIG_LEFT, ECHO_LEFT);
  rightDistance =  readUltrasonic (TRIG_RIGHT, ECHO_RIGHT);
    if(frontDistance < 20){
      stopCar();}
      else {
       handleSerial(); }
sendSensorData();
delay(100);
}
long readUltrasonic(int trigpin , int echopin){
  digitalWrite (trigpin , LOW );
  delayMicroseconds(2);
  digitalWrite (trigpin , HIGH );
  delayMicroseconds(10);
  digitalWrite (trigpin , LOW );
  long duration = pulseIn (echopin , HIGH , 30000);
  if(duration == 0)return 300;
  long distance = duration *0.034/2;
  return distance;
  }
  void moveForward(){
  digitalWrite (IN1 , HIGH);
  digitalWrite (IN2 , LOW);
  digitalWrite (IN3 , HIGH);
  digitalWrite (IN4 , LOW);
  }
  void moveBackward(){
  digitalWrite (IN1 , LOW);
  digitalWrite (IN2 , HIGH);
  digitalWrite (IN3 , LOW);
  digitalWrite (IN4 , HIGH);
  }
  void turnLeft(){
    
   digitalWrite (IN1 , LOW);
   digitalWrite(IN2 , HIGH);
  digitalWrite (IN3 , HIGH);
   digitalWrite (IN4 , LOW);
  }
  void turnRight(){
    
  digitalWrite (IN1 , HIGH);
  digitalWrite (IN2 , LOW);
  digitalWrite (IN3 , LOW);
  digitalWrite (IN4 , HIGH);
  }
  void stopCar (){
    
  digitalWrite (IN1 , LOW);
  digitalWrite (IN2 , LOW);
  digitalWrite (IN3 , LOW);
  digitalWrite (IN4 , LOW);
  }
  void handleSerial(){
    if (Serial.available()){
      char command = Serial.read();
      lastCommandTime = millis();
      switch (command){
        case 'F':moveForward();break;
        case 'B':moveBackward();break;
        case 'L':turnLeft();break;
        case 'R':turnRight();break;
        case 'S':stopCar();break;
      }
    }
    else {
      if (millis() - lastCommandTime > autoDelay){
      moveForward();}
      }
  }
  void sendSensorData(){
    Serial.print(frontDistance);
     Serial.print(","); 
     Serial.print(leftDistance); 
     Serial.print(","); 
     Serial.print(rightDistance);
  }
