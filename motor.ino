int getNextAccelDelay(int prevDelay, int currentStep, int decelSteps){
  int delay = prevDelay - ((2*prevDelay)/((4*(currentStep - decelSteps)) + 1));
  return delay;
}

void beginMovement(int numSteps) {
  totalMovementSteps = numSteps;
  currentStep = 1;
  previousDelay = 0.676 * sqrt(2.0 / maxAccel) * 1000000;
  Serial.println(previousDelay);
  setTc3Delay(previousDelay);
}
