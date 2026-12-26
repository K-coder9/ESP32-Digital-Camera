#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include "esp_camera.h"
#include <SPI.h>

#define SWITCH_PIN 1
//camera switch flag
int buttonPressed = 0;
//interrupt to manage the switch pin


void setup() {
  //initialize SPI communication between esp32 and TFT display
  SPI.begin(7,9,8,4); //SCK, MISO, MOSI, CS

}

void loop() {
  // put your main code here, to run repeatedly:
  //get the camera to display on the TFT screen 
  // use camera_init
    
}

// put function definitions here:
void snap_photo(void){
  if(digitalRead(SWITCH_PIN)==HIGH){
    buttonPressed = 1;
  }
  else {
    buttonPressed = 0;
  }
}