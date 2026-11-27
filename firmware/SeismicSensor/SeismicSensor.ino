// SeismicSensor - piezo film vibration / earthquake indicator on a 16x2 LCD
// Steve Spence (KK4HFJ) - https://kk4hfj.com/
// 2026 cleanup of the Instructable "Earthquake / Vibration Sensor".
// Same wiring as the original; see README.md for the review notes.
//
//   LDT0-028K piezo film: + leg -> A0, - leg -> GND, 1M resistor A0 -> GND
//   LCD (parallel): RS D12, E D11, D4..D7 -> D5, D4, D3, D2, RW GND, 10k pot on VO

#include <LiquidCrystal.h>

// ---- sensitivity --------------------------------------------------------
const int MINIMUM = 200;            // readings below this are ignored (noise floor)
const int MAXIMUM = 1023;
const uint8_t ACTIVITY_LEVEL = 4;   // bar length (0-15) that counts as "Seismic Activity"
const uint8_t QUAKE_LEVEL = 8;      // bar length that counts as "Earthquake"
const uint16_t WINDOW_MS = 400;     // peak is taken over this window (was maxdelay)
const uint16_t HOLD_MS = 3000;      // keep the alert text up this long after the last event
// -------------------------------------------------------------------------

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
byte block[8] = { B11111, B11111, B11111, B11111, B11111, B11111, B11111, B11111 };
uint32_t lastEvent = 0;
uint8_t lastAlert = 0;   // 0 none, 1 activity, 2 quake

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);      // once (the original called it twice; the second call came after createChar)
  lcd.createChar(0, block);
}

void loop() {
  // The piezo gives a short AC pulse; a single analogRead() usually misses the peak,
  // so sample continuously for the window and keep the largest value.
  int peak = 0;
  uint32_t start = millis();
  while (millis() - start < WINDOW_MS) {
    int r = analogRead(A0);
    if (r > peak) peak = r;
  }
  uint8_t level = peak < MINIMUM ? 0 : map(constrain(peak, MINIMUM, MAXIMUM), MINIMUM, MAXIMUM, 1, 16);
  Serial.print(peak); Serial.print(','); Serial.println(level);

  lcd.setCursor(0, 0);   // redraw in place - no lcd.clear() flicker
  for (uint8_t i = 0; i < 16; i++) lcd.write(i < level ? byte(0) : ' ');

  uint8_t alert = level >= QUAKE_LEVEL ? 2 : level >= ACTIVITY_LEVEL ? 1 : 0;
  if (alert) {                       // hold the strongest level seen until things are quiet for HOLD_MS
    lastEvent = millis();
    if (alert > lastAlert) lastAlert = alert;
  } else if (lastAlert && millis() - lastEvent >= HOLD_MS) {
    lastAlert = 0;
  }

  lcd.setCursor(0, 1);
  lcd.print(lastAlert == 2 ? F("Earthquake      ") : lastAlert == 1 ? F("Seismic Activity") : F("                "));
}
