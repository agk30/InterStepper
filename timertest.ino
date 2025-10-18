#include "InterStepper.h"

volatile uint32_t nextDelay = 1000000; // 1 second
volatile uint32_t previousDelay = 0;
volatile bool interruptFlag = false;
volatile uint32_t currentMotionPhase = 0; // 0 = accel, 1 = coast, 2 = decel

volatile uint32_t totalMovementSteps = 0;
volatile uint32_t accelSteps = 0;
volatile uint32_t currentStep = 0;
volatile float currentSpeed = 0;

float maxSpeed = 50000;
float maxAccel = 500;

InterStepper motor = InterStepper();


void setup() {
  Serial.begin(9600);
  
  // Configure Timer TC3
  configureTc3Timer();
  
  // Start the timer
  //startTc3Timer(nextDelay);
  motor.setMaxSpeed(5000);
  motor.setMaxAcceleration(10);

  motor.generateTrajectoryParams(20000);

  pinMode(10, OUTPUT);
  pinMode(9,OUTPUT);
  pinMode(8,OUTPUT);

  digitalWrite(9, LOW);
  digitalWrite(8, LOW);

  //delay(2000);

  startTc3Timer(nextDelay);

}

void loop() {
    //if (interruptFlag) {
    //interruptFlag = false;
    //Serial.println("Interrupt occurred!");
    
    // Example: Change delay dynamically
    //nextDelay = 500000; // 0.5 seconds
    //setTc3Delay(nextDelay);
    //beginMovement(maxAccel, 1000);
  //}

  
  delay(100);

  //beginMovement(10000);
  //Serial.println("Motor Stats:");
  //Serial.println(motor.currentStep);
  //Serial.println(motor.c0);
  //if (motor.currentStep <= 1000) {
    //int delaym = motor.computeNewDelay();
  //Serial.println("done");
    //Serial.println(motor.n);
    //Serial.println(motor.nAcc);


}

