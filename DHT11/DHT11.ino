#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <DHT.h>

#define TFT_CS   15
#define TFT_DC    2
#define TFT_RST  -1
#define TFT_MOSI 13
#define TFT_SCLK 14
#define TFT_MISO 12
#define TFT_BL   21   // Backlight

#define DHTPIN   22   // IO22
#define DHTTYPE  DHT11
DHT dht(DHTPIN, DHTTYPE);

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);                   // <<< critical for visibility

  SPI.begin(TFT_SCLK, TFT_MISO, TFT_MOSI, TFT_CS);
  tft.begin();
  tft.setRotation(1);
  tft.fillScreen(ILI9341_BLACK);

  dht.begin();

  // Title
  tft.fillRect(0, 0, tft.width(), 30, ILI9341_DARKCYAN);
  tft.setTextColor(ILI9341_CYAN, ILI9341_DARKCYAN);
  tft.setTextSize(2);
  tft.setCursor(8, 8);
  tft.print("DHT11 @ IO22");
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  // Clear content area
  tft.fillRect(0, 30, tft.width(), tft.height()-30, ILI9341_BLACK);

  tft.setTextSize(3);
  if (isnan(h) || isnan(t)) {
    tft.setTextColor(ILI9341_RED, ILI9341_BLACK);
    tft.setCursor(10, 70);
    tft.print("Sensor read error");
  } else {
    tft.setTextColor(ILI9341_WHITE, ILI9341_BLACK);
    tft.setCursor(10, 70);
    tft.print("Temp: "); tft.print(t, 1); tft.print(" C");

    tft.setCursor(10, 120);
    tft.print("Hum : "); tft.print((int)h); tft.print(" %");
  }

  delay(2000);
}
