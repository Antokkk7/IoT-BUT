#include <M5Unified.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include "secrets.h"

// Config
const char* ssid = WIFI_SSID;
const char* password = WIFI_PASSWORD; // il faut faire un include/secret.h avec le SSID et mdp + partage de co en 2,4Ghz

const char* meteoUrl = "http://api.open-meteo.com/v1/forecast?latitude=43.60&longitude=1.44&current=temperature_2m&timezone=Europe/Paris";

const unsigned long WIFI_CHECK_INTERVAL = 5000;
const unsigned long REQUEST_INTERVAL    = 60000;

const int HEADER_HEIGHT = 80;
const uint16_t NOTE_DO = 262;
const uint16_t NOTE_RE = 294;
const uint32_t NOTE_DURATION = 200;


unsigned long lastWifiCheck = 0;
unsigned long lastRequest = 0;

// Connexion WiFi
void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.printf("Connexion a %s", ssid);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.printf("Connecte au reseau : %s\n", WiFi.SSID().c_str());
  Serial.printf("IP locale : %s\n", WiFi.localIP().toString().c_str());
}

// HTTP simple
void httpTest(const char* url) {
  HTTPClient http;
  http.begin(url);
  int httpCode = http.GET();
  Serial.printf("GET %s -> code %d\n", url, httpCode);
  if (httpCode < 0) {
    Serial.println(http.errorToString(httpCode));
  }
  http.end();
}

// Piano
void drawPiano() {
  int w = M5.Display.width() / 2;
  int h = M5.Display.height() - HEADER_HEIGHT;

  M5.Display.fillRect(0, HEADER_HEIGHT, w, h, TFT_BLUE);
  M5.Display.fillRect(w, HEADER_HEIGHT, w, h, TFT_RED);

  M5.Display.setTextDatum(middle_center);
  M5.Display.setTextSize(3);
  M5.Display.setTextColor(TFT_WHITE);
  M5.Display.drawString("DO", w / 2,     HEADER_HEIGHT + h / 2);
  M5.Display.drawString("RE", w + w / 2, HEADER_HEIGHT + h / 2);
  M5.Display.setTextDatum(top_left);  // on remet l'ancrage par defaut
}

// Recup et affichage de la meteo
void fetchWeather() {
  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;
  http.begin(meteoUrl);
  int httpCode = http.GET();
  Serial.printf("Code HTTP : %d\n", httpCode);

  M5.Display.fillRect(0, 0, M5.Display.width(), HEADER_HEIGHT, TFT_BLACK);
  M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
  M5.Display.setCursor(0, 0);
  M5.Display.setTextSize(1);
  M5.Display.printf("Code HTTP : %d\n", httpCode);

  if (httpCode == HTTP_CODE_OK) {
    String payload = http.getString();
    Serial.println(payload);
    M5.Display.println(payload);
  } else if (httpCode < 0) {
    Serial.println(http.errorToString(httpCode));
  }
  http.end();

  drawPiano();
}


// Tactile
void handleTouch() {
  auto t = M5.Touch.getDetail();
  if (!t.wasPressed()) return;

  Serial.printf("Touche : x=%d y=%d\n", t.x, t.y);

  if (t.y < HEADER_HEIGHT) return;

  if (t.x < M5.Display.width() / 2) {
    Serial.println("Gauche");
    M5.Speaker.tone(NOTE_DO, NOTE_DURATION);
  } else {
    Serial.println("Droite");
    M5.Speaker.tone(NOTE_RE, NOTE_DURATION);
  }
}

// setup / loop
void setup(void) {
  auto cfg = M5.config();
  M5.begin(cfg);
  Serial.begin(115200);

  M5.Display.setRotation(1);
  M5.Speaker.setVolume(128);  // 0 a 255

  M5.Display.setTextSize(2);
  M5.Display.println("Connexion WiFi...");
  connectWiFi();
  M5.Display.printf("SSID : %s\n", WiFi.SSID().c_str());
  M5.Display.printf("IP : %s\n", WiFi.localIP().toString().c_str());
  delay(1500);

  httpTest("http://example.com");

  M5.Display.fillScreen(TFT_BLACK);
  drawPiano();
  fetchWeather();
  lastRequest = millis();
}

void loop(void) {
  M5.update();  // obligatoire pour lire le tactile

  // Verif du WiFi toutes les 5s
  if (millis() - lastWifiCheck >= WIFI_CHECK_INTERVAL) {
    lastWifiCheck = millis();
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("WiFi perdu, reconnexion...");
      connectWiFi();
    }
  }

  // Meteo toutes les 60s
  if (millis() - lastRequest >= REQUEST_INTERVAL) {
    lastRequest = millis();
    fetchWeather();
  }

  handleTouch();
}