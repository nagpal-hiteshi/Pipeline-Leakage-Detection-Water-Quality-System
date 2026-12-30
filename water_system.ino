// SIT111 / Tech Fusion 3.0 - Pipeline Leakage Detection & Water Quality Check System
const int FLOW1_PIN = 2;
const int FLOW2_PIN = 3;
const int BUZZER_PIN = 8;
const int GREEN_LED = 9;
const int RED_LED = 10;
const int TDS_PIN = A0;
const int TURB_PIN = A1;

volatile int pulseCount1 = 0;
volatile int pulseCount2 = 0;
float flowRate1 = 0.0;
float flowRate2 = 0.0;
unsigned long lastCalcTime = 0;

float tdsLimit = 200.0;
float turbLimit = 25.0;
float leakThreshold = 65.0;

float currentTDS = 0.0;
float currentTurb = 0.0;

bool supplyAllowed = true;
bool autoMode = true;
bool manualOverrideOff = false;
bool leakDetected = false;
bool impureWater = false;

void pulseISR1() { pulseCount1++; }
void pulseISR2() { pulseCount2++; }

void setup() {
  Serial.begin(9600);
  pinMode(FLOW1_PIN, INPUT_PULLUP);
  pinMode(FLOW2_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  attachInterrupt(digitalPinToInterrupt(FLOW1_PIN), pulseISR1, FALLING);
  attachInterrupt(digitalPinToInterrupt(FLOW2_PIN), pulseISR2, FALLING);

  Serial.println("SYSTEM_READY");
  updateIndicators();
}

void loop() {
  if (Serial.available() > 0) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd.length() > 0) {
      handleCommand(cmd);
    }
  }

  if (millis() - lastCalcTime >= 1000) {
    detachInterrupt(digitalPinToInterrupt(FLOW1_PIN));
    detachInterrupt(digitalPinToInterrupt(FLOW2_PIN));

    flowRate1 = (pulseCount1 / 7.5);
    flowRate2 = (pulseCount2 / 7.5);
    pulseCount1 = 0;
    pulseCount2 = 0;

    attachInterrupt(digitalPinToInterrupt(FLOW1_PIN), pulseISR1, FALLING);
    attachInterrupt(digitalPinToInterrupt(FLOW2_PIN), pulseISR2, FALLING);

    readWaterQuality();
    evaluateSafety();
    updateIndicators();
    printCSVLine();

    lastCalcTime = millis();
  }
}

void readWaterQuality() {
  long sumTDS = 0;
  long sumTurb = 0;
  for (int i = 0; i < 10; i++) {
    sumTDS += analogRead(TDS_PIN);
    sumTurb += analogRead(TURB_PIN);
    delay(2);
  }

  float voltageTDS = (sumTDS / 10.0) * (5.0 / 1024.0);
  currentTDS = (133.42 * pow(voltageTDS, 3) - 255.86 * pow(voltageTDS, 2) + 857.39 * voltageTDS) * 0.5;
  if (currentTDS < 0) currentTDS = 0;

  float voltageTurb = (sumTurb / 10.0) * (5.0 / 1024.0);
  currentTurb = voltageTurb * 10.0;
}

void evaluateSafety() {
  impureWater = (currentTDS > tdsLimit || currentTurb > turbLimit);

  if (flowRate1 > 0.30) {
    float lossPercent = ((flowRate1 - flowRate2) / flowRate1) * 100.0;
    leakDetected = (lossPercent > leakThreshold);
  } else {
    leakDetected = false;
  }

  if (manualOverrideOff) {
    supplyAllowed = false;
  } else if (autoMode && (impureWater || leakDetected)) {
    supplyAllowed = false;
  } else {
    supplyAllowed = true;
  }
}

void updateIndicators() {
  if (!supplyAllowed || impureWater || leakDetected) {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER_PIN, (impureWater || leakDetected) ? HIGH : LOW);
  } else {
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER_PIN, LOW);
  }
}

void printCSVLine() {
  Serial.print("DATA,");
  Serial.print(flowRate1, 2);
  Serial.print(",");
  Serial.print(flowRate2, 2);
  Serial.print(",");
  Serial.print(currentTDS, 1);
  Serial.print(",");
  Serial.print(currentTurb, 1);
  Serial.print(",");
  if (leakDetected) Serial.println("LEAK_ALERT");
  else if (impureWater) Serial.println("IMPURE_WATER");
  else if (!supplyAllowed) Serial.println("SUPPLY_OFF");
  else Serial.println("OK");
}

void handleCommand(String cmd) {
  cmd.toUpperCase();
  if (cmd == "STATUS") {
    Serial.print("STATUS -> Mode: "); Serial.print(autoMode ? "AUTO" : "MANUAL");
    Serial.print(" | Supply: "); Serial.print(supplyAllowed ? "ON" : "OFF");
    Serial.print(" | S1: "); Serial.print(flowRate1);
    Serial.print(" | S2: "); Serial.print(flowRate2);
    Serial.print(" | Leak: "); Serial.println(leakDetected ? "YES" : "NO");
  } else if (cmd == "QUALITY") {
    Serial.print("QUALITY -> TDS: "); Serial.print(currentTDS);
    Serial.print(" | Turb: "); Serial.println(currentTurb);
  } else if (cmd == "PUMP ON" || cmd == "VALVE ON") {
    manualOverrideOff = false;
    supplyAllowed = true;
    Serial.println("ACK: Supply ON");
  } else if (cmd == "PUMP OFF" || cmd == "VALVE OFF") {
    manualOverrideOff = true;
    supplyAllowed = false;
    Serial.println("ACK: Supply OFF");
  } else if (cmd == "MODE AUTO") {
    autoMode = true;
    manualOverrideOff = false;
    Serial.println("ACK: AUTO Mode");
  } else if (cmd == "MODE MANUAL") {
    autoMode = false;
    Serial.println("ACK: MANUAL Mode");
  } else if (cmd == "RESET") {
    leakDetected = false;
    impureWater = false;
    manualOverrideOff = false;
    supplyAllowed = true;
    digitalWrite(BUZZER_PIN, LOW);
    Serial.println("ACK: System Reset");
  } else if (cmd == "CALIBRATE") {
    tdsLimit = currentTDS + 100.0;
    turbLimit = currentTurb + 5.0;
    Serial.println("ACK: Calibrated");
  } else if (cmd.startsWith("SET TDS ")) {
    tdsLimit = cmd.substring(8).toFloat();
    Serial.print("ACK: TDS Limit = "); Serial.println(tdsLimit);
  } else if (cmd.startsWith("SET TURB ")) {
    turbLimit = cmd.substring(9).toFloat();
    Serial.print("ACK: Turb Limit = "); Serial.println(turbLimit);
  } else if (cmd.startsWith("SET THRESH ")) {
    leakThreshold = cmd.substring(11).toFloat();
    Serial.print("ACK: Leak % = "); Serial.println(leakThreshold);
  } else {
    Serial.println("ERR: Unknown Command");
  }
}
