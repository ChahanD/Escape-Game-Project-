#include <esp_now.h>
#include <WiFi.h>
#include <Wire.h>
#include <VL53L0X.h>
#include <TFT_eSPI.h>
#include <SPI.h>

int but1 = 21;
int but2 = 22;
int but3 = 17;
int but4 = 2;

TFT_eSPI tft = TFT_eSPI();
void setup() {
  // put your setup code here, to run once:
  pinMode(but1,INPUT);
  pinMode(but2,INPUT);
  pinMode(but3,INPUT);
  pinMode(but4,INPUT);
  tft.init();
  tft.fillScreen(TFT_BLACK);

}

void loop() {
  // put your main code here, to run repeatedly:
    if (digitalRead(but1)==HIGH){
        tft.fillScreen(TFT_BLUE);
    }
    else if (digitalRead(but2)==HIGH){
        tft.fillScreen(TFT_RED);

    }
    else if (digitalRead(but3)==HIGH){
        tft.fillScreen(TFT_GREEN);

    }
    else if (digitalRead(but4)==HIGH){
        tft.fillScreen(TFT_YELLOW);

    }
    else{
      tft.fillScreen(TFT_BLACK);
    }

}
