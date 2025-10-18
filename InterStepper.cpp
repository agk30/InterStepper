#include "InterStepper.h"
#include "Arduino.h"

InterStepper::InterStepper() {
    // Constructor implementation
    
}

void InterStepper::setMaxSpeed(float speed) {

    if (speed < 0.0) {
        speed = -speed;
    }

    maxSpeed = speed;
    //cmin = 1000000.0 / maxSpeed; // update min step interval
    cmin = 0;

    nAcc = (long)((speed * speed) / (2.0 * maxAcceleration));
    //computeNewSpeed();


}

void InterStepper::setMaxAcceleration(float acceleration) {

    if (acceleration == 0) {
        return;
    }
    if (acceleration < 0.0) {
        acceleration = -acceleration;
    }

    // Recompute n to reflect new acceleration
    nAcc = nAcc * (maxAcceleration / acceleration);
    c0 = 0.676 * sqrt(2.0 / acceleration) * 1000000.0;

    //Serial.print(c0);

    maxAcceleration = acceleration;
    //computeNewSpeed();
}

void InterStepper::generateTrajectoryParams(int steps) {
    // Placeholder for trajectory parameter generation logic
    computeAccelSteps();
    targetStep = steps;
    currentStep = 0;
    n = 1;

    if (steps > (2*nAcc)) {
        // Trapezoidal profile
        nCruise = steps - (2*nAcc);
        willCruise = true;
    } else {
        // Triangular profile
        nAcc = steps / 2;
        willCruise = false;
    }

    pulseState = false;

}

unsigned int InterStepper::computeNewDelay() {

    //Serial.println("Starting calculation");

    if (currentStep == 0) {
        currentStep = 1;
        cn = c0;
        trajectoryState = 1; // accelerating
        return cn;
    }

    if (trajectoryState == 1) { // accelerating
        if (currentStep <= nAcc) {
            cn = cn - ((2.0 * cn) / ((4.0 * n) + 1));
            n++;
            if (cn < cmin) {
                cn = cmin;
            }
        } else {
            n = 1; // reset step counter for deceleration
            if (willCruise) {
                trajectoryState = 2; // cruising
            } else {
                trajectoryState = 3; // decelerating
            }
        }
    } else if (trajectoryState == 2) { // cruising
        if (currentStep >= (nAcc + nCruise)) {
            trajectoryState = 3; // decelerating
        }
    } else if (trajectoryState == 3) { // decelerating
        if (currentStep == targetStep) {
            trajectoryState = 0; // stopped
        } else {
            cn = cn - ((2.0 * cn) / ((4.0 * (n - nAcc)) + 1));
            n++;
        }
    }

    if (cn < 0) {
        cn = -cn;
    }

    currentStep++;
    currentSpeed = 1000000.0 / cn;

    float tempCn = cn/2;

    return (int)tempCn;
}

void InterStepper::computeAccelSteps() {

    nAcc = (long)((maxSpeed * maxSpeed) / (2.0 * maxAcceleration));

}
