#include <Wire.h> //konekcija preko protokola za ekran
#include <Adafruit_GFX.h> //ekran crtanje
#include <Adafruit_SSD1306.h> //ekran rad
#include <Bounce2.h> //tasteri
#include "animacije.h"

#define SCREEN_I2C_ADDR 0x3C
#define SCREEN_WIDTH 128 
#define SCREEN_HEIGHT 64
#define OLED_RST_PIN -1

Adafruit_SSD1306 display(128, 64, &Wire, OLED_RST_PIN);

#define BTN_Hrani 2 //vezivanje tastera za odredjen pin
#define BTN_Cisti 3
#define BTN_Mazi 4

Bounce dugmeHrani = Bounce();
Bounce dugmeCisti = Bounce();
Bounce dugmeMazi = Bounce();

int glad = 100; // 0=sit 100=mnogo gladan
int paznja = 100; // 0=usamljen 100=maza
int cistoca = 100; // 0=prljav 100=cistunac
int sreca = 100; // zavisi od sva tri faktora

unsigned long lastUpdate = 0;  //zapostavljen dugo
const unsigned long interval = 8000; //parametri opadaju, ili rastu (glad) svakih 8 sec



void setup(){
  pinMode(BTN_Hrani, INPUT_PULLUP);
  pinMode(BTN_Cisti, INPUT_PULLUP);
  pinMode(BTN_Mazi, INPUT_PULLUP);

  dugmeHrani.attach(BTN_Hrani);
  dugmeHrani.interval(50);

  dugmeCisti.attach(BTN_Cisti);
  dugmeCisti.interval(50);

  dugmeMazi.attach(BTN_Mazi);
  dugmeMazi.interval(50);

  Serial.begin(9600);
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_I2C_ADDR)) {
    Serial.println(F("SSD1306 allocation failed"));
  }
  display.clearDisplay();
  display.display();
}

void racunsrece(){
  sreca = (paznja*0.4)+(cistoca*0.3)+((100 - glad)*0.3);  //glad je jedinstvena jer kad ona raste sreca opada
  if (sreca >= 100){
    sreca = 100;
  }                   //ogranicenja za vrednost srece
  if (sreca <= 0){
    sreca = 0;
  }
}

void loop(){
  
  dugmeHrani.update();
  dugmeCisti.update();
  dugmeMazi.update();
  
  if(millis() - lastUpdate > interval){
    lastUpdate = millis();
    glad += 5;  //glad raste
    cistoca -= 3;   //cistoca opada
    paznja -= 3;    //paznja opada
    //ogranicenja
    if(glad > 100) glad = 100;
    if(cistoca < 0) cistoca = 0;
    if(paznja < 0) paznja = 0;

    racunsrece();
  }
// sta se desi kad se klikne taster
  if (dugmeHrani.fell()) {
    glad -=30;
    if(glad < 0) glad = 0;
    prikaziCute();
    racunsrece();
  }
  if (dugmeCisti.fell()){
    cistoca += 30;
    if(cistoca > 100) cistoca = 100;
    prikaziCute();
    racunsrece();
  }

  if (dugmeMazi.fell()){
    paznja += 25;
    if(paznja > 100) paznja = 100;
    prikaziCute();
    racunsrece();
  }
   if (sreca > 70) {
    prikaziSrecan();
  } else if (sreca > 40) {
    prikaziPoker();
  } else {
    prikaziTuzan();
  }

}

