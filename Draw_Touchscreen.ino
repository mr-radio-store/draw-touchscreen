/*
Draw figure with touch screen 

TFT LCD Pins (using Adafruit_TFTLCD library):
TFT Pin	Arduino Pin	Description
LCD_CS	A3	Chip Select (TFT SPI control)
LCD_CD	A2	Command/Data
LCD_WR	A1	Write
LCD_RD	A0	Read
LCD_RESET	A4	Reset
*/

#include <Adafruit_GFX.h>
#include <Adafruit_TFTLCD.h>
#include <TouchScreen.h>

// Colors
#define BLACK   0x0000
#define WHITE   0xFFFF

// Touchscreen pins
#define YP A1
#define XM A2
#define YM 7
#define XP 6

// Calibration (adjust if needed)
#define TS_MINX 100
#define TS_MAXX 920
#define TS_MINY 70
#define TS_MAXY 900

// Pressure range
#define MINPRESSURE 10
#define MAXPRESSURE 1000

// TFT pins
#define LCD_CS A3
#define LCD_CD A2
#define LCD_WR A1
#define LCD_RD A0
#define LCD_RESET A4

TouchScreen ts = TouchScreen(XP, YP, XM, YM, 300);
Adafruit_TFTLCD tft(LCD_CS, LCD_CD, LCD_WR, LCD_RD, LCD_RESET);

// Previous coordinates
int prevX = -1, prevY = -1;

void setup() {
  Serial.begin(9600);
  uint16_t ID = tft.readID();
  Serial.print("TFT ID = 0x"); Serial.println(ID, HEX);
  tft.begin(ID);
  tft.setRotation(1);
  tft.fillScreen(BLACK);
  tft.setCursor(10, 10);
  tft.setTextColor(WHITE); tft.setTextSize(2);
  tft.print("Touch to draw");
}

void loop() {
  TSPoint p = ts.getPoint();

  // Restore pinMode for TFT
  pinMode(XM, OUTPUT);
  pinMode(YP, OUTPUT);

  if (p.z > MINPRESSURE && p.z < MAXPRESSURE) {
    int x = map(p.x, TS_MINX, TS_MAXX, 0, tft.width());
    int y = map(p.y, TS_MINY, TS_MAXY, 0, tft.height());

    x = constrain(x, 0, tft.width() - 1);
    y = constrain(y, 0, tft.height() - 1);

    if (prevX != -1 && prevY != -1) {
      tft.drawLine(prevX, prevY, x, y, WHITE);
    } else {
      tft.fillCircle(x, y, 2, WHITE);
    }

    prevX = x;
    prevY = y;
  } else {
    prevX = -1;
    prevY = -1;
  }
}
