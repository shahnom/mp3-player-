# .ino file
# arduino ide code

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DFRobotDFPlayerMini.h>

const int PIN_RX = 14;     // ESP32 receives: wire to DFPlayer TX
const int PIN_TX = 13;     // ESP32 sends: wire to DFPlayer RX
const int BTN_NEXT = 25;   // "forward"
const int BTN_PAUSE = 27;   // play / pause
const int BTN_PREV = 4;    // "skip" (goes back one track)

const int TOTAL_TRACKS = 10;
const int VOLUME = 8;     // 0 to 30

// Same order as 0001.mp3 to 0010.mp3
const char *SONGS[TOTAL_TRACKS] = {
  "plum",
  "chamber of reflection",
  "mrs magic",
  "the less i know the better",
  "softcore",
  "airplane thoughts",
  "she get the gold star",
  "lotus eater",
  "out getting ribs v2",
  "heavy"
};

Adafruit_SSD1306 display(128, 64, &Wire, -1);
DFRobotDFPlayerMini player;

struct Button {
  int pin;
  bool stable;
  bool last;
  unsigned long changed;
};

Button nextBtn  = {BTN_NEXT,  HIGH, HIGH, 0};
Button pauseBtn = {BTN_PAUSE, HIGH, HIGH, 0};
Button prevBtn  = {BTN_PREV,  HIGH, HIGH, 0};

int track = 1;
bool playing = false;
bool started = false;
unsigned long lastFinished = 0;

// True once for each press
bool pressed(Button &b) {
  bool reading = digitalRead(b.pin);
  if (reading != b.last) {
    b.last = reading;
    b.changed = millis();
  }
  if (millis() - b.changed > 40 && reading != b.stable) {
    b.stable = reading;
    return reading == LOW;
  }
  return false;
}

// Text size 2 fits 10 letters per line, so break between words
void printWrapped(const char *text) {
  String rest = text;
  int y = 14;
  while (rest.length() > 0 && y <= 48) {
    int cut = rest.length();
    if (cut > 10) {
      cut = rest.lastIndexOf(' ', 10);
      if (cut <= 0) cut = 10;
    }
    display.setCursor(0, y);
    display.print(rest.substring(0, cut));
    rest = rest.substring(cut);
    rest.trim();
    y += 17;
  }
}

void show(const char *status) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.printf("%s  %d/%d", status, track, TOTAL_TRACKS);
  display.setTextSize(2);
  printWrapped(SONGS[track - 1]);
  display.display();
}

void playTrack(int n) {
  if (n > TOTAL_TRACKS) n = 1;
  if (n < 1) n = TOTAL_TRACKS;
  track = n;
  player.playMp3Folder(track);   // plays /mp3/0001.mp3 etc.
  playing = true;
  started = true;
  show("Playing");
}

void setup() {
  Serial.begin(115200);
  pinMode(BTN_NEXT, INPUT_PULLUP);
  pinMode(BTN_PAUSE, INPUT_PULLUP);
  pinMode(BTN_PREV, INPUT_PULLUP);

  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
  }

  Serial2.begin(9600, SERIAL_8N1, PIN_RX, PIN_TX);
  delay(1000);

  while (!player.begin(Serial2, false)) {
    Serial.println("DFPlayer not found. Check wiring and SD card.");
    show("DFPlayer error");
    delay(2000);
  }
  player.volume(VOLUME);
  show("Press pause");
}

void loop() {
  if (pressed(nextBtn)) playTrack(track + 1);
  if (pressed(prevBtn)) playTrack(track - 1);

  if (pressed(pauseBtn)) {
    if (!started) {
      playTrack(track);
    } else if (playing) {
      player.pause();
      playing = false;
      show("Paused");
    } else {
      player.start();
      playing = true;
      show("Playing");
    }
  }

  // Go to the next song when one ends
  if (player.available() && player.readType() == DFPlayerPlayFinished) {
    // The module often reports the end twice, so ignore repeats
    if (millis() - lastFinished > 1500) {
      lastFinished = millis();
      playTrack(track + 1);
    }
  }
}
