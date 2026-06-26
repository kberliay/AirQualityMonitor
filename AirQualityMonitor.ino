/*
 * This program runs an air quality monitor
 * using an Arduino MKR Zero, Nicla Sense ENV,
 * LED, Buzzer, and 7 pin OLED display
 * 
 * @author Kanstantsin Berliayeu <kberliay@uwo.ca>
 *
*/


//include libraries 
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "NiclaSenseEnv.h"

// define constants
const int buzzer = 7; 
const int LED = 6;
const int badCo2 = 600;
const int badAir = 3;

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_MOSI 4 
#define OLED_CLK  5 
#define OLED_DC   2
#define OLED_CS   10
#define OLED_RESET 3

NiclaSenseEnv device;//initialize Nicla Sense ENV 


Adafruit_SSD1306 display( //Initialize OLED display
  SCREEN_WIDTH, SCREEN_HEIGHT,
  OLED_MOSI, OLED_CLK,
  OLED_DC, OLED_RESET, OLED_CS
);



/*
* function that displays nicla stats to oled monitor 
* @param air The air quality value obtained from Nicla Sense ENV
* @param co2 The co2 concentration obtained from Nicla Sense ENV
* @param eth The ethanol concentration obtained from Nicla Sense ENV
* @param tvoc The TVOC concentration obtained from Nicla Sense ENV
*/
void displayStats(float air, float co2, float eth, float tvoc)
{

  static int screen = 0;
  static unsigned long lastSwitch = 0;


  if (millis() - lastSwitch > 2000) {
    screen = (screen + 1) % 4;
    lastSwitch = millis();
  }

  display.clearDisplay();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 20);

  switch(screen) { //display all the values
    case 1:
      display.print("CO2:");
      display.setCursor(0, 40);
      display.print(co2, 2);
      display.print(" ppm");
      break;

    case 2:
      display.print("Air Index:");
      display.setCursor(0, 40);
      display.print(air, 2);
      break;

    case 3:
      display.print("Ethanol:");
      display.setCursor(0, 40);
      display.print(eth, 2);
      display.print(" ppm");
      
      break;

    case 4:
      display.print("TVOC:");
      display.setCursor(0, 40);
      display.print(tvoc, 2);
      break;
  }

  display.display();
}

//setup function to initialize arduino
void setup() {
  device.begin();  

  if (!display.begin(SSD1306_SWITCHCAPVCC)) {
    while (true);

  }

  pinMode(buzzer, OUTPUT);
  pinMode(LED, OUTPUT);
}

//loop function
void loop() {
  auto airQualitySensor = device.indoorAirQualitySensor();

  float co2 = airQualitySensor.CO2();
  float air = airQualitySensor.airQuality();
  float tvoc = airQualitySensor.TVOC();
  float ethanol = airQualitySensor.ethanol();

  //print values to serial monitor to verify
  Serial.print("- CO2 (ppm): ");
  Serial.println(airQualitySensor.CO2());
  Serial.print("- Indoor air quality value: ");
  Serial.println(airQualitySensor.airQuality());
  Serial.print("- Ethanol (ppm): ");
  Serial.println(airQualitySensor.ethanol());

  displayStats(air, co2, ethanol, tvoc);//send values to OLED
  

  if (co2 > badCo2 || air > badAir) {//trigger alarm system if threshold is met
    tone(buzzer, 5000);
    digitalWrite(LED, HIGH);

    delay(1000);

    noTone(buzzer);
    digitalWrite(LED, LOW);  

    delay(1000);
  }
  delay(1000);
}