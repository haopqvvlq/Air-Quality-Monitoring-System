// ======================= BLYNK CONFIG =======================
#define BLYNK_TEMPLATE_ID "TMPL6h2I-nf2Y"
#define BLYNK_TEMPLATE_NAME "QUAN TRẮC"
#define BLYNK_AUTH_TOKEN "gcG-v9gIlkiZCarXbCLl9Cumf13oqxCh"
#define BLYNK_PRINT Serial

#include <HTTPClient.h>
#include "Display.h"
#include <DHT.h>
#include <BlynkSimpleEsp32.h>
#include <WiFiManager.h>
#include <Preferences.h>
#include <GP2YDustSensor.h>

BlynkTimer timer;
Preferences prefs;
WiFiManager wifiManager;

String googleScriptURL = "https://script.google.com/macros/s/AKfycbxxxx/exec";

// ======================= SENSOR =======================
const uint8_t SHARP_LED_PIN = 33;
const uint8_t SHARP_VO_PIN = 32;
GP2YDustSensor dustSensor(GP2YDustSensorType::GP2Y1010AU0F, SHARP_LED_PIN, SHARP_VO_PIN);

#define CO2_PIN 35
#define DHTPIN 15
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ======================= BUTTON =======================
#define BTN_MODE 13
#define BTN_UP 12
#define BTN_DOWN 14
#define BTN_ENTER 27
#define BUZZER 26

// ======================= SCREEN =======================
enum Screen { SCREEN_MAIN = 0,
              SCREEN_WIFI,
              SCREEN_THRESHOLD };
Screen currentScreen = SCREEN_MAIN;
Screen lastScreen = SCREEN_MAIN;

// ======================= STATE =======================
bool editMode = false;
uint8_t cursor = 0;

// ======================= THRESHOLD =======================
float th_pm25 = 35.0, th_temp = 30.0, th_humi = 70.0, th_co2 = 1000;
float pm25, temp, humi, co2;

// ======================= SETUP =======================
void setup() {
  Serial.begin(115200);
  loadThresholdFromFlash();

  pinMode(BTN_MODE, INPUT_PULLUP);
  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_ENTER, INPUT_PULLUP);
  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  TFT_setup();
  WiFi_config();
  Blynk.begin(BLYNK_AUTH_TOKEN, WiFi.SSID().c_str(), WiFi.psk().c_str());

  Blynk.virtualWrite(V4, th_pm25);
  Blynk.virtualWrite(V5, th_temp);
  Blynk.virtualWrite(V6, th_humi);
  Blynk.virtualWrite(V7, th_co2);
  timer.setInterval(60000, sendToCloud);

  drawMainScreen();
  dht.begin();
  dustSensor.begin();
}

// ======================= LOOP =======================
void loop() {
  handleButtons();

  // đọc cảm biến
  pm25 = dustSensor.getDustDensity();
  temp = dht.readTemperature();
  humi = dht.readHumidity();
  co2 = analogRead(CO2_PIN);

  // đổi màn → vẽ lại
  if (currentScreen != lastScreen) {
    tft.fillScreen(ST77XX_BLACK);
    switch (currentScreen) {
      case SCREEN_MAIN: drawMainScreen(); break;
      case SCREEN_WIFI: drawWifiScreen(); break;
      case SCREEN_THRESHOLD: drawThresholdScreen(); break;
    }
    lastScreen = currentScreen;
  }

  if (currentScreen == SCREEN_MAIN) Display_Data(tft, pm25, temp, humi, co2);

  Check_Warning();

  Blynk.run();
  timer.run();
  delay(80);
}

// ======================= CHECK WARNING SYSTEMS =======================
void Check_Warning() {
  // cảnh báo Blynk
  if ((pm25 > th_pm25) || (temp > th_temp) || (humi > th_humi) || (co2 > th_co2)) {
    digitalWrite(BUZZER, HIGH);
  } else digitalWrite(BUZZER, LOW);
  if (pm25 > th_pm25) Blynk.logEvent("canh_bao", "Cảnh báo: bụi PM2.5 vượt ngưỡng!");
  if (temp > th_temp) Blynk.logEvent("canh_bao", "Cảnh báo: nhiệt độ vượt ngưỡng!");
  if (humi > th_humi) Blynk.logEvent("canh_bao", "Cảnh báo: độ ẩm vượt ngưỡng!");
  if (co2 > th_co2) Blynk.logEvent("canh_bao", "Cảnh báo: khí CO2 vượt ngưỡng!");
}

// ======================= BUTTON HANDLE =======================
void handleButtons() {
  // MODE → đổi màn
  if (digitalRead(BTN_MODE) == LOW) {
    beep();
    while (digitalRead(BTN_MODE) == LOW)
      ;
    currentScreen = (Screen)((currentScreen + 1) % 3);
    editMode = false;
    cursor = 0;
  }

  // ENTER → vào / thoát chỉnh
  if (digitalRead(BTN_ENTER) == LOW) {
    beep();
    while (digitalRead(BTN_ENTER) == LOW)
      ;
    if (currentScreen == SCREEN_WIFI) {
      tft.fillScreen(ST77XX_BLACK);
      tft.setCursor(10, 40);
      tft.setTextColor(ST77XX_RED);
      tft.println("RESETTING WIFI...");
      delay(1000);
      WiFi.disconnect(true, true);
      ESP.restart();
    } else editMode = !editMode;
  }

  if (currentScreen == SCREEN_THRESHOLD) {
    drawEditStatus();
    handleThresholdButtons();
  }
}

// ======================= THRESHOLD BUTTON =======================
void handleThresholdButtons() {
  if (!editMode) {
    if (digitalRead(BTN_UP) == LOW) {
      beep();
      while (digitalRead(BTN_UP) == LOW)
        ;
      cursor = (cursor + 3) % 4;
      drawThresholdScreen();
    }
    if (digitalRead(BTN_DOWN) == LOW) {
      beep();
      while (digitalRead(BTN_DOWN) == LOW)
        ;
      cursor = (cursor + 1) % 4;
      drawThresholdScreen();
    }
  } else {
    if (digitalRead(BTN_UP) == LOW) {
      beep();
      while (digitalRead(BTN_UP) == LOW)
        ;
      adjustThreshold(1);
    }
    if (digitalRead(BTN_DOWN) == LOW) {
      beep();
      while (digitalRead(BTN_DOWN) == LOW)
        ;
      adjustThreshold(-1);
    }
  }
}

// ======================= ADJUST VALUE =======================
void adjustThreshold(int dir) {
  switch (cursor) {
    case 0:
      th_pm25 += dir;
      Blynk.virtualWrite(V4, th_pm25);
      break;
    case 1:
      th_temp += dir * 0.5;
      Blynk.virtualWrite(V5, th_temp);
      break;
    case 2:
      th_humi += dir;
      Blynk.virtualWrite(V6, th_humi);
      break;
    case 3:
      th_co2 += dir * 50;
      Blynk.virtualWrite(V7, th_co2);
      break;
  }
  saveThresholdToFlash();
  drawThresholdScreen();
}

// ======================= FLASH =======================
void loadThresholdFromFlash() {
  prefs.begin("threshold", true);
  th_pm25 = prefs.getFloat("pm25", 35.0);
  th_temp = prefs.getFloat("temp", 30.0);
  th_humi = prefs.getFloat("humi", 70.0);
  th_co2 = prefs.getFloat("co2", 1000);
  prefs.end();
  Serial.println("Loaded threshold from FLASH");
}

void saveThresholdToFlash() {
  prefs.begin("threshold", false);
  prefs.putFloat("pm25", th_pm25);
  prefs.putFloat("temp", th_temp);
  prefs.putFloat("humi", th_humi);
  prefs.putFloat("co2", th_co2);
  prefs.end();
  Serial.println("Saved threshold to FLASH");
}

// ======================= UTILS =======================
void beep() {
  digitalWrite(BUZZER, HIGH);
  delay(100);
  digitalWrite(BUZZER, LOW);
}

void WiFi_config() {
  wifiManager.setConfigPortalTimeout(60);
  bool res = wifiManager.autoConnect("IOT QUAN TRẮC", "");

  tft.fillScreen(ST77XX_BLACK);
  tft.setTextSize(1);
  tft.setTextColor(ST77XX_WHITE);
  tft.setCursor(10, 30);

  if (!res) {
    Serial.println("Failed to connect");
    tft.println("MAT WIFI");
    delay(1500);
    ESP.restart();
  } else {
    Serial.println("Connected");
    tft.println("WIFI CONNECT OK");
    delay(1000);
  }
}

// ======================= BLYNK =======================
void sendToBlynk() {
  Blynk.virtualWrite(V0, pm25);
  Blynk.virtualWrite(V1, temp);
  Blynk.virtualWrite(V2, humi);
  Blynk.virtualWrite(V3, co2);
  Serial.println("Da gui len Blynk");
}

void sendToGoogleSheet() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Mat WiFi");
    return;
  }

  HTTPClient http;

  String url = googleScriptURL +
               "?pm25=" + String(pm25, 2) +
               "&temp=" + String(temp, 1) +
               "&humi=" + String(humi, 1) +
               "&co2=" + String(co2, 0);

  http.begin(url);
  int httpCode = http.GET();

  Serial.print("HTTP Code: ");
  Serial.println(httpCode);

  if (httpCode == 200) {
    Serial.println("Gui thanh cong!");
  } else {
    Serial.println("Gui that bai!");
  }

  http.end();
}

void sendToCloud() {
  sendToBlynk();        // giữ nguyên Blynk
  sendToGoogleSheet();  // thêm Google Sheet
}

BLYNK_WRITE(V4) {
  th_pm25 = param.asInt();
  Serial.print("th_pm25: ");
  Serial.println(th_pm25);
}
BLYNK_WRITE(V5) {
  th_temp = param.asInt();
  Serial.print("th_temp: ");
  Serial.println(th_temp);
}
BLYNK_WRITE(V6) {
  th_humi = param.asInt();
  Serial.print("th_humi: ");
  Serial.println(th_humi);
}
BLYNK_WRITE(V7) {
  th_co2 = param.asInt();
  Serial.print("th_co2: ");
  Serial.println(th_co2);
}
