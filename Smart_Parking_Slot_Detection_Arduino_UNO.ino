/*
  Project: IoT-Based Smart Parking Slot Detection System
  Simulator version: Arduino UNO + 3-pin digital IR obstacle sensor
  Outputs: Red LED (occupied), Green LED (available), Piezo alert

  Tinkercad wiring:
    IR sensor VCC  -> Arduino 5V
    IR sensor GND  -> Arduino GND
    IR sensor OUT  -> D7

    D8 -> 220 ohm resistor -> Red LED anode (+)
    Red LED cathode (-) -> GND

    D9 -> 220 ohm resistor -> Green LED anode (+)
    Green LED cathode (-) -> GND

    D10 -> Piezo positive (+)
    Piezo negative (-) -> GND

  NOTE:
  Many digital IR obstacle modules output LOW when an object is detected.
  If your module behaves oppositely, change OCCUPIED_LEVEL to HIGH.
*/

const byte IR_SENSOR_PIN = 7;
const byte RED_LED_PIN   = 8;
const byte GREEN_LED_PIN = 9;
const byte PIEZO_PIN     = 10;

// Change to HIGH if your sensor outputs HIGH when an object is detected.
const byte OCCUPIED_LEVEL = LOW;

bool previousOccupied = false;
bool firstReading = true;

void showParkingStatus(bool occupied) {
  if (occupied) {
    digitalWrite(RED_LED_PIN, HIGH);
    digitalWrite(GREEN_LED_PIN, LOW);
  } else {
    digitalWrite(RED_LED_PIN, LOW);
    digitalWrite(GREEN_LED_PIN, HIGH);
  }
}

void beepOnChange() {
  // tone() works with a passive piezo speaker.
  tone(PIEZO_PIN, 2000, 180);
  delay(200);
  noTone(PIEZO_PIN);
}

void setup() {
  pinMode(IR_SENSOR_PIN, INPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(PIEZO_PIN, OUTPUT);

  Serial.begin(9600);

  // Start with the slot indicated as available until the first sensor reading.
  showParkingStatus(false);
  Serial.println("Smart Parking Slot Detection System");
}

void loop() {
  byte sensorValue = digitalRead(IR_SENSOR_PIN);
  bool currentOccupied = (sensorValue == OCCUPIED_LEVEL);

  // Update the LEDs continuously to reflect the current sensor state.
  showParkingStatus(currentOccupied);

  // Beep only on a change after the initial reading.
  if (firstReading) {
    previousOccupied = currentOccupied;
    firstReading = false;
    Serial.println(currentOccupied ? "Parking slot: OCCUPIED" :
                                     "Parking slot: AVAILABLE");
  } else if (currentOccupied != previousOccupied) {
    beepOnChange();
    previousOccupied = currentOccupied;

    Serial.println(currentOccupied ? "Parking slot: OCCUPIED" :
                                     "Parking slot: AVAILABLE");
  }

  delay(50);
}
