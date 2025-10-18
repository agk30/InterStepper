#ifndef InterStepper_h    
#define InterStepper_h 

class InterStepper {
public:
    InterStepper();
    // Other member functions and variables
    float maxSpeed;
    float maxAcceleration;
    float jerk;
    float currentSpeed;
    float cmin; // minimum step interval
    float c0;   // initial step interval
    float cn;   // current step interval

    int trajectoryState; // 0 = stopped, 1 = accelerating, 2 = cruising, 3 = decelerating
    

    int nAcc; // number of acceleration steps
    unsigned int nCruise; // number of cruising steps
    unsigned int currentStep; // current number of steps
    unsigned int targetStep; // target number of steps
    int n; // step counter for acceleration calculations

    bool willCruise; // flag to indicate if cruising will occur
    bool pulseState; // whether pulse is high or low currently

    unsigned int computeNewDelay();
    void setMaxSpeed(float speed);
    void setMaxAcceleration(float acceleration);
    void computeAccelSteps();
    void generateTrajectoryParams(int steps);
};

#endif