// Thu vien: "GFX Library for Arduino" va "JPEGDEC"
#include <Arduino_GFX_Library.h>
#include <JPEGDEC.h>
#include "video.h"

// SUA CHAN CHO DUNG MACH CUA BAN
#define TFT_MOSI 11
#define TFT_SCK  12
#define TFT_CS   10
#define TFT_DC    9
#define TFT_RST   8
#define TFT_BL    7

Arduino_DataBus *bus = new Arduino_ESP32SPI(TFT_DC, TFT_CS, TFT_SCK, TFT_MOSI, GFX_NOT_DEFINED);
// ST7789 170x320, xoay ngang
Arduino_GFX *gfx = new Arduino_ST7789(bus, TFT_RST, 1, true, 170, 320, 35, 0, 35, 0);
JPEGDEC jpeg;

int drawBlock(JPEGDRAW *p) {
  gfx->draw16bitRGBBitmap(p->x, p->y, p->pPixels, p->iWidth, p->iHeight);
  return 1;
}

void setup() {
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);
  gfx->begin(40000000);
  gfx->fillScreen(0x0000);
}

void loop() {
  size_t start = 0;
  for (size_t i = 0; i + 1 < video_len; i++) {
    if (video_data[i] == 0xFF && video_data[i + 1] == 0xD9) {  // het 1 khung
      uint32_t t = millis();
      size_t len = i + 2 - start;
      if (jpeg.openFLASH((uint8_t *)video_data + start, len, drawBlock)) {
        jpeg.decode(0, 0, 0);
        jpeg.close();
      }
      uint32_t used = millis() - t;
      if (used < 1000 / VIDEO_FPS) delay(1000 / VIDEO_FPS - used);
      start = i + 2;
      i++;
    }
  }
}
