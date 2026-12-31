# ESP32-Digital-Camera (Work in Progress)
This repository documents the process of building a digital camera using an ESP32 XIAO SENSE.

The pinout description for the ILI9341 can be found on LCD WIKI:
[LCD wiki](https://www.waveshare.com/wiki/2.4inch_LCD_Module)
<br>
An example of how to connect to module to a raspberry pi on Waveshare wiki:
[Waveshare wiki](https://www.waveshare.com/wiki/2.4inch_LCD_Module)
<br>
The Platform IO setup tutorial: 
[Platform IO setup][https://docs.piolabs.com/hardware/boards/espressif32/seeed-xiao-esp32s3]
<br>
[Seeed studio platformio tutorial][https://wiki.seeedstudio.com/epaper_work_with_platformio/]
The basic schematic of the ESP32 and the peripherals can be seen below:
<br>
![image](images/schematic_with_button.png)
<br>
The code will follow this structure given in the block diagram.
The code for the interfacing between the esp32 and the LCD display is modified from an Instructables tutorial: [Instructables](https://www.instructables.com/ESP32-ESP32-CAM-With-OV2640-Using-SIPHSPI-for-TFT-/)
<br>
Initialisation and camera set up advice can be found on: 
[ESP_CAMERA_github][https://github.com/espressif/esp32-camera]
<br>
Within the repo above navigate to esp32-camera/examples/camera_example/main
/camera_pinout.h where a variety of camera pin configurations can be found for a variety of ESP32 development boards. This project uses the XIAO SENSE ESP32S3 from SEEED studio. Make sure to copy the relevant pin configuration and paste it into camerea_pins.h. 
<br>
# Battery charger
<br> 
The battery can be charged through the ESP32's USBC, the details and recommendations for power management and ESP32 set up can be found in documentation provided by SEEED studio.
<br>
#Similar works for reference 
[Instructables build youw own mini cam][https://www.instructables.com/Build-Your-Own-Mini-Digital-Camera-With-ESP32-S3-C/]
