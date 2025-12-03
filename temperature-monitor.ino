#include <OneWire.h>
#include <DallasTemperature.h>

#include "RTClib.h"

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// DS18B20 датчик температуры
#define ONE_WIRE_BUS 3  // подключаем на D3, для другого пина поменять значение
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

// DS3231 датчик времени
RTC_DS3231 rtc;

// SSD1306 OLED дисплей
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire);

void setup() {
  Serial.begin(9600);

  // Старт датчика температуры
  sensors.begin();

  // Старт датчика времени
  if (!rtc.begin()) {
    Serial.println("DS3231 not found");
    while (true)
      ;
  }

  if (rtc.lostPower()) {
    Serial.println("Setting time...");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));  // установить время ПК
  }

  // Старт дисплея
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 not found");
    while (true)
      ;
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(12, 22);
  display.println("Init...");
  display.display();

  // Задержка
  delay(1000);
}

void loop() {
  sensors.requestTemperatures();
  float t = sensors.getTempCByIndex(0);

  Serial.print("Temperature: ");
  Serial.print(t);
  Serial.println(" C");

  // Вывод на OLED
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(0, 0);
  display.print("Temp:");
  display.setCursor(0, 30);
  display.setTextSize(3);
  display.print(t, 1);  // 1 знак после запятой
  display.print(" C");

  display.display();

  // Вывод времени
  DateTime now = rtc.now();

  Serial.print(now.year(), DEC);
  Serial.print('/');
  Serial.print(now.month(), DEC);
  Serial.print('/');
  Serial.print(now.day(), DEC);
  Serial.print(' ');
  Serial.print(now.hour(), DEC);
  Serial.print(':');
  Serial.print(now.minute(), DEC);
  Serial.print(':');
  Serial.print(now.second(), DEC);
  Serial.println();

  // Задержка
  delay(1000);
}