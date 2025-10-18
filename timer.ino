void configureTc3Timer() {
  // Enable clock for TC3
  GCLK->CLKCTRL.reg = GCLK_CLKCTRL_CLKEN |
                      GCLK_CLKCTRL_GEN_GCLK0 |
                      GCLK_CLKCTRL_ID_TCC2_TC3;
  while (GCLK->STATUS.bit.SYNCBUSY);

  // Disable TC3 before configuration
  TC3->COUNT16.CTRLA.bit.ENABLE = 0;
  while (TC3->COUNT16.STATUS.bit.SYNCBUSY);

  // Configure TC3 in 16-bit mode with prescaler
  TC3->COUNT16.CTRLA.reg = TC_CTRLA_MODE_COUNT16 |
                           TC_CTRLA_WAVEGEN_MFRQ |
                           TC_CTRLA_PRESCALER_DIV1024;
  
  // Enable interrupt
  TC3->COUNT16.INTENSET.bit.MC0 = 1;
  
  // Enable TC3 interrupt in NVIC
  NVIC_EnableIRQ(TC3_IRQn);
}

void togglePin(int pinNum) {
  if (digitalRead(pinNum) == HIGH) {
    digitalWrite(pinNum, LOW);

  } else {
    digitalWrite(pinNum, HIGH);
  }
}

void startTc3Timer(uint32_t microseconds) {
  // Calculate compare value (48MHz / 1024 prescaler = 46.875 kHz)
  // For microseconds: (microseconds * 46.875) / 1000
  uint32_t compareValue = (microseconds * 46875UL) / 1000000UL;
  
  // Clamp to 16-bit max
  if (compareValue > 0xFFFF) compareValue = 0xFFFF;
  
  TC3->COUNT16.CC[0].reg = (uint16_t)compareValue;
  while (TC3->COUNT16.STATUS.bit.SYNCBUSY);
  
  // Enable TC3
  TC3->COUNT16.CTRLA.bit.ENABLE = 1;
  while (TC3->COUNT16.STATUS.bit.SYNCBUSY);
}

void setTc3Delay(uint32_t microseconds) {
  // Calculate new compare value
  uint32_t compareValue = (microseconds * 46875UL) / 1000000UL;
  if (compareValue > 0xFFFF) compareValue = 0xFFFF;
  
  // Update compare register
  TC3->COUNT16.CC[0].reg = (uint16_t)compareValue;
  while (TC3->COUNT16.STATUS.bit.SYNCBUSY);
}

// ISR Handler
void TC3_Handler() {
  // Check for match on CC0
  if (TC3->COUNT16.INTFLAG.bit.MC0) {
    // Clear interrupt flag
    
    //Serial.println("starting timer");
    int delaym = 0;

    TC3->COUNT16.INTFLAG.bit.MC0 = 1;

    noInterrupts();

    togglePin(10);

    delaym = motor.computeNewDelay();

    if (motor.trajectoryState != 0) {
      setTc3Delay(delaym);
      interrupts();
    } else {
      noInterrupts();
    }

    Serial.println(delaym);
    
    // Set flag for main loop
    interruptFlag = true;
  }
}