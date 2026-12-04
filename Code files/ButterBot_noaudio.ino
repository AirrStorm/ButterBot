#include <Bluepad32.h>

// =========================================================================
// HARDWARE PIN MAPPINGS
// =========================================================================

// Motor Pins (TB6612 / L298N)
const int AIN1 = 16; // Motor A (Left)
const int AIN2 = 17;
const int BIN1 = 18; // Motor B (Right)
const int BIN2 = 19;

// LED Eye Pins
#define LED_LEFT_PIN   12
#define LED_RIGHT_PIN  13

// =========================================================================
// GLOBAL STATES
// =========================================================================

ControllerPtr myController = nullptr;

bool leftLedState  = false;
bool rightLedState = false;
bool lastXState    = false;
bool lastYState    = false;
bool wasMoving     = false; // Tracks state for haptic rumble triggers

// =========================================================================
// MOVEMENT FUNCTIONS
// =========================================================================

void moveForward() {
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);
  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);
}

void moveReverse() {
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
}

void turnLeft() {
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, HIGH);
  digitalWrite(BIN1, HIGH);
  digitalWrite(BIN2, LOW);
}

void turnRight() {
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, HIGH);
}

void stopMotors() {
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, LOW);
}

// Helper to trigger rumble on movement start
void triggerMoveRumble(ControllerPtr ctl) {
  if (ctl && ctl->isConnected()) {
    // playDualRumble(startDelayMs, durationMs, weakMagnitude, strongMagnitude)
    ctl->playDualRumble(0, 150, 0x60, 0x40);
  }
}

// =========================================================================
// CONTROLLER INPUT HANDLING (Using Bitmask 0x0080 RT & 0x0040 LT)
// =========================================================================

void processMovement(ControllerPtr c) {
  uint16_t btn = c->buttons();

  // Explicit Bitmask checks:
  // 0x0080 = RT (Right Trigger)
  // 0x0040 = LT (Left Trigger)
  bool rtPressed = (btn & 0x0080) || c->r2();
  bool ltPressed = (btn & 0x0040) || c->l2();

  // Left Stick Steering
  int steerX = c->axisX();
  bool steerLeft  = (steerX < -200);
  bool steerRight = (steerX > 200);

  bool isCurrentlyMoving = (rtPressed || ltPressed || steerLeft || steerRight);

  // Trigger tactile rumble burst when starting movement
  if (isCurrentlyMoving && !wasMoving) {
    triggerMoveRumble(c);
  }
  wasMoving = isCurrentlyMoving;

  if (rtPressed) {
    if (steerLeft)       turnLeft();
    else if (steerRight) turnRight();
    else                 moveForward();
  } 
  else if (ltPressed) {
    moveReverse();
  } 
  else if (steerLeft) {
    turnLeft();
  } 
  else if (steerRight) {
    turnRight();
  } 
  else {
    stopMotors();
  }
}

// =========================================================================
// BLUEPAD32 CALLBACKS
// =========================================================================

void onConnectedController(ControllerPtr c) {
  if (myController == nullptr) {
    Serial.printf("CALLBACK: Controller connected: %s\n", c->getModelName().c_str());
    myController = c;
  }
}

void onDisconnectedController(ControllerPtr c) {
  if (myController == c) {
    Serial.println("CALLBACK: Controller disconnected");
    myController = nullptr;
    stopMotors();
    wasMoving = false;
  }
}

// =========================================================================
// SETUP & MAIN LOOP
// =========================================================================

void setup() {
  Serial.begin(115200);

  // Initialize Motor Pins
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  stopMotors();

  // Initialize LED Pins
  pinMode(LED_LEFT_PIN, OUTPUT);
  pinMode(LED_RIGHT_PIN, OUTPUT);
  digitalWrite(LED_LEFT_PIN, LOW);
  digitalWrite(LED_RIGHT_PIN, LOW);

  BP32.setup(&onConnectedController, &onDisconnectedController);
  BP32.forgetBluetoothKeys();

  Serial.println("\n--- Robot Control System Ready (Audio Removed) ---");
}

void loop() {
  BP32.update();

  if (myController && myController->isConnected()) {

    // Process Motion & Haptics
    processMovement(myController);

    // LED Eye Toggle Controls (X & Y Buttons)
    bool currentX = myController->x();
    bool currentY = myController->y();

    if (currentX && !lastXState) {
      leftLedState = !leftLedState;
      digitalWrite(LED_LEFT_PIN, leftLedState ? HIGH : LOW);
      Serial.printf("[LED] Left: %s\n", leftLedState ? "ON" : "OFF");
    }
    lastXState = currentX;

    if (currentY && !lastYState) {
      rightLedState = !rightLedState;
      digitalWrite(LED_RIGHT_PIN, rightLedState ? HIGH : LOW);
      Serial.printf("[LED] Right: %s\n", rightLedState ? "ON" : "OFF");
    }
    lastYState = currentY;
  }

  delay(10);
}