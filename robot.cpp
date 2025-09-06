#include <Servo.h>

/*
Servo Speeds:
1300 - full speed clockwise
1400 - half speed clockwise
1500 - stationary
1600 - half speed anti-clockwise
1700 - full speed anti-clockwise
*/

/*
Robot dimensions:
Length: 15cm
Width: 11cm
Wheels: 6cm from front
*/

/*
Maze dimensions:
Width: 20cm
*/

/*
Turn times (at 300 speed):
Left turn: 540ms
Right turn: 523ms
180 turn: 
720 turn:
*/

Servo servoLeft;
Servo servoRight;
int ir_sensor_state = -1; // reading of IR sensor

const int left_turn_time = 540;
const int right_turn_time = 523;

// Centre
const int C_RED_LED_PIN = A1; // LED
const int C_IR_RX_PIN = 7; // receiver pin
const int C_IR_TX_PIN = 6; // transmitter pin
// Left
const int L_RED_LED_PIN = A2;
const int L_IR_RX_PIN = 11;
const int L_IR_TX_PIN = 10;
// Right
const int R_RED_LED_PIN = A0;
const int R_IR_RX_PIN = 3;
const int R_IR_TX_PIN = 2;

const int L_SERVO_STALL_PWM = 1500;
const int R_SERVO_STALL_PWM = 1480; // was 1500

const int LEFT_TURN_TIME = 540;
const int RIGHT_TURN_TIME = 523;

const int MAX_SPEED = 300;

const int C_IR_ZONE_DISTANCES[] = {40, 54, 63, 79, 91, 400};
const int L_IR_ZONE_DISTANCES[] = {50, 61, 75, 90, 105, 400};
const int R_IR_ZONE_DISTANCES[] = {54, 61, 68, 83, 98, 400};

void setup()
{
	Serial.begin(9600);

    // Initialize centre LED and IR sensors
    pinMode(C_RED_LED_PIN, OUTPUT);	
	pinMode(C_IR_RX_PIN, INPUT);
	pinMode(C_IR_TX_PIN, OUTPUT);

    // Initialize left LED and IR sensors
    pinMode(L_RED_LED_PIN, OUTPUT);	
    pinMode(L_IR_RX_PIN, INPUT);	
    pinMode(L_IR_TX_PIN, OUTPUT);
    
    // Initialize right LED and IR sensors
    pinMode(R_RED_LED_PIN, OUTPUT);	
    pinMode(R_IR_RX_PIN, INPUT);
	pinMode(R_IR_TX_PIN, OUTPUT);

    // Attach servos
    servoLeft.attach(13);
    servoRight.attach(12);

    delay(5000);
}

void loop()
{
    // get wall zone
    int centreIRZone = getWallZone(C_IR_RX_PIN, C_IR_TX_PIN);  
    int leftIRZone = getWallZone(L_IR_RX_PIN, L_IR_TX_PIN);  
    int rightIRZone = getWallZone(R_IR_RX_PIN, R_IR_TX_PIN);

    int frontDistance = C_IR_ZONE_DISTANCES[centreIRZone];
    int leftDistance = L_IR_ZONE_DISTANCES[leftIRZone];
    int rightDistance = R_IR_ZONE_DISTANCES[rightIRZone];

    Serial.println("Front distance: within " + frontDistance + "mm");
    Serial.println("Left distance: within " + leftDistance + "mm");
    Serial.println("Right distance: within " + rightDistance + "mm");

    // define min distances as consts

    // slow down the closer you are to the wall / change the amount you turn

    //const int C_IR_ZONE_DISTANCES[] = {40, 54, 63, 79, 91, 400};

    if (frontDistance > 40) { // no wall directly ahead
        goForward(200);
    }  // and monitor left and right to see how far through turn
    else if(frontDistance > 54) { // zone 2 different speed
        goForward(170);
    }
    else if(frontDistance > 63) { // zone 2 different speed
        goForward(40);
    }
    else if(frontDistance > 79) { // zone 2 different speed
        
    }
    else {
        stop();
    }
    else { // within 40mm of the wall, turn
        if (rightDistance > leftDistance) { // opening on the right
            rightTurn90()
        }
    }

    
    // if leftIRZone >= 5 then wall out of sight
    // Left wall:⛔️	Right wall:✅ 
    if(leftIRZone < 5 && rightIRZone >= 5) {
        // left wall detected

        // turn more slowly to give time
        
        goRight(300);
        delay(right_turn_time);
    }
    // Left wall:✅	Right wall:⛔️
    // gap left, wall right means go left
    if(leftIRZone >= 5 && centreIRZone == 3 && rightIRZone < 5) {
        goLeft(300);
        delay(left_turn_time);
    }
    // Left wall:✅ Right wall:✅
    // no gaps, go straight ahead
    if(leftIRZone >= 5 && rightIRZone >= 5) {
        goForward(100);
    }
}

/*
Direction logic

speed is a value added to the 1500 offset in the correct direction
*/
void goForward(int speed) {
	servoLeft.writeMicroseconds(L_SERVO_STALL_PWM + speed);
    servoRight.writeMicroseconds(R_SERVO_STALL_PWM - speed);
}
void goBackward(int speed) {
	servoLeft.writeMicroseconds(L_SERVO_STALL_PWM - speed);
    servoRight.writeMicroseconds(R_SERVO_STALL_PWM + speed);
}
void goLeft(int speed) {
	servoLeft.writeMicroseconds(L_SERVO_STALL_PWM - speed);
    servoRight.writeMicroseconds(R_SERVO_STALL_PWM - speed);
}
void goRight(int speed) {
	servoLeft.writeMicroseconds(L_SERVO_STALL_PWM + speed);
    servoRight.writeMicroseconds(R_SERVO_STALL_PWM + speed);
}
void leftTurn90() {
	servoLeft.writeMicroseconds(L_SERVO_STALL_PWM - MAX_SPEED);
    servoRight.writeMicroseconds(R_SERVO_STALL_PWM - MAX_SPEED);
    delay(LEFT_TURN_TIME);
}
void rightTurn90() {
	servoLeft.writeMicroseconds(L_SERVO_STALL_PWM + MAX_SPEED);
    servoRight.writeMicroseconds(R_SERVO_STALL_PWM + MAX_SPEED);
}
void stop() {
    servoLeft.writeMicroseconds(L_SERVO_STALL_PWM);
    servoRight.writeMicroseconds(R_SERVO_STALL_PWM);
}

// Read ir data
int irDetect(int irLedPin, int irReceivePin, long freq)
{
	tone(irLedPin, freq);
	delay(1);
	noTone(irLedPin);
	int ir = digitalRead(irReceivePin);
	delay(1);
	return ir; // 0 is a detection: 1 is no detection
}

int getWallZone(int irReceivePin, int irTransmitPin)
{
	int zoneCount = 0;

    // testing
    // 42-38 = 5 since irDetect returns 1 if not detected
    // zoneCount = 5 if zoneCo
	for (long f = 38000; f <= 42000; f += 1000)
	{
        // for each possible frequency if wall detected at that frequency
        // increase zone count
		zoneCount += irDetect(irTransmitPin, irReceivePin, f);
    }
    // zoneCount = 0
    return zoneCount;
}

// Test code don't delete:

    // read IR val at 38khz
	// int irVal = irDetect(L_IR_TX_PIN, L_IR_RX_PIN, 38000);
	// Serial.println(irVal);
	// if (irVal == 0)
	// {
	// 	digitalWrite(L_RED_LED_PIN, HIGH);
	// }
	// delay(500);
	// digitalWrite(L_RED_LED_PIN, LOW);