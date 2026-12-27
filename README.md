# mp3-player-
i built a mini mp3 player using an esp32, dfplayer mini, oled screen, and buttons to control music flow 

## features: 
- play/pause, next, and previous song buttons
- song name and track number displayed on oled
- moves to the next track automatically and loops

## parts:
- esp32 dev board
- dfplayer mini and microSD card (fat32)
- 0.96in oled, ssd1306
- 3 push buttons
- speaker 10W
- breadboard and jumper wires
- optional: 1 kΩ resistor

## wiring:
- dfplayer:
     VCC -> VIN
     RX -> d13 (1 kΩ resistor optional)
     TX -> d14
     GND -> GND
     SPK_1, SPK_2 	to the speaker, not the ESP32

- oled:
     vcc -> 3v3
     gnd -> gnd
     sda -> d21
     scl -> d22

- buttons: one leg at ground, other legs at d25 (next), d27(play/pause), and d4 (prev)

## libraries (install through arduino library manager): 
- dfrobotdfplayermini, adafruit ssd1306, adafruit gfx library

## sd card:
- load mp3 files onto the microSD
- label files as 0001.mp3, 0002.mp3
- song names are set in the code in file number order; music files not included

## upload
- install esp32 by espressif systems in the boards manager
- select esp32 dev module and your port
- upload your file

check wiring and connections for troubleshooting, connect gnd to +row and all gnd connections to the same row for multiple components that require gnd


