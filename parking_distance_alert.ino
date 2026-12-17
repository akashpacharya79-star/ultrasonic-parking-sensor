// C++ code
//
const uint8_t TRIG_PIN =7;
const uint8_t ECHO_PIN=6;
const uint8_t BUZZER_PIN= 8;

const unsigned long MEASURE_INTERVAL_MS = 60;  // HC-SR04 needs ~60 ms
const unsigned long ECHO_TIMEOUT_US = 30000UL;

const int  FAR_CM   = 100;     // beyond this: silent
const int  NEAR_CM  = 10;      // closer than this: continuous tone
const unsigned long SLOW_BEEP_MS = 600;  // beep period at FAR_CM
const unsigned long FAST_BEEP_MS = 80;   // beep period at NEAR_CM
const unsigned int  BEEP_HZ  = 2000;
const unsigned int  BEEP_LEN_MS = 40;

float distanceCm = -1;          // -1 = nothing in range
unsigned long lastMeasure = 0;
unsigned long lastBeep = 0;

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);          // 10 us trigger pulse
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  
  unsigned long us = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT_US);
  if (us == 0) return -1;                // timeout: no echo
  return us * 0.0343f / 2.0f;            // speed of sound ~343 m/s, there and back
}



void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  Serial.begin(9600);
}
void loop() {
  unsigned long now = millis();

  // 1) Read the sensor at a fixed interval
  if (now - lastMeasure >= MEASURE_INTERVAL_MS) {
    lastMeasure = now;
    distanceCm = readDistanceCm();
    Serial.print("distance_cm=");
    if (distanceCm < 0) Serial.println("out_of_range");
    else Serial.println(distanceCm, 1);
  }

  // 2) Drive the buzzer based on the latest reading
  if (distanceCm < 0 || distanceCm > FAR_CM) {
    noTone(BUZZER_PIN);                                   // nothing close: silent
  } else if (distanceCm <= NEAR_CM) {
    tone(BUZZER_PIN, BEEP_HZ);                            // too close: continuous
  } else {
    unsigned long period = map((long)distanceCm, NEAR_CM, FAR_CM,
                               FAST_BEEP_MS, SLOW_BEEP_MS);
    if (now - lastBeep >= period) {
      lastBeep = now;
      tone(BUZZER_PIN, BEEP_HZ, BEEP_LEN_MS);             // short non-blocking beep
    }
  }
}
