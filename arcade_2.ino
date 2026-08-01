// ==============================
// THE IMPOSSIBLE GAME — Standalone port
// OLED: SSD1306 (I2C, SDA=D4, SCL=D5)
// Buzzer: D8   LED: D7
// Buttons: D0 = JUMP / START, D1 = DASH, D3 = DEMO
// ==============================

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

struct BtnState;

#define BUZZER_PIN D8
#define LED_PIN    D7
#define SDA_PIN    D4
#define SCL_PIN    D5

#define BTN_JUMP_PIN D0
#define BTN_DASH_PIN D1
#define BTN_DEMO_PIN D3

#define SCREEN_W 128
#define SCREEN_H 64
Adafruit_SSD1306 display(SCREEN_W, SCREEN_H, &Wire, -1);
const uint8_t OLED_ADDR = 0x3C;

const unsigned char epd_bitmap_jurassic_park [] PROGMEM = {
	0x00, 0x00, 0x00, 0x3f, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0xff, 0xff, 0xc0, 0x00, 0x00, 
	0x00, 0x00, 0x0f, 0xfc, 0x3f, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x7f, 0x00, 0x00, 0xfe, 0x00, 0x00, 
	0x00, 0x00, 0xf8, 0x00, 0x00, 0x1f, 0x00, 0x00, 0x00, 0x03, 0xe0, 0x00, 0x00, 0x07, 0xc0, 0x00, 
	0x00, 0x07, 0x80, 0x00, 0x00, 0x01, 0xe0, 0x00, 0x00, 0x1e, 0x00, 0x00, 0x10, 0x00, 0x78, 0x00, 
	0x00, 0x3c, 0x00, 0x00, 0xf8, 0x00, 0x3c, 0x00, 0x00, 0x78, 0x01, 0x0f, 0xfe, 0x00, 0x1e, 0x00, 
	0x00, 0xf0, 0x00, 0xff, 0xff, 0x00, 0x0f, 0x00, 0x01, 0xe0, 0x04, 0xff, 0xff, 0x80, 0x07, 0x80, 
	0x01, 0xc0, 0x07, 0xff, 0xfd, 0xc0, 0x03, 0x80, 0x03, 0x80, 0x03, 0xff, 0xf9, 0xe0, 0x01, 0xc0, 
	0x07, 0x00, 0x33, 0xff, 0xf8, 0xf8, 0x00, 0xe0, 0x06, 0x00, 0x3f, 0xff, 0xfc, 0xfc, 0x00, 0x60, 
	0x0e, 0x00, 0x1f, 0xff, 0xfc, 0xcf, 0x00, 0x70, 0x1c, 0x00, 0xff, 0xff, 0xf9, 0xc7, 0x80, 0x38, 
	0x1c, 0x00, 0xff, 0xff, 0xf9, 0xe3, 0xe0, 0x38, 0x18, 0x00, 0x7f, 0xff, 0xff, 0xe3, 0xf0, 0x18, 
	0x38, 0x00, 0xff, 0xff, 0xff, 0xc1, 0xfc, 0x1c, 0x30, 0x01, 0xff, 0xff, 0xff, 0xe1, 0xff, 0x0c, 
	0x70, 0x01, 0xff, 0xff, 0xff, 0xf3, 0x7f, 0x8e, 0x70, 0x07, 0xff, 0xff, 0xff, 0xfe, 0x3f, 0xce, 
	0x60, 0x03, 0xff, 0xff, 0xe0, 0x7f, 0xff, 0xc6, 0x60, 0x03, 0xff, 0xff, 0xe0, 0x3f, 0xff, 0xe6, 
	0xe0, 0x0f, 0xff, 0xff, 0xf8, 0x0f, 0xff, 0xe7, 0xe6, 0x5f, 0xff, 0xff, 0xf8, 0x08, 0xff, 0xe7, 
	0xe7, 0x7f, 0xff, 0x7f, 0xfc, 0x05, 0x83, 0xe7, 0xff, 0xff, 0xff, 0x3f, 0xf0, 0x03, 0x5c, 0xc7, 
	0xff, 0xff, 0xfd, 0x1f, 0xf0, 0x00, 0x12, 0x03, 0xff, 0xff, 0xfc, 0x1f, 0xf8, 0x00, 0x01, 0x03, 
	0xff, 0xfe, 0xd0, 0x0f, 0xfa, 0x00, 0x00, 0x03, 0xff, 0xf6, 0xd0, 0x03, 0xfd, 0x00, 0x00, 0x03, 
	0xff, 0xfe, 0xa0, 0xe1, 0xfe, 0x40, 0x00, 0x07, 0xff, 0xdc, 0xa3, 0x80, 0x7f, 0x20, 0x00, 0x07, 
	0xff, 0xec, 0x03, 0x70, 0x1f, 0x98, 0x00, 0x07, 0xff, 0xec, 0x03, 0xc0, 0x0f, 0xce, 0x00, 0x07, 
	0x7f, 0xf8, 0x03, 0x00, 0x07, 0xe5, 0x80, 0x06, 0x7f, 0xf8, 0x03, 0x00, 0x03, 0xf9, 0x00, 0x06, 
	0x7f, 0xbd, 0x8f, 0x7c, 0x01, 0xfe, 0x00, 0x0e, 0x7f, 0xef, 0xfe, 0x62, 0x00, 0x7e, 0x00, 0x0e, 
	0x3b, 0xe7, 0xc1, 0xfc, 0x00, 0x00, 0x00, 0x0c, 0x3a, 0x7b, 0xc3, 0xe2, 0x00, 0x00, 0x00, 0x1c, 
	0x1b, 0x3f, 0xff, 0x02, 0x00, 0x00, 0x00, 0x18, 0x1d, 0x1f, 0xfc, 0x00, 0x00, 0x00, 0x00, 0x38, 
	0x1d, 0x9f, 0xf0, 0x00, 0x00, 0x00, 0x00, 0x38, 0x0f, 0xff, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x70, 
	0x0f, 0xe0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x60, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xe0, 
	0x03, 0x80, 0x00, 0x00, 0x00, 0x00, 0x01, 0xc0, 0x01, 0xc0, 0x38, 0x00, 0x00, 0x00, 0x03, 0x80, 
	0x01, 0xe0, 0x7d, 0xc6, 0x07, 0x30, 0x07, 0x80, 0x00, 0xf6, 0x3f, 0xee, 0x0f, 0xb8, 0x0f, 0x00, 
	0x00, 0x7f, 0xf7, 0xff, 0xff, 0x3c, 0xde, 0x00, 0x00, 0x3f, 0xe1, 0xff, 0xff, 0xba, 0xfc, 0x00, 
	0x00, 0x1f, 0xff, 0xff, 0xfe, 0xff, 0xf8, 0x00, 0x00, 0x07, 0xff, 0xff, 0xff, 0xff, 0xe0, 0x00, 
	0x00, 0x03, 0xff, 0xff, 0xff, 0xff, 0xc0, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 
	0x00, 0x00, 0x7f, 0xff, 0xff, 0xfe, 0x00, 0x00, 0x00, 0x00, 0x0f, 0xff, 0xff, 0xf0, 0x00, 0x00, 
	0x00, 0x00, 0x03, 0xff, 0xff, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3f, 0xfc, 0x00, 0x00, 0x00
};

#define PLAYER_SIZE 10
const uint8_t playerSprite[PLAYER_SIZE][PLAYER_SIZE] = {
  { 0, 0, 0, 0, 0, 0, 1, 1, 1, 1 },
  { 0, 0, 0, 0, 0, 1, 0, 1, 1, 1 },
  { 0, 0, 0, 0, 0, 1, 1, 1, 0, 0 },
  { 0, 0, 0, 0, 0, 1, 1, 1, 1, 1 },
  { 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
  { 0, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
  { 0, 0, 1, 1, 1, 1, 1, 1, 0, 0 },
  { 0, 0, 0, 1, 1, 0, 1, 1, 0, 0 },
  { 0, 0, 0, 1, 1, 0, 1, 1, 0, 0 },
  { 0, 0, 0, 0, 1, 1, 0, 1, 1, 0 },
};

void drawSprite10(const uint8_t sprite[PLAYER_SIZE][PLAYER_SIZE], int x, int y) {
  for (int row = 0; row < PLAYER_SIZE; row++) {
    for (int col = 0; col < PLAYER_SIZE; col++) {
      if (sprite[row][col]) {
        display.drawPixel(x + col, y + row, SSD1306_WHITE);
      }
    }
  }
}

struct BtnState {
  uint8_t pin;
  bool lastRead = HIGH;
  bool stable   = HIGH;
  unsigned long lastChange = 0;
};
const unsigned long DEBOUNCE_MS = 25;

BtnState btnJump { BTN_JUMP_PIN };
BtnState btnDash { BTN_DASH_PIN };
BtnState btnDemo { BTN_DEMO_PIN };

void btnUpdate(BtnState &b) {
  bool r = digitalRead(b.pin);
  if (r != b.lastRead) { b.lastRead = r; b.lastChange = millis(); }
  if ((millis() - b.lastChange) >= DEBOUNCE_MS) b.stable = b.lastRead;
}
inline bool btnDown(const BtnState &b) { return b.stable == LOW; }

bool jumpPrev = HIGH;
bool dashPrev = HIGH;
bool demoPrev = HIGH;

inline bool justPressed(BtnState &b, bool &prev) {
  bool cur  = b.stable;
  bool edge = (prev == HIGH && cur == LOW);
  prev = cur;
  return edge;
}

unsigned long beepEndMs = 0;
bool beepActive = false;

void startBeep(int freq, unsigned long durMs) {
  tone(BUZZER_PIN, freq);
  beepActive = true;
  beepEndMs = millis() + durMs;
}

void serviceBeep() {
  if (beepActive && millis() >= beepEndMs) {
    noTone(BUZZER_PIN);
    beepActive = false;
  }
}

unsigned long ledEndMs = 0;
bool ledActive = false;

void startLedFlash(unsigned long durMs) {
  digitalWrite(LED_PIN, HIGH);
  ledActive = true;
  ledEndMs = millis() + durMs;
}

void serviceLed() {
  if (ledActive && millis() >= ledEndMs) {
    digitalWrite(LED_PIN, LOW);
    ledActive = false;
  }
}

bool          dashLedHeldState  = false;
unsigned long dashLedNextToggle = 0;
const unsigned long DASH_LED_TOGGLE_MS = 20;

void serviceDashHeldLed(bool active) {
  if (!active) {
    if (dashLedHeldState) {
      dashLedHeldState = false;
      digitalWrite(LED_PIN, LOW);
    }
    return;
  }

  unsigned long now = millis();
  if (now >= dashLedNextToggle) {
    dashLedHeldState = !dashLedHeldState;
    digitalWrite(LED_PIN, dashLedHeldState ? HIGH : LOW);
    dashLedNextToggle = now + DASH_LED_TOGGLE_MS;
  }
}

bool deathSoundActive = false;
uint8_t deathSoundStep = 0;
unsigned long deathSoundNextMs = 0;
const unsigned long DEATH_SOUND_STEP_MS = 30;
const uint8_t       DEATH_SOUND_TONES   = 8;
const unsigned long DEATH_SOUND_TONE_MS = 20;

void startDeathSound() {
  deathSoundActive = true;
  deathSoundStep   = 0;
  deathSoundNextMs = millis();
}

void serviceDeathSound() {
  if (!deathSoundActive) return;
  unsigned long now = millis();
  if (now < deathSoundNextMs) return;

  if (deathSoundStep < DEATH_SOUND_TONES) {
    tone(BUZZER_PIN, 50 + random(0, 75), DEATH_SOUND_TONE_MS);
    deathSoundStep++;
    deathSoundNextMs = now + DEATH_SOUND_STEP_MS;
  } else {
    noTone(BUZZER_PIN);
    deathSoundActive = false;
  }
}

bool deathLedActive = false;
uint8_t deathLedStep = 0;
unsigned long deathLedNextMs = 0;
const unsigned long DEATH_LED_BASE_MS   = 55;
const int           DEATH_LED_JITTER_MS = 35;
const uint8_t       DEATH_LED_STEPS     = 8;
const uint8_t       DEATH_LED_START_BRIGHT = 220;
const uint8_t       DEATH_LED_MIN_BRIGHT   = 15;

void startDeathLed() {
  deathLedActive  = true;
  deathLedStep    = 0;
  deathLedNextMs  = millis();
}

void serviceDeathLed() {
  if (!deathLedActive) return;
  unsigned long now = millis();
  if (now < deathLedNextMs) return;

  if (deathLedStep < DEATH_LED_STEPS) {
    uint8_t brightness = map(deathLedStep, 0, DEATH_LED_STEPS - 1,
                              DEATH_LED_START_BRIGHT, DEATH_LED_MIN_BRIGHT);
    analogWrite(LED_PIN, brightness);

    deathLedStep++;
    long jitter = random(-DEATH_LED_JITTER_MS, DEATH_LED_JITTER_MS + 1);
    unsigned long gap = DEATH_LED_BASE_MS + jitter;
    deathLedNextMs = now + gap;
  } else {
    analogWrite(LED_PIN, 0);
    deathLedActive = false;
  }
}

void forceLedOff() {
  deathLedActive = false;
  analogWrite(LED_PIN, 0);
#if defined(ARDUINO_ARCH_ESP32)
  #if defined(SOC_LEDC_SUPPORT_HS_MODE) || defined(ledcDetach)
  ledcDetach(LED_PIN);
  #endif
#endif
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
}

enum IdleGlowPhase { IDLE_UP, IDLE_HOLD_TOP, IDLE_DOWN, IDLE_HOLD_BOTTOM };
IdleGlowPhase idleGlowPhase = IDLE_UP;
unsigned long idleGlowPhaseStart = 0;
const unsigned long IDLE_GLOW_UP_MS   = 940;
const unsigned long IDLE_GLOW_DOWN_MS = 940;
const unsigned long IDLE_GLOW_HOLD_MS = 120;
const uint8_t       IDLE_GLOW_MAX     = 255;

void resetIdleGlow() {
  idleGlowPhase = IDLE_UP;
  idleGlowPhaseStart = millis();
  analogWrite(LED_PIN, 0);
}

void serviceIdleGlow() {
  unsigned long now = millis();
  unsigned long elapsed = now - idleGlowPhaseStart;

  if (idleGlowPhase == IDLE_UP) {
    long b = (long)((elapsed * (unsigned long)IDLE_GLOW_MAX) / IDLE_GLOW_UP_MS);
    if (b > IDLE_GLOW_MAX) b = IDLE_GLOW_MAX;
    analogWrite(LED_PIN, (uint8_t)b);
    if (elapsed >= IDLE_GLOW_UP_MS) {
      analogWrite(LED_PIN, IDLE_GLOW_MAX);
      idleGlowPhase = IDLE_HOLD_TOP;
      idleGlowPhaseStart = now;
    }
  } else if (idleGlowPhase == IDLE_HOLD_TOP) {
    if (elapsed >= IDLE_GLOW_HOLD_MS) {
      idleGlowPhase = IDLE_DOWN;
      idleGlowPhaseStart = now;
    }
  } else if (idleGlowPhase == IDLE_DOWN) {
    long b = IDLE_GLOW_MAX - (long)((elapsed * (unsigned long)IDLE_GLOW_MAX) / IDLE_GLOW_DOWN_MS);
    if (b < 0) b = 0;
    analogWrite(LED_PIN, (uint8_t)b);
    if (elapsed >= IDLE_GLOW_DOWN_MS) {
      analogWrite(LED_PIN, 0);
      idleGlowPhase = IDLE_HOLD_BOTTOM;
      idleGlowPhaseStart = now;
    }
  } else {
    if (elapsed >= IDLE_GLOW_HOLD_MS) {
      idleGlowPhase = IDLE_UP;
      idleGlowPhaseStart = now;
    }
  }
}

const int gravity      = 1;
const int jumpStrength = -9;
const int MAX_JUMPS    = 2;

#define MAX_OBSTACLES 3
const int obstacleY = SCREEN_H - 2;

#define OBSTACLE_SMALL 10
#define OBSTACLE_BIG   20

const uint8_t obstacleSpriteSmall[OBSTACLE_SMALL][OBSTACLE_SMALL] = {
  { 0, 0, 0, 0, 1, 1, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 1, 1, 1, 0, 0, 0 },
  { 0, 0, 1, 1, 1, 1, 1, 1, 0, 0 },
  { 0, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
  { 0, 0, 1, 1, 1, 1, 1, 1, 0, 0 },
  { 0, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
  { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
  { 0, 0, 0, 0, 1, 1, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 1, 1, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 1, 1, 0, 0, 0, 0 },
};

const uint8_t obstacleSpriteBig[OBSTACLE_BIG][OBSTACLE_BIG] = {
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0 },
  { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
  { 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0 },
  { 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0 },
  { 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0 },
  { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0 },
  { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0 },
};

void drawObstacleSmall(int x, int y) {
  for (int row = 0; row < OBSTACLE_SMALL; row++) {
    for (int col = 0; col < OBSTACLE_SMALL; col++) {
      if (obstacleSpriteSmall[row][col]) {
        display.drawPixel(x + col, y + row, SSD1306_WHITE);
      }
    }
  }
}

void drawObstacleBig(int x, int y) {
  for (int row = 0; row < OBSTACLE_BIG; row++) {
    for (int col = 0; col < OBSTACLE_BIG; col++) {
      if (obstacleSpriteBig[row][col]) {
        display.drawPixel(x + col, y + row, SSD1306_WHITE);
      }
    }
  }
}

const float SPD0 = 2.0f;
const float SPD1 = 2.5f;
const float SPD2 = 3.0f;
const float SPD3 = 3.5f;

const float         DASH_MULT        = 2.5f;
const unsigned long DASH_MS          = 300;
const unsigned long DASH_COOLDOWN_MS = 1000;

const unsigned long frameDelay = 30;
const unsigned long DISINTEGRATE_DURATION_MS = 1000;

enum GameState { GS_START, GS_PLAYING, GS_DISINTEGRATE };
GameState gameState = GS_START;

bool demoMode = false;

const int playerX = 10;
int   playerY;
int   velocityY;
bool  isJumping;
int   jumpsUsed;
float obstacleX[MAX_OBSTACLES];
bool  obstacleBig[MAX_OBSTACLES];
unsigned long score;
unsigned long gameStartTime;
unsigned long lastFrame;
bool          inverted;
bool          dashing;
unsigned long dashUntil;
unsigned long dashCooldownUntil;

unsigned long disintegrateStartMs = 0;

void doJump() {
  if (jumpsUsed < MAX_JUMPS) {
    velocityY = (jumpsUsed == 0) ? jumpStrength : (jumpStrength * 4 / 5);
    isJumping = true;
    jumpsUsed++;
    startBeep(200, 50);
    startLedFlash(60);
  }
}

void doDash() {
  unsigned long now = millis();
  if (!dashing && now >= dashCooldownUntil) {
    dashing   = true;
    dashUntil = now + DASH_MS;
    startBeep(200, 60);
  }
}

bool aiHandled[MAX_OBSTACLES];
int  aiSecondJumpTargetSlot = -1;
unsigned long aiSecondJumpAt = 0;
int  aiDashTargetSlot = -1;
unsigned long aiDashAt = 0;

const int           AI_JUMP_LEAD_PX          = 10;
const unsigned long AI_DOUBLE_JUMP_DELAY_MS  = 90;
const unsigned long AI_DASH_DELAY_MS         = 150;

void aiResetForNewGame() {
  for (int i = 0; i < MAX_OBSTACLES; i++) aiHandled[i] = false;
  aiSecondJumpTargetSlot = -1;
  aiDashTargetSlot = -1;
}

void aiUpdate() {
  unsigned long now = millis();

  int nearest = -1;
  float nearestDist = 1e9;
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    int size = obstacleBig[i] ? OBSTACLE_BIG : OBSTACLE_SMALL;
    float rightEdge = obstacleX[i] + size;
    if (rightEdge < playerX) continue;
    float dist = obstacleX[i] - (playerX + PLAYER_SIZE);
    if (dist < nearestDist) { nearestDist = dist; nearest = i; }
  }

  if (nearest >= 0 && !aiHandled[nearest] && nearestDist <= AI_JUMP_LEAD_PX) {
    aiHandled[nearest] = true;
    doJump();

    if (obstacleBig[nearest]) {
      aiSecondJumpTargetSlot = nearest;
      aiSecondJumpAt = now + AI_DOUBLE_JUMP_DELAY_MS;
      aiDashTargetSlot = nearest;
      aiDashAt = now + AI_DASH_DELAY_MS;
    }
  }

  if (aiSecondJumpTargetSlot >= 0 && now >= aiSecondJumpAt) {
    doJump();
    aiSecondJumpTargetSlot = -1;
  }

  if (aiDashTargetSlot >= 0 && now >= aiDashAt) {
    doDash();
    aiDashTargetSlot = -1;
  }
}

void resetGame() {
  playerY   = SCREEN_H - PLAYER_SIZE - 2;
  velocityY = 0;
  isJumping = false;
  jumpsUsed = 0;
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    obstacleX[i]   = SCREEN_W + i * 50;
    obstacleBig[i] = false;
  }
  score         = 0;
  gameStartTime = millis();
  lastFrame     = millis();
  inverted      = false;
  dashing            = false;
  dashUntil          = 0;
  dashCooldownUntil  = 0;
  display.invertDisplay(false);
  aiResetForNewGame();
}

int renderStartScreen() {
  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, SCREEN_H - 8);
  display.print("DEMO");

  const char* playLbl = "PLAY";
  int playW = 6 * (int)strlen(playLbl);
  display.setCursor(SCREEN_W - playW, SCREEN_H - 8);
  display.print(playLbl);

  display.display();

  int bmpX = (SCREEN_W - 64) / 2;
  int bmpY = (SCREEN_H - 64) / 2;
  const int BMP_W = 64;
  const int BMP_H = 64;
  const int BMP_BYTES_PER_ROW = BMP_W / 8;

  auto drawBitmapRow = [&](int y) {
    int x = 0;
    while (x < BMP_W) {
      int byteIndex = y * BMP_BYTES_PER_ROW + (x / 8);
      uint8_t b = pgm_read_byte(&epd_bitmap_jurassic_park[byteIndex]);

      if (b & (0x80 >> (x % 8))) {
        int runStart = x;
        while (x < BMP_W) {
          int bi = y * BMP_BYTES_PER_ROW + (x / 8);
          uint8_t bv = pgm_read_byte(&epd_bitmap_jurassic_park[bi]);
          if (bv & (0x80 >> (x % 8))) x++;
          else break;
        }
        display.drawFastHLine(bmpX + runStart, bmpY + y, x - runStart, SSD1306_WHITE);
      } else {
        x++;
      }
    }
  };

  int skip = 0;
  int y;
  for (y = 0; y < BMP_H; y++) {
    drawBitmapRow(y);

    if (digitalRead(BTN_JUMP_PIN) == LOW) { skip = 1; break; }
    if (digitalRead(BTN_DEMO_PIN) == LOW) { skip = 2; break; }

    if (y % 2 == 1) {
      display.display();
      delay(10);
    }
  }

  if (skip != 0) {
    for (int ry = y + 1; ry < BMP_H; ry++) drawBitmapRow(ry);
  }

  display.display();

  if (skip != 0) {
    btnUpdate(btnJump); btnUpdate(btnDash); btnUpdate(btnDemo);
    jumpPrev = btnJump.stable;
    dashPrev = btnDash.stable;
    demoPrev = btnDemo.stable;
  } else {
    resetIdleGlow();
  }

  return skip;
}

void playStartAscend() {
  const int notes[5] = { 300, 450, 600, 750, 900 };
  for (int i = 0; i < 5; i++) {
    tone(BUZZER_PIN, notes[i]);
    delay(35);
    noTone(BUZZER_PIN);
    delay(10);
  }
}

void startRealGame() {
  forceLedOff();
  playStartAscend();
  startLedFlash(60);
  demoMode = false;
  resetGame();
  gameState = GS_PLAYING;
  renderGame();
}

void startDemoGame() {
  forceLedOff();
  playStartAscend();
  startLedFlash(60);
  demoMode = true;
  resetGame();
  gameState = GS_PLAYING;
  renderGame();
}

void drawBackgroundElements() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  const char* scoreLabel = "SCORE:";
  int16_t lx, ly; uint16_t lw, lh;
  display.getTextBounds(scoreLabel, 0, 0, &lx, &ly, &lw, &lh);
  display.setCursor(0, 0);
  display.println(scoreLabel);

  char scoreValue[12];
  snprintf(scoreValue, sizeof(scoreValue), "%lu", score);
  display.setCursor(0, lh + 2);
  display.println(scoreValue);

  if (demoMode) {
    const char* demoLabel = "(DEMO)";
    int16_t dx, dy; uint16_t dw, dh;
    display.getTextBounds(demoLabel, 0, 0, &dx, &dy, &dw, &dh);
    display.setCursor(SCREEN_W - dw, 0);
    display.println(demoLabel);
  }

  display.drawLine(0, SCREEN_H - 1, SCREEN_W, SCREEN_H - 1, SSD1306_WHITE);

  for (int i = 0; i < MAX_OBSTACLES; i++) {
    int x0 = (int)obstacleX[i];
    if (obstacleBig[i]) {
      int y0 = obstacleY - OBSTACLE_BIG;
      drawObstacleBig(x0, y0);
    } else {
      int y0 = obstacleY - OBSTACLE_SMALL;
      drawObstacleSmall(x0, y0);
    }
  }
}

void renderGame() {
  drawBackgroundElements();
  drawSprite10(playerSprite, playerX, playerY);
  display.display();
}

void renderDisintegrateFrame() {
  drawBackgroundElements();

  unsigned long elapsed = millis() - disintegrateStartMs;
  int remaining = max(0, 50 - (int)(elapsed / 20));
  for (int p = 0; p < remaining; p++) {
    int rx = random(-3, PLAYER_SIZE + 3);
    int ry = random(-3, PLAYER_SIZE + 3);
    display.drawPixel(playerX + rx, playerY + ry, SSD1306_WHITE);
  }

  display.display();
}

void showGameOverEffect() {
  forceLedOff();
  deathSoundActive = false;
  noTone(BUZZER_PIN);

  const char* msg = "GAME OVER";
  display.setTextSize(2);
  int16_t x1, y1; uint16_t w, h;
  display.getTextBounds(msg, 0, 0, &x1, &y1, &w, &h);
  int textX = (SCREEN_W - w) / 2;
  int textY = (SCREEN_H - h) / 2;

  const int loseTones[3] = { 600, 400, 200 };

  for (int rep = 0; rep < 2; rep++) {
    for (int i = 0; i < 3; i++) {
      bool onState = (i != 1);

      display.clearDisplay();
      if (onState) {
        display.setTextSize(2);
        display.setTextColor(SSD1306_WHITE);
        display.setCursor(textX, textY);
        display.println(msg);
      }
      display.display();

      digitalWrite(LED_PIN, onState ? HIGH : LOW);

      tone(BUZZER_PIN, loseTones[i]);
      delay(150);
      noTone(BUZZER_PIN);
      delay(80);
    }
    if (rep == 0) {
      display.clearDisplay();
      display.display();
      digitalWrite(LED_PIN, LOW);
      delay(150);
    }
  }

  digitalWrite(LED_PIN, LOW);
  display.clearDisplay();
  display.display();
}

void advance() {
  unsigned long now = millis();

  if (demoMode) {
    aiUpdate();
  } else {
    if (justPressed(btnJump, jumpPrev)) doJump();
    if (justPressed(btnDash, dashPrev)) doDash();
  }

  if (dashing && now >= dashUntil) {
    dashing           = false;
    dashCooldownUntil = now + DASH_COOLDOWN_MS;
  }

  if (!dashing) {
    velocityY += gravity;
    playerY   += velocityY;
    if (playerY >= SCREEN_H - PLAYER_SIZE - 2) {
      playerY   = SCREEN_H - PLAYER_SIZE - 2;
      velocityY = 0;
      isJumping = false;
      jumpsUsed = 0;
    }
  }

  unsigned long elapsed = millis() - gameStartTime;

  float curSpeed;
  if      (elapsed < 5000)  curSpeed = SPD0;
  else if (elapsed < 15000) curSpeed = SPD1;
  else if (elapsed < 25000) curSpeed = SPD2;
  else                      curSpeed = SPD3;

  if (dashing) curSpeed *= DASH_MULT;

  bool wantInvert = ((elapsed / 20000UL) % 2UL) == 1UL;
  if (wantInvert != inverted) {
    inverted = wantInvert;
    display.invertDisplay(inverted);
  }

  for (int i = 0; i < MAX_OBSTACLES; i++) {
    int size = obstacleBig[i] ? OBSTACLE_BIG : OBSTACLE_SMALL;

    obstacleX[i] -= curSpeed;

    if (obstacleX[i] + size < 0) {
      obstacleX[i] = SCREEN_W + random(30, 80);
      if (millis() - gameStartTime > 15000 && random(0, 8) == 0) obstacleBig[i] = true;
      else                                                       obstacleBig[i] = false;
      size = obstacleBig[i] ? OBSTACLE_BIG : OBSTACLE_SMALL;

      aiHandled[i] = false;
      if (aiSecondJumpTargetSlot == i) aiSecondJumpTargetSlot = -1;
      if (aiDashTargetSlot == i)       aiDashTargetSlot = -1;
    }

    if (playerX + PLAYER_SIZE > obstacleX[i] &&
        playerX < obstacleX[i] + size &&
        playerY + PLAYER_SIZE > obstacleY - size) {

      display.invertDisplay(false);
      inverted = false;
      dashing = false;
      dashLedHeldState = false;
      digitalWrite(LED_PIN, LOW);

      disintegrateStartMs = millis();
      startDeathSound();
      startDeathLed();
      gameState = GS_DISINTEGRATE;
      return;
    }
  }
  score++;
}

void setup() {
  Serial.begin(115200);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(BTN_JUMP_PIN, INPUT_PULLUP);
  pinMode(BTN_DASH_PIN, INPUT_PULLUP);
  pinMode(BTN_DEMO_PIN, INPUT_PULLUP);

  Wire.begin(SDA_PIN, SCL_PIN);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("SSD1306 init failed");
    while (1) delay(10);
  }

  randomSeed(esp_random());

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.display();

  playStartAscend();

  gameState = GS_START;
  int skip = renderStartScreen();
  if (skip == 1)      startRealGame();
  else if (skip == 2) startDemoGame();
}

void loop() {
  btnUpdate(btnJump);
  btnUpdate(btnDash);
  btnUpdate(btnDemo);
  serviceBeep();
  serviceLed();
  serviceDeathSound();
  serviceDeathLed();

  if (gameState == GS_START) {
    serviceIdleGlow();

    if (justPressed(btnJump, jumpPrev)) {
      startRealGame();
    } else if (justPressed(btnDemo, demoPrev)) {
      startDemoGame();
    }
    delay(20);
    return;
  }

  if (gameState == GS_PLAYING) {
    if (demoMode) {
      bool exitJump = justPressed(btnJump, jumpPrev);
      bool exitDash = justPressed(btnDash, dashPrev);
      bool exitDemo = justPressed(btnDemo, demoPrev);
      if (exitJump || exitDash || exitDemo) {
        demoMode = false;
        dashing = false;
        dashLedHeldState = false;
        digitalWrite(LED_PIN, LOW);
        noTone(BUZZER_PIN);
        beepActive = false;
        gameState = GS_START;
        renderStartScreen();
        delay(20);
        return;
      }
    }

    serviceDashHeldLed(dashing);

    if (millis() - lastFrame < frameDelay) return;
    lastFrame = millis();

    advance();
    if (gameState == GS_PLAYING) renderGame();
    return;
  }

  if (gameState == GS_DISINTEGRATE) {
    if (millis() - lastFrame < frameDelay) return;
    lastFrame = millis();

    renderDisintegrateFrame();

    if (millis() - disintegrateStartMs >= DISINTEGRATE_DURATION_MS) {
      showGameOverEffect();

      btnUpdate(btnJump); btnUpdate(btnDash); btnUpdate(btnDemo);
      jumpPrev = btnJump.stable;
      dashPrev = btnDash.stable;
      demoPrev = btnDemo.stable;

      if (demoMode) {
        resetGame();
        gameState = GS_PLAYING;
        renderGame();
      } else {
        gameState = GS_START;
        int skip = renderStartScreen();
        if (skip == 1)      startRealGame();
        else if (skip == 2) startDemoGame();
      }
    }
    return;
  }
}