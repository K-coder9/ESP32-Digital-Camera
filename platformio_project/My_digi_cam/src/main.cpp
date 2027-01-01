#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include "esp_camera.h"
#include <SPI.h>

#include "board_config.h"
#define SWITCH_PIN 1
//camera switch flag
int buttonPressed = 0;
//interrupt to manage the switch pin
esp_err_t err ;
int psramFound_val = 0;

void setup() {
  //initialize SPI communication between esp32 and TFT display
  //initialise serial monitor 
  Serial.begin(115200);
  delay(3000);// to print out the camera initalisation error messag
  SPI.begin(7,9,8,4); //SCK, MISO, MOSI, CS

  camera_config_t config;
  memset(&config, 0, sizeof(camera_config_t));
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.frame_size = FRAMESIZE_QVGA; //lower resolution than UXGA for faster processing
  config.pixel_format = PIXFORMAT_JPEG;  // for streaming
  //config.pixel_format = PIXFORMAT_RGB565; // for face detection/recognition
  config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
  config.fb_location = CAMERA_FB_IN_PSRAM;
  config.jpeg_quality = 12;
  config.fb_count = 1;
  config.jpeg_buffer_size = 0;
  //initialise the camera
  // camera init
  err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err);
    return;
  }
  delay(1000);

}

void loop() {
  // put your main code here, to run repeatedly:
  //get the camera to display on the TFT screen 
  //CHECK CAMERA Initialisation: 
  Serial.printf("Camera init failed with error 0x%x", err);
  psramFound_val = psramFound();
  if(psramFound_val){
    Serial.println("PSRAM is found");
  }
  else{
    Serial.println("PSRAM is not found");
  }
  delay(1000);
  //CHECK CAMERA DATA 
  camera_fb_t *cam_frame = esp_camera_fb_get(); 
  if(cam_frame == NULL){
    Serial.println("Camera capture failed");
    delay(1000);
    return;
  }
  else{
    Serial.println("The length of the image buffer is:"+String(cam_frame->len));
    if(cam_frame->buf[0]==0xFF && cam_frame->buf[1]==0xD8){
      Serial.println("The image is a JPEG image");
      delay(1000);
    }
    else{
      Serial.println("The image is not a JPEG image");
      delay(1000);
    }
  }
  
  delay(1000);

    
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