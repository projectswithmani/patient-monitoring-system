#include <Adafruit_GFX.h>
#include <MCUFRIEND_kbv.h>
#include <TouchScreen.h>
#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

// ================= TFT =================
MCUFRIEND_kbv tft;

#define YP A3
#define XM A2
#define YM 9
#define XP 8

#define MINPRESSURE 10

TouchScreen ts = TouchScreen(XP, YP, XM, YM, 300);

#define TS_MINX 120
#define TS_MAXX 900
#define TS_MINY 70
#define TS_MAXY 920

// ================= MP3 =================
SoftwareSerial mp3Serial(10, 11);
DFRobotDFPlayerMini mp3;

// ================= BUTTONS =================
#define BUTTON1 4
#define BUTTON2 5
#define BUTTON3 6
#define BUTTON4 7

// ================= BUTTON STRUCT =================
struct Button {
  int x, y, w, h;
  uint16_t color;
  const char* label;
};

Button buttons[] = {
  {  10,  10, 220, 140, TFT_BLUE,    "WATER"    },
  { 250,  10, 220, 140, TFT_RED,     "MEDICINE" },
  {  10, 165, 220, 140, TFT_GREEN,   "HELP"     },
  { 250, 165, 220, 140, TFT_MAGENTA, "BATHROOM" }
};

// ================= DRAW BUTTONS =================
void drawButtons() {

  tft.fillScreen(TFT_BLACK);

  for (int i = 0; i < 4; i++) {

    tft.fillRoundRect(
      buttons[i].x,
      buttons[i].y,
      buttons[i].w,
      buttons[i].h,
      15,
      buttons[i].color
    );

    tft.setTextColor(TFT_WHITE);
    tft.setTextSize(3);

    int tx = buttons[i].x + buttons[i].w/2 - strlen(buttons[i].label)*9;
    int ty = buttons[i].y + buttons[i].h/2 - 10;

    tft.setCursor(tx, ty);
    tft.print(buttons[i].label);
  }
}

// ================= FLASH EFFECT =================
void flashButton(int i) {

  tft.fillRoundRect(
    buttons[i].x,
    buttons[i].y,
    buttons[i].w,
    buttons[i].h,
    15,
    TFT_WHITE
  );

  tft.setTextColor(buttons[i].color);
  tft.setTextSize(3);

  int tx = buttons[i].x + buttons[i].w/2 - strlen(buttons[i].label)*9;
  int ty = buttons[i].y + buttons[i].h/2 - 10;

  tft.setCursor(tx, ty);
  tft.print(buttons[i].label);

  delay(250);

  drawButtons();
}

// ================= PLAY FUNCTION =================
void playCommand(int num) {

  flashButton(num - 1);

  Serial.print("Playing Track ");
  Serial.println(num);

  mp3.play(num);

  delay(500);
}

// ================= SETUP =================
void setup() {

  Serial.begin(9600);

  // Physical buttons
  pinMode(BUTTON1, INPUT_PULLUP);
  pinMode(BUTTON2, INPUT_PULLUP);
  pinMode(BUTTON3, INPUT_PULLUP);
  pinMode(BUTTON4, INPUT_PULLUP);

  // TFT Init
  uint16_t ID = tft.readID();

  if (ID == 0xD3D3)
    ID = 0x9486;

  tft.begin(ID);

  tft.setRotation(1);

  drawButtons();

  // MP3 Init
  mp3Serial.begin(9600);

  Serial.println("Starting DFPlayer...");

  if (!mp3.begin(mp3Serial)) {

    Serial.println("DFPlayer NOT detected!");

    while (1);
  }

  Serial.println("DFPlayer Ready!");

  mp3.volume(25);
}

// ================= LOOP =================
void loop() {

  // ===== PHYSICAL BUTTONS =====

  if (digitalRead(BUTTON1) == LOW) {

    playCommand(1);

    while(digitalRead(BUTTON1)==LOW);
  }

  if (digitalRead(BUTTON2) == LOW) {

    playCommand(2);

    while(digitalRead(BUTTON2)==LOW);
  }

  if (digitalRead(BUTTON3) == LOW) {

    playCommand(3);

    while(digitalRead(BUTTON3)==LOW);
  }

  if (digitalRead(BUTTON4) == LOW) {

    playCommand(4);

    while(digitalRead(BUTTON4)==LOW);
  }

  // ===== TOUCH SCREEN =====

  pinMode(YP, INPUT);
  pinMode(XM, INPUT);

  TSPoint p = ts.getPoint();

  pinMode(YP, OUTPUT);
  pinMode(XM, OUTPUT);

  digitalWrite(YP, HIGH);
  digitalWrite(XM, HIGH);

  if (p.z > MINPRESSURE && p.z < 1000) {

    int tx = map(p.y, TS_MAXY, TS_MINY, 0, 480);
    int ty = map(p.x, TS_MAXX, TS_MINX, 0, 320);

    for (int i = 0; i < 4; i++) {

      if (tx > buttons[i].x &&
          tx < buttons[i].x + buttons[i].w &&
          ty > buttons[i].y &&
          ty < buttons[i].y + buttons[i].h) {

        playCommand(i + 1);

        delay(400);

        break;
      }
    }
  }
}
