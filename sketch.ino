/*
  SMART IRRIGATION IoT SYSTEM - ESP32 (Wokwi)

  Branchements :
    Potentiometre (humidite du sol simulee) -> GPIO34
    DHT22 (temperature / humidite air)      -> GPIO4
    LCD 16x2 I2C (0x27)                     -> SDA = GPIO21, SCL = GPIO22
    Module relais (pompe)                   -> GPIO26
    LED rouge (sol sec / pompe ON)          -> GPIO25
    LED verte (sol OK / pompe OFF)          -> GPIO27
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// ---------- Broches ----------
#define PIN_SOIL   34
#define PIN_DHT    4
#define PIN_RELAY  26
#define PIN_LED_R  25
#define PIN_LED_G  27

#define DHTTYPE DHT22

// ---------- Seuils d'irrigation ----------
const int SEUIL_ON  = 35;   // % : en dessous -> irrigation ON
const int SEUIL_OFF = 55;   // % : au dessus  -> irrigation OFF (hysteresis)

// ---------- Objets ----------
DHT dht(PIN_DHT, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

bool pompeActive = false;
unsigned long dernierAffichage = 0;
const unsigned long INTERVALLE = 2000; // ms

void setup() {
  Serial.begin(115200);

  pinMode(PIN_RELAY, OUTPUT);
  pinMode(PIN_LED_R, OUTPUT);
  pinMode(PIN_LED_G, OUTPUT);
  digitalWrite(PIN_RELAY, LOW);
  digitalWrite(PIN_LED_R, LOW);
  digitalWrite(PIN_LED_G, LOW);

  analogReadResolution(12); // 0 - 4095

  dht.begin();

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("SMART IRRIGATION");
  lcd.setCursor(0, 1);
  lcd.print("   IoT SYSTEM   ");
  delay(2000);
  lcd.clear();
}

void loop() {
  if (millis() - dernierAffichage < INTERVALLE) return;
  dernierAffichage = millis();

  // --- Lecture humidite du sol (potentiometre) ---
  int brut = analogRead(PIN_SOIL);
  int humSol = map(brut, 0, 4095, 0, 100);
  humSol = constrain(humSol, 0, 100);

  // --- Lecture DHT22 ---
  float temp = dht.readTemperature();
  float humAir = dht.readHumidity();

  // --- Logique d'irrigation avec hysteresis ---
  if (humSol < SEUIL_ON) {
    pompeActive = true;
  } else if (humSol > SEUIL_OFF) {
    pompeActive = false;
  }

  digitalWrite(PIN_RELAY, pompeActive ? HIGH : LOW);
  digitalWrite(PIN_LED_R, pompeActive ? HIGH : LOW);
  digitalWrite(PIN_LED_G, pompeActive ? LOW : HIGH);

  // --- Affichage LCD ---
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Sol:");
  lcd.print(humSol);
  lcd.print("% ");
  lcd.print(pompeActive ? "POMPE ON " : "POMPE OFF");

  lcd.setCursor(0, 1);
  if (isnan(temp) || isnan(humAir)) {
    lcd.print("Erreur DHT22");
  } else {
    lcd.print("T:");
    lcd.print(temp, 1);
    lcd.print("C H:");
    lcd.print(humAir, 0);
    lcd.print("%");
  }

  // --- Moniteur serie ---
  Serial.println("--------------------------");
  Serial.print("Humidite sol : "); Serial.print(humSol); Serial.println(" %");
  if (!isnan(temp) && !isnan(humAir)) {
    Serial.print("Temperature  : "); Serial.print(temp); Serial.println(" C");
    Serial.print("Humidite air : "); Serial.print(humAir); Serial.println(" %");
  } else {
    Serial.println("Erreur lecture DHT22");
  }
  Serial.print("Pompe        : "); Serial.println(pompeActive ? "ON" : "OFF");
}