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
#define OLED_ADDR 0x3C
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
    while (true);
  }

  if (rtc.lostPower()) {
    Serial.println("Setting time...");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));  // установить время ПК
  }

  // Старт дисплея
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("SSD1306 not found");
    while (true);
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
  // Вывод температуры в консоль
  sensors.requestTemperatures();
  float t = sensors.getTempCByIndex(0);
  Serial.print("Temperature: ");
  Serial.print(t);
  Serial.println(" C");

  // Вывод времени в консоль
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

  // Вывод всего на OLED
  display.clearDisplay();

  display.setCursor(10, 10);
  display.setTextSize(1);
  if (now.day() < 10) display.print('0');
  display.print(now.day(), DEC);
  display.print('.');
  if (now.month() < 10) display.print('0');
  display.print(now.month(), DEC);
  display.print('.');
  display.print(now.year(), DEC);
  display.print("   ");
  if (now.hour() < 10) display.print('0');
  display.print(now.hour(), DEC);
  display.print(':');
  if (now.minute() < 10) display.print('0');
  display.print(now.minute(), DEC);

  display.setCursor(10, 35);
  display.setTextSize(3);
  display.print(t, 1);  // 1 знак после запятой
  display.print(" C");
  display.display();

  // Задержка
  delay(1000);
}