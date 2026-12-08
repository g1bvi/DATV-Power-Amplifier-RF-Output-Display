#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Change 0x27 to 0x3F if the display stays blank
LiquidCrystal_I2C lcd(0x27, 20, 4);

const int SENSE_PIN = A0;
const float VREF = 5.00;   // Measure your Nano's 5V rail and enter it here for best accuracy

// Calibration table: voltage -> watts (must be in ascending voltage order)
// Add more points here to improve accuracy
const int NUM_POINTS = 4;
const float calV[NUM_POINTS] = {1.146, 1.680, 2.040, 2.260};
const float calW[NUM_POINTS] = {30.0, 100.0, 150.0, 200.0};

// Centre text on a given row
void printCentered(uint8_t row, const char *text) {
  int len = strlen(text);
  int col = (20 - len) / 2;
  if (col < 0) col = 0;
  lcd.setCursor(col, row);
  lcd.print(text);
}

// Read A0 averaged over several samples, returns volts
float readVoltage() {
  long sum = 0;
  const int samples = 16;
  for (int i = 0; i < samples; i++) {
    sum += analogRead(SENSE_PIN);
    delay(2);
  }
  return (sum / (float)samples) * VREF / 1023.0;
}

// Piecewise-linear interpolation (extrapolates beyond the ends, never below 0)
float voltsToWatts(float v) {
  int i;
  if (v <= calV[0])                 i = 0;                 // below range: extrapolate from first segment
  else if (v >= calV[NUM_POINTS-1]) i = NUM_POINTS - 2;    // above range: extrapolate from last segment
  else {
    for (i = 0; i < NUM_POINTS - 2; i++) {
      if (v < calV[i + 1]) break;
    }
  }
  float slope = (calW[i + 1] - calW[i]) / (calV[i + 1] - calV[i]);
  float w = calW[i] + slope * (v - calV[i]);
  return (w < 0) ? 0 : w;
}

void setup() {
  lcd.init();
  lcd.backlight();          // Backlight ON

  // Splash screen
  lcd.clear();
  printCentered(0, "DATV Power Amplifier");
  printCentered(2, "Nick Moldon G1BVI");
  printCentered(3, "QO100");
  delay(5000);

  lcd.clear();
}

void loop() {
  float v = readVoltage();
  float w = voltsToWatts(v);

  char line[21];
  char vbuf[8];
  char wbuf[8];

  // Line 0: title
  printCentered(0, "DATV Power Amplifier");

  // Line 1: power
  dtostrf(w, 1, 0, wbuf);
  snprintf(line, sizeof(line), "Power: %s W", wbuf);
  lcd.setCursor(0, 1);
  lcd.print(line);
  for (int i = strlen(line); i < 20; i++) lcd.print(' ');   // clear leftovers

  // Line 2: input voltage
  dtostrf(v, 1, 3, vbuf);
  snprintf(line, sizeof(line), "Input: %s V", vbuf);
  lcd.setCursor(0, 2);
  lcd.print(line);
  for (int i = strlen(line); i < 20; i++) lcd.print(' ');

  // Line 3: bar graph, full scale = 200 W
  int bars = (int)(w / 200.0 * 20.0 + 0.5);
  if (bars > 20) bars = 20;
  lcd.setCursor(0, 3);
  for (int i = 0; i < 20; i++) lcd.print(i < bars ? (char)255 : ' ');

  delay(200);
}
