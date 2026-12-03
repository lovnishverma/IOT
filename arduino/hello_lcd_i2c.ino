
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <string.h>

// LCD configuration
LiquidCrystal_I2C lcd(0x27, 16, 2);  // Try 0x3F if the LCD is blank

const char NAME[] = "NIELIT ROPAR";

// Universal messages for the display
const char* const messages[] = {
  "LEARN | BUILD | INNOVATE",
  "AI | ML | DATA SCIENCE",
  "WELCOME TO MY DESK",
  "INNOVATION THROUGH AI",
  "THINK. CREATE. REPEAT.",
  "NEVER STOP LEARNING",
  "HAVE A GREAT DAY!"
};

const int MESSAGE_COUNT = sizeof(messages) / sizeof(messages[0]);
const int LCD_COLS = 16;
const int GAP = 4;

// Timing configuration (milliseconds)
const unsigned long SCROLL_INTERVAL = 300;
const unsigned long START_PAUSE = 1500;
const unsigned long STATIC_DURATION = 3000;

int messageIndex = 0;
int scrollPosition = 0;

unsigned long lastStepTime = 0;
unsigned long messageStartTime = 0;

// Display the institute name centered on row 1
void displayName() {
  int len = strlen(NAME);
  int start = (LCD_COLS - len) / 2;

  lcd.setCursor(0, 0);

  for (int i = 0; i < LCD_COLS; i++) {
    int j = i - start;
    lcd.print((j >= 0 && j < len) ? NAME[j] : ' ');
  }
}

// Display a scrolling window of 16 characters
void drawWindow(const char* msg, int pos) {
  int len = strlen(msg);
  int cycle = len + GAP;

  lcd.setCursor(0, 1);

  for (int i = 0; i < LCD_COLS; i++) {
    int idx = (pos + i) % cycle;
    lcd.print(idx < len ? msg[idx] : ' ');
  }
}

// Center a short message on row 2
void drawCentered(const char* msg) {
  int len = strlen(msg);
  int start = (LCD_COLS - len) / 2;

  lcd.setCursor(0, 1);

  for (int i = 0; i < LCD_COLS; i++) {
    int j = i - start;
    lcd.print((j >= 0 && j < len) ? msg[j] : ' ');
  }
}

// Initialize a new message
void startMessage() {
  const char* msg = messages[messageIndex];

  scrollPosition = 0;
  messageStartTime = millis();
  lastStepTime = messageStartTime;

  if (strlen(msg) <= LCD_COLS) {
    drawCentered(msg);
  } else {
    drawWindow(msg, 0);
  }
}

// Move to the next message and repeat indefinitely
void nextMessage() {
  messageIndex = (messageIndex + 1) % MESSAGE_COUNT;
  startMessage();
}

void setup() {
  lcd.init();
  lcd.backlight();
  lcd.clear();

  displayName();
  startMessage();
}

void loop() {
  unsigned long now = millis();
  const char* msg = messages[messageIndex];
  int len = strlen(msg);

  // Short messages remain centered for a fixed duration
  if (len <= LCD_COLS) {
    if (now - messageStartTime >= STATIC_DURATION) {
      nextMessage();
    }

    return;
  }

  // Pause before scrolling a long message
  if (now - messageStartTime < START_PAUSE) {
    return;
  }

  // Scroll one character at each interval
  if (now - lastStepTime >= SCROLL_INTERVAL) {
    lastStepTime = now;
    scrollPosition++;

    // Advance after the message and trailing gap complete one cycle
    if (scrollPosition >= len + GAP) {
      nextMessage();
    } else {
      drawWindow(msg, scrollPosition);
    }
  }
}
