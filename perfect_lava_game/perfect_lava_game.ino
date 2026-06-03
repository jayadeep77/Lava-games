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

bool hideObstacles = false;
unsigned long obstacleTimer = 0;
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

  // Clear obstacles
  for (int x = 0; x < WIDTH; x++) {
    for (int y = 0; y < HEIGHT; y++) {
      obstacles[x][y] = false;
    }
  }

  int placed = 0;

  while (placed < 10) {

    int rx = random(WIDTH);
    int ry = random(HEIGHT);

    bool adjacent = false;

    // Check nearby LEDs
    for (int dx = -1; dx <= 1; dx++) {
      for (int dy = -1; dy <= 1; dy++) {

        int nx = rx + dx;
        int ny = ry + dy;

        if (nx >= 0 && nx < WIDTH &&
            ny >= 0 && ny < HEIGHT) {

          if (obstacles[nx][ny]) {
            adjacent = true;
          }

        }
      }
    }

    // Place obstacle only if not adjacent
    if (!adjacent && !obstacles[rx][ry]) {
      obstacles[rx][ry] = true;
      placed++;
    }
  }

  // Player start
 // Random player position
while (true) {

  int px = random(WIDTH);
  int py = random(HEIGHT);

  if (!obstacles[px][py]) {

    player.x = px;
    player.y = py;
    break;
  }
}

// Random goal position
while (true) {

  int gx = random(WIDTH);
  int gy = random(HEIGHT);

  if (!obstacles[gx][gy] &&
      !(gx == player.x && gy == player.y)) {

    endLed.x = gx;
    endLed.y = gy;
    break;
  }
}

  hideObstacles = false;
  obstacleTimer = millis();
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

// ---------------- DRAW GAME ----------------
void drawGame() {

  FastLED.clear();

  // Hide for 5 seconds
  if (millis() - obstacleTimer > 5000) {
    hideObstacles = true;
  }

  // First show red obstacles
  if (!hideObstacles) {

    for (int x = 0; x < WIDTH; x++) {
      for (int y = 0; y < HEIGHT; y++) {

        if (obstacles[x][y]) {
        leds[XY(x, y)] = CRGB(255, 0, 255);
        }

      }
    }

  }
  else {

    // After 5 sec show player + goal
    leds[XY(player.x, player.y)] = CRGB::Blue;
    leds[XY(endLed.x, endLed.y)] = CRGB::Green;

  }

  FastLED.show();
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