/*
 * DHT22 Weather Station with Dew Point, Heat Index & Data Logging
 * ---------------------------------------------------------------
 * Reads temperature / humidity every 2 s, derives dew point (Magnus
 * formula) and heat index, tracks min/max and a 10-minute trend,
 * shows a 2-page LCD dashboard and logs CSV over serial.
 * Author: Gudipudi Sravan Kumar | MIT License
 */
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const uint8_t PIN_DHT = 4, PIN_PAGE_BTN = 7;
DHT dht(PIN_DHT, DHT22);
LiquidCrystal_I2C lcd(0x27, 16, 2);

float tMin = 1e3, tMax = -1e3, hMin = 1e3, hMax = -1e3;
float history[30];               // 30 samples x 20 s = 10 min trend window
uint8_t histIdx = 0, histCount = 0;

float dewPointC(float t, float rh) {
  const float a = 17.62, b = 243.12;          // Magnus coefficients
  float g = log(rh / 100.0) + a * t / (b + t);
  return b * g / (a - g);
}

const char *trend() {
  if (histCount < 30) return "--";
  float oldest = history[histIdx];             // ring buffer: next slot is oldest
  float newest = history[(histIdx + 29) % 30];
  float d = newest - oldest;
  return d > 0.3 ? "up" : (d < -0.3 ? "dn" : "==");
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_PAGE_BTN, INPUT_PULLUP);
  dht.begin();
  lcd.init();
  lcd.backlight();
  lcd.print("Weather Station");
  Serial.println(F("time_ms,temp_c,rh_pct,dew_point_c,heat_index_c"));
}

void loop() {
  static unsigned long lastRead = 0, lastHist = 0;
  static uint8_t page = 0;
  static bool lastBtn = HIGH;

  bool btn = digitalRead(PIN_PAGE_BTN);
  if (btn == LOW && lastBtn == HIGH) page ^= 1;   // toggle page on press
  lastBtn = btn;

  if (millis() - lastRead < 2000) return;        // DHT22 max rate 0.5 Hz
  lastRead = millis();

  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (isnan(t) || isnan(h)) {
    lcd.clear();
    lcd.print("Sensor error");
    Serial.println(F("# read error"));
    return;
  }
  float dp = dewPointC(t, h);
  float hi = dht.computeHeatIndex(t, h, false);
  tMin = min(tMin, t); tMax = max(tMax, t);
  hMin = min(hMin, h); hMax = max(hMax, h);
  if (millis() - lastHist >= 20000 || histCount == 0) {
    lastHist = millis();
    history[histIdx] = t;
    histIdx = (histIdx + 1) % 30;
    if (histCount < 30) histCount++;
  }

  lcd.clear();
  if (page == 0) {
    lcd.print("T "); lcd.print(t, 1); lcd.print("C  "); lcd.print(trend());
    lcd.setCursor(0, 1);
    lcd.print("RH "); lcd.print(h, 0); lcd.print("% DP "); lcd.print(dp, 1);
  } else {
    lcd.print("T "); lcd.print(tMin, 1); lcd.print("-"); lcd.print(tMax, 1);
    lcd.setCursor(0, 1);
    lcd.print("H "); lcd.print(hMin, 0); lcd.print("-"); lcd.print(hMax, 0);
    lcd.print(" HI "); lcd.print(hi, 0);
  }
  Serial.print(millis()); Serial.print(',');
  Serial.print(t, 1); Serial.print(','); Serial.print(h, 1); Serial.print(',');
  Serial.print(dp, 1); Serial.print(','); Serial.println(hi, 1);
}
