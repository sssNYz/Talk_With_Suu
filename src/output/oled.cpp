// ============================================================
// oled.cpp  –  Animated face display using faces.h bitmaps
// ============================================================
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "oled.h"
#include "faces.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define FRAME_DELAY_MS 200   // ~5 fps — adjust for speed

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ── animation state ───────────────────────────────────────────
static uint8_t  _frame      = 0;
static uint32_t _lastUpdate = 0;
static char     _currentMood[12] = "IDLE";

// Helper: draw a bitmap frame centered on screen
static void showFrame(const unsigned char* bmp) {
    display.clearDisplay();
    display.drawBitmap(0, 0, bmp, 128, 64, WHITE);

    // Optional: small icons still work on top
    display.display();
}

// Call this every loop() to advance animation
void oled_update() {
    uint32_t now = millis();
    if (now - _lastUpdate < FRAME_DELAY_MS) return;
    _lastUpdate = now;

    const unsigned char** frames = nullptr;
    int numFrames = 0;

    if      (strcmp(_currentMood, "IDLE")     == 0) { frames = face_idle;     numFrames = face_idle_frames; }
    else if (strcmp(_currentMood, "HAPPY")    == 0) { frames = face_happy;    numFrames = face_happy_frames; }
    else if (strcmp(_currentMood, "SAD")      == 0) { frames = face_sad;      numFrames = face_sad_frames; }
    else if (strcmp(_currentMood, "TIRED")    == 0) { frames = face_tired;    numFrames = face_tired_frames; }
    else if (strcmp(_currentMood, "THINKING") == 0) { frames = face_thinking; numFrames = face_thinking_frames; }
    else if (strcmp(_currentMood, "HOT")      == 0) { frames = face_hot;      numFrames = face_hot_frames; }
    else                                             { frames = face_idle;     numFrames = face_idle_frames; }

    showFrame(frames[_frame]);
    _frame = (_frame + 1) % numFrames;
}

// Call this to change expression (resets frame counter)
void oled_setMood(const char* mood) {
    if (strcmp(mood, _currentMood) != 0) {
        strncpy(_currentMood, mood, sizeof(_currentMood) - 1);
        _currentMood[sizeof(_currentMood) - 1] = '\0';
        _frame = 0;
    }
}

// ── init (same as before) ─────────────────────────────────────
void oled_init() {
    Wire.begin(21, 22);
    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
        Serial.println("OLED failed");
        return;
    }
    display.clearDisplay();
    display.display();
}

// ── draw (updated to use mood → animated face) ────────────────
void oled_draw(PlantData data) {
    // Map plant mood to face mood
    if (strcmp(data.mood, "HAPPY") == 0) {
        oled_setMood("HAPPY");
    } else if (strcmp(data.mood, "SAD") == 0 || data.soil > 3000) {
        oled_setMood("SAD");
    } else if (strcmp(data.mood, "TIRED") == 0) {
        oled_setMood("TIRED");
    } else if (data.light < 50) {
        oled_setMood("THINKING");  // "where is my sun??"
    } else {
        oled_setMood("IDLE");
    }

    // Advance animation (call from loop() instead for smoother result)
    oled_update();
}

// ── test mode ────────────────────────────────────────────────
static const char* testMoods[] = {
    "IDLE",
    "HAPPY",
    "SAD",
    "TIRED",
    "THINKING",
    "HOT"
};

static int testIndex = 0;
static uint32_t lastSwitch = 0;

#define MOOD_INTERVAL 7000   // 7 seconds

void oled_testCycle() {
    uint32_t now = millis();

    if (now - lastSwitch >= MOOD_INTERVAL) {
        lastSwitch = now;

        testIndex = (testIndex + 1) % 6;

        oled_setMood(testMoods[testIndex]);

        Serial.print("Switch mood → ");
        Serial.println(testMoods[testIndex]);
    }

    oled_update();  // keep animation running
}