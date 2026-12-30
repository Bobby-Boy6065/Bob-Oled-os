
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>

// ==========================================
// BOB BOT V2.6
// DOOM + ROBOT EYES + GEOMETRY DASH + DINO
// Arduino Nano + SSD1306 128x64 OLED
// ==========================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Buttons
#define BTN_UP 2
#define BTN_FIRE 3
#define BTN_DOWN 4
#define BTN_LEFT 5
#define BTN_RIGHT 6

// Joystick
#define JOY_X A0
#define JOY_Y A1
#define JOY_SW A2

enum GameState {
  MENU,
  GAME,
  ROBOT_EYES,
  DASH,
  DINO,
  ABOUT,
  CONTROLS,
  GAMEOVER,
  VICTORY
};

GameState state = MENU;

bool previousButton[7] = {false};
bool previousJoyButton = false;

bool justPressed(byte pin) {
  bool down = digitalRead(pin) == LOW;
  bool result = down && !previousButton[pin];
  previousButton[pin] = down;
  return result;
}

bool joyJustPressed() {
  bool down = digitalRead(JOY_SW) == LOW;
  bool result = down && !previousJoyButton;
  previousJoyButton = down;
  return result;
}

// ==========================================
// MENU
// ==========================================

int menuChoice = 0;

const char* menuItems[] = {
  "PLAY DOOM",
  "ROBOT EYES",
  "GEOMETRY DASH",
  "CHROME DINO",
  "ABOUT BOB",
  "CONTROLS"
};

void drawMenu() {
  display.clearDisplay();

  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(18, 0);
  display.println(F("BOB BOT"));

  display.setTextSize(1);
  display.setCursor(0, 17);
  display.println(F("V2.6 MINI ARCADE"));

  for (int i = 0; i < 6; i++) {
    int y = 26 + i * 6;

    display.setCursor(12, y);

    if (menuChoice == i)
      display.print(F(">"));
    else
      display.print(F(" "));

    display.print(menuItems[i]);
  }

  display.display();
}

void handleMenu() {
  if (justPressed(BTN_UP)) {
    menuChoice--;
    if (menuChoice < 0) menuChoice = 5;
  }

  if (justPressed(BTN_DOWN)) {
    menuChoice++;
    if (menuChoice > 5) menuChoice = 0;
  }

  if (justPressed(BTN_FIRE)) {
    switch (menuChoice) {
      case 0: startDoom(); break;
      case 1: startEyes(); break;
      case 2: startDash(); break;
      case 3: startDino(); break;
      case 4: state = ABOUT; break;
      case 5: state = CONTROLS; break;
    }
  }
}

// ==========================================
// DOOM GAME
// ==========================================

const char worldMap[8][9] = {
  "########",
  "#......#",
  "#..#...#",
  "#......#",
  "#...#..#",
  "#......#",
  "#......#",
  "########"
};

float playerX = 1.5;
float playerY = 1.5;
float playerAngle = 0.0;

const float PI2 = 6.2831853;
const float FOV = 1.05;

float enemyX[3] = {5.5, 5.5, 2.5};
float enemyY[3] = {1.5, 5.5, 5.5};
bool enemyAlive[3] = {true, true, true};

int score = 0;
int ammo = 30;
int health = 100;

bool muzzleFlash = false;
unsigned long flashTime = 0;
unsigned long lastMove = 0;
unsigned long lastTurn = 0;

bool wallAt(float x, float y) {
  int mx = (int)x;
  int my = (int)y;

  if (mx < 0 || mx >= 8 || my < 0 || my >= 8)
    return true;

  return worldMap[my][mx] == '#';
}

bool canMove(float x, float y) {
  return !wallAt(x, y);
}

float normalizeAngle(float a) {
  while (a > 3.14159) a -= PI2;
  while (a < -3.14159) a += PI2;
  return a;
}

float rayDistance(float angle) {
  float rayX = cos(angle);
  float rayY = sin(angle);
  float distance = 0.05;

  while (distance < 9.0) {
    float x = playerX + rayX * distance;
    float y = playerY + rayY * distance;

    if (wallAt(x, y))
      return distance;

    distance += 0.08;
  }

  return 9.0;
}

void startDoom() {
  playerX = 1.5;
  playerY = 1.5;
  playerAngle = 0;

  for (int i = 0; i < 3; i++)
    enemyAlive[i] = true;

  score = 0;
  ammo = 30;
  health = 100;
  muzzleFlash = false;

  state = GAME;
}

void drawWorld() {
  display.clearDisplay();

  display.drawFastHLine(0, 32, 128, SSD1306_WHITE);
  display.drawFastHLine(0, 52, 128, SSD1306_WHITE);

  for (int x = 0; x < 128; x += 2) {
    float camera = ((float)x / 128.0) - 0.5;
    float rayAngle = playerAngle + camera * FOV;

    float distance = rayDistance(rayAngle);
    distance *= cos(rayAngle - playerAngle);

    if (distance < 0.1) distance = 0.1;

    int wallHeight = (int)(34.0 / distance);
    if (wallHeight > 48) wallHeight = 48;

    int top = 32 - wallHeight / 2;
    if (top < 0) top = 0;

    display.drawFastVLine(x, top, wallHeight, SSD1306_WHITE);
  }

  for (int i = 0; i < 3; i++) {
    if (!enemyAlive[i]) continue;

    float dx = enemyX[i] - playerX;
    float dy = enemyY[i] - playerY;

    float distance = sqrt(dx * dx + dy * dy);
    float targetAngle = atan2(dy, dx);
    float difference = normalizeAngle(targetAngle - playerAngle);

    if (fabs(difference) > FOV / 2.0) continue;
    if (distance > rayDistance(targetAngle)) continue;

    int screenX = 64 + (int)(difference * 100.0);
    int size = (int)(13.0 / distance);

    if (size < 3) size = 3;
    if (size > 11) size = 11;

    display.fillCircle(screenX, 32, size, SSD1306_WHITE);
    display.drawPixel(screenX - 2, 31, SSD1306_BLACK);
    display.drawPixel(screenX + 2, 31, SSD1306_BLACK);
    display.drawLine(screenX - 2, 35, screenX + 2, 35, SSD1306_BLACK);
  }
}

void drawGun() {
  display.fillRect(54, 48, 20, 16, SSD1306_WHITE);
  display.fillRect(59, 42, 10, 9, SSD1306_WHITE);
  display.drawRect(61, 42, 6, 4, SSD1306_BLACK);
  display.drawLine(56, 57, 60, 63, SSD1306_BLACK);
  display.drawLine(72, 57, 68, 63, SSD1306_BLACK);

  if (muzzleFlash)
    display.fillTriangle(64, 36, 55, 43, 73, 43, SSD1306_WHITE);
}

void shoot() {
  if (ammo <= 0) return;

  ammo--;
  muzzleFlash = true;
  flashTime = millis();

  for (int i = 0; i < 3; i++) {
    if (!enemyAlive[i]) continue;

    float dx = enemyX[i] - playerX;
    float dy = enemyY[i] - playerY;

    float distance = sqrt(dx * dx + dy * dy);
    float targetAngle = atan2(dy, dx);
    float difference = normalizeAngle(targetAngle - playerAngle);
    float wallDistance = rayDistance(playerAngle);

    if (fabs(difference) < 0.055 &&
        distance <= wallDistance + 0.1) {
      enemyAlive[i] = false;
      score += 100;
      break;
    }
  }
}

void drawHUD() {
  display.fillRect(0, 0, 128, 9, SSD1306_BLACK);

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.print(F("HP:"));
  display.print(health);

  display.setCursor(48, 0);
  display.print(F("AMMO:"));
  display.print(ammo);

  display.setCursor(99, 0);
  display.print(score / 100);
}

void handleDoom() {
  unsigned long now = millis();

  if (now - lastTurn > 35) {
    if (digitalRead(BTN_LEFT) == LOW)
      playerAngle -= 0.09;

    if (digitalRead(BTN_RIGHT) == LOW)
      playerAngle += 0.09;

    playerAngle = normalizeAngle(playerAngle);
    lastTurn = now;
  }

  if (now - lastMove > 100) {
    float nextX = playerX;
    float nextY = playerY;

    if (digitalRead(BTN_UP) == LOW) {
      nextX += cos(playerAngle) * 0.18;
      nextY += sin(playerAngle) * 0.18;
    }

    if (digitalRead(BTN_DOWN) == LOW) {
      nextX -= cos(playerAngle) * 0.18;
      nextY -= sin(playerAngle) * 0.18;
    }

    if (canMove(nextX, playerY)) playerX = nextX;
    if (canMove(playerX, nextY)) playerY = nextY;

    lastMove = now;
  }

  if (justPressed(BTN_FIRE))
    shoot();

  if (muzzleFlash && now - flashTime > 100)
    muzzleFlash = false;

  bool anyEnemy = false;

  for (int i = 0; i < 3; i++) {
    if (enemyAlive[i]) anyEnemy = true;
  }

  if (!anyEnemy) {
    state = VICTORY;
    return;
  }

  if (ammo <= 0) {
    state = GAMEOVER;
    return;
  }

  drawWorld();

  display.drawFastHLine(61, 32, 7, SSD1306_WHITE);
  display.drawFastVLine(64, 29, 7, SSD1306_WHITE);

  drawGun();
  drawHUD();
  display.display();
}

// ==========================================
// ROBOT EYES
// ==========================================

int eyeMood = 0;
int eyeLookX = 0;
int eyeLookY = 0;

unsigned long lastMoodChange = 0;
unsigned long nextMoodChange = 4000;
unsigned long lastBlink = 0;
unsigned long blinkStart = 0;
unsigned long lastLookChange = 0;

bool blinking = false;

int autoLookX = 0;
int autoLookY = 0;

const char* moodNames[9] = {
  "NEUTRAL", "HAPPY", "ANGRY", "SAD",
  "SURPRISED", "SUSPICIOUS", "SLEEPY",
  "LOVE", "CONFUSED"
};

void chooseRandomMood() {
  int newMood = random(0, 9);

  if (newMood == eyeMood)
    newMood = (newMood + 1) % 9;

  eyeMood = newMood;
  lastMoodChange = millis();
  nextMoodChange = random(3500, 7500);
}

void setEyeMood(int mood) {
  eyeMood = constrain(mood, 0, 8);
  lastMoodChange = millis();
}

void startEyes() {
  eyeMood = 0;
  eyeLookX = 0;
  eyeLookY = 0;

  lastMoodChange = millis();
  nextMoodChange = 3500;
  lastBlink = millis();
  blinking = false;

  state = ROBOT_EYES;
}

void drawHeart(int x, int y) {
  display.fillCircle(x - 2, y - 1, 3, SSD1306_BLACK);
  display.fillCircle(x + 2, y - 1, 3, SSD1306_BLACK);

  display.fillTriangle(
    x - 5, y, x + 5, y, x, y + 6,
    SSD1306_BLACK
  );
}

// UPDATED ROBOT EYE DESIGN
void drawOneEye(int centerX, int centerY, int mood,
                int lookX, int lookY, bool blink) {

  int eyeW = 38;
  int eyeH = 34;

  if (mood == 4) eyeH = 38;
  if (mood == 6) eyeH = 28;

  int left = centerX - eyeW / 2;
  int top = centerY - eyeH / 2;

  // Blink
  if (blink) {
    display.fillRoundRect(
      left + 3, centerY - 2,
      eyeW - 6, 4, 2, SSD1306_WHITE
    );
    return;
  }

  // Large rounded eye
  display.fillRoundRect(
    left, top, eyeW, eyeH, 11, SSD1306_WHITE
  );

  int pupilX = centerX + lookX;
  int pupilY = centerY + lookY;

  if (mood == 7) {
    drawHeart(pupilX, pupilY - 2);
  } else {
    int pupilSize = (mood == 4) ? 5 : 7;

    display.fillCircle(
      pupilX, pupilY, pupilSize, SSD1306_BLACK
    );

    // Eye shine
    display.fillCircle(
      pupilX - 3, pupilY - 3, 2, SSD1306_WHITE
    );
  }

  switch (mood) {
    case 0: // Neutral
      break;

    case 1: // Happy
      display.fillRoundRect(
        left + 1, top + eyeH - 11,
        eyeW - 2, 12, 5, SSD1306_BLACK
      );
      display.drawFastHLine(
        left + 7, top + eyeH - 3,
        eyeW - 14, SSD1306_WHITE
      );
      break;

    case 2: // Angry
      display.fillTriangle(
        left, top,
        left + eyeW, top + 10,
        left, top + 13,
        SSD1306_BLACK
      );
      break;

    case 3: // Sad
      display.fillTriangle(
        left, top + 9,
        left + eyeW, top,
        left + eyeW, top + 14,
        SSD1306_BLACK
      );
      break;

    case 4: // Surprised
      display.drawRoundRect(
        left + 2, top + 2,
        eyeW - 4, eyeH - 4,
        9, SSD1306_BLACK
      );
      break;

    case 5: // Suspicious
      display.fillRoundRect(
        left + 1, top + 1,
        eyeW - 2, 13, 5, SSD1306_BLACK
      );
      break;

    case 6: // Sleepy
      display.fillRoundRect(
        left + 1, top + 1,
        eyeW - 2, 19, 5, SSD1306_BLACK
      );
      display.drawFastHLine(
        left + 6, top + 19,
        eyeW - 12, SSD1306_WHITE
      );
      break;

    case 8: // Confused
      if (centerX < 64) {
        display.fillTriangle(
          left, top,
          left + eyeW, top,
          left, top + 9,
          SSD1306_BLACK
        );
      } else {
        display.fillTriangle(
          left, top,
          left + eyeW, top,
          left + eyeW, top + 9,
          SSD1306_BLACK
        );
      }
      break;
  }
}

void drawRobotEyes() {
  unsigned long now = millis();

  if (now - lastMoodChange > nextMoodChange)
    chooseRandomMood();

  if (!blinking &&
      now - lastBlink > (unsigned long)random(2800, 5000)) {
    blinking = true;
    blinkStart = now;
    lastBlink = now;
  }

  if (blinking && now - blinkStart > 160)
    blinking = false;

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(43, 0);
  display.print(F("BOB BOT"));

  int leftX = 40 + eyeLookX;
  int rightX = 88 + eyeLookX;
  int eyeY = 33 + eyeLookY;

  drawOneEye(
    leftX, eyeY, eyeMood,
    eyeLookX / 2, eyeLookY / 2, blinking
  );

  drawOneEye(
    rightX, eyeY, eyeMood,
    eyeLookX / 2, eyeLookY / 2, blinking
  );

  display.setCursor(0, 57);
  display.print(moodNames[eyeMood]);

  display.setCursor(76, 57);
  display.print(F("JOY:LOOK"));

  display.display();
}

void handleEyes() {
  unsigned long now = millis();

  if (justPressed(BTN_FIRE)) {
    state = MENU;
    return;
  }

  if (justPressed(BTN_UP))
    setEyeMood(1);

  if (justPressed(BTN_DOWN))
    setEyeMood(6);

  if (justPressed(BTN_LEFT))
    eyeLookX = -8;

  if (justPressed(BTN_RIGHT))
    eyeLookX = 8;

  if (joyJustPressed())
    setEyeMood((eyeMood + 1) % 9);

  int joyX = analogRead(JOY_X);
  int joyY = analogRead(JOY_Y);

  int targetX = 0;
  int targetY = 0;

  if (joyX < 350) targetX = -8;
  else if (joyX > 650) targetX = 8;

  if (joyY < 350) targetY = -5;
  else if (joyY > 650) targetY = 5;

  if (targetX != 0)
    eyeLookX = targetX;
  else if (eyeLookX > 0)
    eyeLookX--;
  else if (eyeLookX < 0)
    eyeLookX++;

  if (targetY != 0)
    eyeLookY = targetY;
  else if (eyeLookY > 0)
    eyeLookY--;
  else if (eyeLookY < 0)
    eyeLookY++;

  if (targetX == 0 && targetY == 0 &&
      now - lastLookChange > 1800) {
    autoLookX = random(-5, 6);
    autoLookY = random(-3, 4);
    lastLookChange = now;
  }

  if (targetX == 0 && targetY == 0) {
    if (eyeLookX == 0) eyeLookX = autoLookX;
    if (eyeLookY == 0) eyeLookY = autoLookY;
  }
}

// ==========================================
// GEOMETRY DASH
// ==========================================

int dashPlayerY;
int dashVelocity;
int dashObstacleX;
int dashScore;
bool dashAlive;
unsigned long dashTimer;

void startDash() {
  dashPlayerY = 46;
  dashVelocity = 0;
  dashObstacleX = 128;
  dashScore = 0;
  dashAlive = true;
  dashTimer = millis();

  state = DASH;
}

void drawDash() {
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print(F("GEOMETRY DASH"));
  display.setCursor(100, 0);
  display.print(dashScore);

  display.drawFastHLine(0, 55, 128, SSD1306_WHITE);

  // Player cube
  display.fillRect(15, dashPlayerY, 10, 10, SSD1306_WHITE);
  display.drawRect(15, dashPlayerY, 10, 10, SSD1306_BLACK);

  // Obstacle spikes
  display.fillTriangle(
    dashObstacleX, 55,
    dashObstacleX + 10, 55,
    dashObstacleX + 5, 43,
    SSD1306_WHITE
  );

  display.display();
}

void handleDash() {
  if (justPressed(BTN_FIRE)) {
    state = MENU;
    return;
  }

  if (dashAlive) {
    if (justPressed(BTN_UP) || justPressed(BTN_DOWN)) {
      if (dashPlayerY >= 45)
        dashVelocity = -7;
    }

    if (millis() - dashTimer > 35) {
      dashTimer = millis();

      dashPlayerY += dashVelocity;
      dashVelocity++;

      if (dashPlayerY > 45) {
        dashPlayerY = 45;
        dashVelocity = 0;
      }

      dashObstacleX -= 3;

      if (dashObstacleX < -10) {
        dashObstacleX = 128;
        dashScore++;
      }

      // Collision
      if (dashObstacleX < 25 && dashObstacleX > 8 &&
          dashPlayerY > 34) {
        dashAlive = false;
      }
    }

    drawDash();
  } else {
    display.clearDisplay();
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(18, 10);
    display.println(F("CRASH!"));

    display.setTextSize(1);
    display.setCursor(20, 38);
    display.print(F("SCORE: "));
    display.println(dashScore);
    display.setCursor(5, 54);
    display.print(F("UP TO RETRY / FIRE MENU"));

    display.display();

    if (justPressed(BTN_UP))
      startDash();
  }
}

// ==========================================
// CHROME DINO
// ==========================================

int dinoY;
int dinoVelocity;
int dinoObstacleX;
int dinoScore;
bool dinoAlive;
unsigned long dinoTimer;

void startDino() {
  dinoY = 45;
  dinoVelocity = 0;
  dinoObstacleX = 128;
  dinoScore = 0;
  dinoAlive = true;
  dinoTimer = millis();

  state = DINO;
}

void drawDino() {
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.print(F("CHROME DINO"));

  display.setCursor(100, 0);
  display.print(dinoScore);

  display.drawFastHLine(0, 55, 128, SSD1306_WHITE);

  // Dinosaur body and head
  display.fillRect(15, dinoY + 5, 12, 8, SSD1306_WHITE);
  display.fillRect(22, dinoY, 8, 9, SSD1306_WHITE);
  display.drawPixel(27, dinoY + 2, SSD1306_BLACK);

  // Legs
  display.drawLine(17, dinoY + 12, 16, dinoY + 17, SSD1306_WHITE);
  display.drawLine(24, dinoY + 12, 25, dinoY + 17, SSD1306_WHITE);

  // Cactus obstacle
  display.fillRect(dinoObstacleX, 43, 5, 12, SSD1306_WHITE);
  display.fillRect(dinoObstacleX - 3, 47, 3, 4, SSD1306_WHITE);
  display.fillRect(dinoObstacleX + 5, 46, 3, 4, SSD1306_WHITE);

  display.display();
}

void handleDino() {
  if (justPressed(BTN_FIRE)) {
    state = MENU;
    return;
  }

  if (dinoAlive) {
    if (justPressed(BTN_UP) || justPressed(BTN_DOWN)) {
      if (dinoY >= 45)
        dinoVelocity = -7;
    }

    if (millis() - dinoTimer > 35) {
      dinoTimer = millis();

      dinoY += dinoVelocity;
      dinoVelocity++;

      if (dinoY > 45) {
        dinoY = 45;
        dinoVelocity = 0;
      }

      dinoObstacleX -= 3;

      if (dinoObstacleX < -10) {
        dinoObstacleX = 128;
        dinoScore++;
      }

      if (dinoObstacleX < 30 && dinoObstacleX > 10 &&
          dinoY > 34) {
        dinoAlive = false;
      }
    }

    drawDino();
  } else {
    display.clearDisplay();

    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(18, 10);
    display.println(F("GAME OVER"));

    display.setTextSize(1);
    display.setCursor(20, 38);
    display.print(F("SCORE: "));
    display.println(dinoScore);

    display.setCursor(5, 54);
    display.print(F("UP TO RETRY / FIRE MENU"));

    display.display();

    if (justPressed(BTN_UP))
      startDino();
  }
}

// ==========================================
// ABOUT AND CONTROLS
// ==========================================

void drawAbout() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println(F("ABOUT BOB BOT"));
  display.println();
  display.println(F("BOB BOT V2.6"));
  display.println(F("Arduino Nano"));
  display.println(F("DOOM + ROBOT EYES"));
  display.println(F("GEOMETRY DASH"));
  display.println(F("CHROME DINO"));
  display.println();
  display.println(F("SHOOT TO RETURN"));

  display.display();
}

void drawControls() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.println(F("CONTROLS"));
  display.println();
  display.println(F("UP: Move / Jump"));
  display.println(F("DOWN: Back / Jump"));
  display.println(F("LEFT/RIGHT: Turn"));
  display.println(F("SHOOT: Select / Exit"));
  display.println(F("JOYSTICK: Eye movement"));
  display.println(F("JOY PRESS: Change mood"));

  display.display();
}

// ==========================================
// END SCREENS
// ==========================================

void drawGameOver() {
  display.clearDisplay();

  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 8);
  display.println(F("GAME"));
  display.setCursor(10, 27);
  display.println(F("OVER"));

  display.setTextSize(1);
  display.setCursor(12, 52);
  display.println(F("SHOOT TO MENU"));

  display.display();
}

void drawVictory() {
  display.clearDisplay();

  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(7, 8);
  display.println(F("YOU WIN!"));

  display.setTextSize(1);
  display.setCursor(15, 34);
  display.print(F("SCORE: "));
  display.println(score);

  display.setCursor(10, 53);
  display.println(F("SHOOT TO MENU"));

  display.display();
}

// ==========================================
// SETUP
// ==========================================

void setup() {
  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_FIRE, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_LEFT, INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);

  pinMode(JOY_SW, INPUT_PULLUP);

  Wire.begin();

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true) {}
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(2);
  display.setCursor(10, 15);
  display.println(F("BOB BOT"));

  display.setTextSize(1);
  display.setCursor(25, 42);
  display.println(F("STARTING..."));

  display.display();

  randomSeed(analogRead(A3));

  delay(1200);
}

// ==========================================
// MAIN LOOP
// ==========================================

void loop() {
  switch (state) {
    case MENU:
      handleMenu();
      drawMenu();
      break;

    case GAME:
      handleDoom();
      break;

    case ROBOT_EYES:
      handleEyes();
      drawRobotEyes();
      break;

    case DASH:
      handleDash();
      break;

    case DINO:
      handleDino();
      break;

    case ABOUT:
      drawAbout();
      if (justPressed(BTN_FIRE))
        state = MENU;
      break;

    case CONTROLS:
      drawControls();
      if (justPressed(BTN_FIRE))
        state = MENU;
      break;

    case GAMEOVER:
      drawGameOver();
      if (justPressed(BTN_FIRE))
        state = MENU;
      break;

    case VICTORY:
      drawVictory();
      if (justPressed(BTN_FIRE))
        state = MENU;
      break;
  }

  delay(15);
}
