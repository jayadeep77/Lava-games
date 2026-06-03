#include <FastLED.h>

#define WIDTH 8
#define HEIGHT 8
#define NUM_LEDS 64
#define DATA_PIN 6

#define BTN_UP    5
#define BTN_DOWN  4
#define BTN_LEFT  3
#define BTN_RIGHT 2

CRGB leds[NUM_LEDS];

struct Point {
  int x;
  int y;
};

Point player;
Point endLed;

bool obstacles[WIDTH][HEIGHT];

unsigned long lastMove = 0;
const int moveDelay = 120;

// ---------------- XY MAPPING ----------------
int XY(int x, int y) {
  return (y * WIDTH) + x;
}

// ---------------- VALID CHECK ----------------
bool valid(int x, int y) {
  return x >= 0 && x < WIDTH &&
         y >= 0 && y < HEIGHT &&
         !obstacles[x][y];
}

// ---------------- PATH CHECK ----------------
bool pathExists() {
  bool visited[WIDTH][HEIGHT] = {false};

  Point queue[64];
  int front = 0;
  int back = 0;

  queue[back++] = player;
  visited[player.x][player.y] = true;

  int dx[4] = {1, -1, 0, 0};
  int dy[4] = {0, 0, 1, -1};

  while (front < back) {
    Point p = queue[front++];

    if (p.x == endLed.x && p.y == endLed.y) {
      return true;
    }

    for (int i = 0; i < 4; i++) {
      int nx = p.x + dx[i];
      int ny = p.y + dy[i];

      if (valid(nx, ny) && !visited[nx][ny]) {
        visited[nx][ny] = true;
        queue[back++] = {nx, ny};
      }
    }
  }

  return false;
}

// ---------------- GENERATE GAME ----------------
void generateGame() {

  while (true) {

    // Clear obstacles
    for (int x = 0; x < WIDTH; x++) {
      for (int y = 0; y < HEIGHT; y++) {
        obstacles[x][y] = false;
      }
    }

    // Start
    player.x = random(0, WIDTH);
    player.y = random(0, HEIGHT);

    // End
    do {
      endLed.x = random(0, WIDTH);
      endLed.y = random(0, HEIGHT);
    }
    while (
      abs(player.x - endLed.x) +
      abs(player.y - endLed.y) < 6
    );

    // Place 8 obstacles
    int count = 0;

    while (count < 8) {

      int rx = random(0, WIDTH);
      int ry = random(0, HEIGHT);

      if (
        (rx == player.x && ry == player.y) ||
        (rx == endLed.x && ry == endLed.y) ||
        obstacles[rx][ry]
      ) {
        continue;
      }

      obstacles[rx][ry] = true;
      count++;
    }

    // Ensure path exists
    if (pathExists()) {
      break;
    }
  }
}

// ---------------- DRAW ----------------
void drawGame() {

  FastLED.clear();

  // Obstacles
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      if (obstacles[x][y]) {
        leds[XY(x, y)] = CRGB::Red;
      }
    }
  }

  // End
  leds[XY(endLed.x, endLed.y)] = CRGB::Green;

  // Player
  leds[XY(player.x, player.y)] = CRGB::Blue;

  FastLED.show();
}

// ---------------- GAME OVER ----------------
void loseGame() {

  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = CRGB::Red;
  }

  FastLED.show();
  delay(1500);

  generateGame();
}

// ---------------- WIN ----------------
void winGame() {

  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = CRGB::Green;
  }

  FastLED.show();
  delay(1500);

  generateGame();
}

// ---------------- SETUP ----------------
void setup() {

  FastLED.addLeds<WS2812B, DATA_PIN, GRB>(leds, NUM_LEDS);

  pinMode(BTN_UP, INPUT_PULLUP);
  pinMode(BTN_DOWN, INPUT_PULLUP);
  pinMode(BTN_LEFT, INPUT_PULLUP);
  pinMode(BTN_RIGHT, INPUT_PULLUP);

  randomSeed(analogRead(A0));

  generateGame();
}

// ---------------- LOOP ----------------
void loop() {

  if (millis() - lastMove > moveDelay) {

    int newX = player.x;
    int newY = player.y;

    // Single movement only
    if (digitalRead(BTN_UP) == LOW) {
      newY--;
    }
    else if (digitalRead(BTN_DOWN) == LOW) {
      newY++;
    }
    else if (digitalRead(BTN_LEFT) == LOW) {
      newX--;
    }
    else if (digitalRead(BTN_RIGHT) == LOW) {
      newX++;
    }

    // Bounds
    if (newX >= 0 && newX < WIDTH &&
        newY >= 0 && newY < HEIGHT) {

      player.x = newX;
      player.y = newY;

      // Hit obstacle
      if (obstacles[player.x][player.y]) {
        loseGame();
      }

      // Reached end
      if (player.x == endLed.x &&
          player.y == endLed.y) {
        winGame();
      }

      lastMove = millis();
    }
  }

  drawGame();
}