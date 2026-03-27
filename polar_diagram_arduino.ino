#include <Arduino_GigaDisplay_GFX.h>
#include <ArduinoGraphics.h>
#include <math.h>

GigaDisplay_GFX display;

#define BLACK 0x0000
#define WHITE 0xffff

// Define an array of HTML colors (in RGB565 format)
uint16_t colors[] = {
  0x488f31,  // Red (HTML color code: #FF0000)
  0x6ca257,  // Green (HTML color code: #00FF00)
  0x8eb67c,  // Blue (HTML color code: #0000FF)
  0xafc9a2,  // Yellow (HTML color code: #FFFF00)
  0xd0ddc9,  // Magenta (HTML color code: #FF00FF)
  0xf1f1f1,  // Cyan (HTML color code: #00FFFF)
  0xf3d0d1,  // Orange (HTML color code: #FFA500)
  0xf2afb2,   // Purple (HTML color code: #800080)
  0xee8e94,  // Orange (HTML color code: #FFA500)
  0xe76b77,   // Purple (HTML color code: #800080)
  0xde425b   // Purple (HTML color code: #800080)
};

const int NUM_COLORS = sizeof(colors) / sizeof(colors[0]);

const int NUM_ANGLES = 24;
const int NUM_SPEEDS = 9;

float twa[NUM_ANGLES] = {
  0, 44.5, 44.5, 42.1, 41, 40.4, 40.1, 39.9, 40.4, 42,
  52, 60, 75, 90, 110, 120, 135, 150, 144.9, 144.9,
  147.3, 148.5, 157.7, 169.6
};

float speeds[NUM_ANGLES][NUM_SPEEDS] = {
  {0, 0, 0, 0, 0, 0, 0, 0, 0},
  {2.93, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 4.09, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 4.84, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 5.42, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 5.82, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 5.97, 0, 0, 0},
  {0, 0, 0, 0, 0, 0, 6.04, 0, 0},
  {0, 0, 0, 0, 0, 0, 0, 6.05, 0},
  {0, 0, 0, 0, 0, 0, 0, 0, 5.99},
  {3.3, 4.49, 5.39, 6.04, 6.44, 6.63, 6.7, 6.73, 6.66},
  {3.52, 4.75, 5.65, 6.26, 6.64, 6.84, 6.93, 6.98, 6.95},
  {3.65, 4.92, 5.84, 6.44, 6.8, 7.04, 7.22, 7.39, 7.44},
  {3.63, 5, 6.05, 6.71, 7.07, 7.3, 7.43, 7.72, 7.93},
  {3.64, 5.05, 6.14, 6.79, 7.2, 7.57, 7.91, 8.39, 8.7},
  {3.49, 4.86, 5.96, 6.68, 7.11, 7.5, 7.88, 8.63, 9.31},
  {3.05, 4.32, 5.42, 6.28, 6.83, 7.22, 7.6, 8.38, 9.37},
  {2.51, 3.66, 4.7, 5.57, 6.28, 6.78, 7.15, 7.85, 8.6},
  {2.66, 0, 0, 0, 0, 0, 0, 0, 0},
  {0, 3.87, 0, 0, 0, 0, 0, 0, 0},
  {0, 0, 4.84, 0, 0, 0, 0, 0, 0},
  {0, 0, 0, 5.65, 0, 0, 0, 0, 0},
  {0, 0, 0, 0, 5.94, 0, 0, 0, 0},
  {0, 0, 0, 0, 0, 6.23, 0, 0, 0}
};

void setup() {
  display.begin();
  display.fillScreen(0x0000);  // Fill screen black


  int centerX = display.width() / 2;
  int centerY = display.height() / 2;
  float scale = 22.5;  // pixels per knot
  int radius = 180;

  // Draw concentric rings for speed reference
  //display.setColor(0x7BEF);  // Grey
  for (int r = 30; r <= radius; r += 30) {
    //display.noFill();
    display.drawCircle(centerX, centerY, r, WHITE);
  }

  // Draw radial lines every 30 degrees
  for (int angle = 0; angle < 360; angle += 30) {
    float rad = radians(angle);
    int x1 = centerX + cos(rad) * radius;
    int y1 = centerY - sin(rad) * radius;
    display.drawLine(centerX, centerY, x1, y1, WHITE);
  }

  // Plot each speed data set
  for (int s = 0; s < NUM_SPEEDS; s++) {
    // Pick the color for this TWS using the modulus operator
    uint16_t currentColor = colors[s % NUM_COLORS];

    int prevX = -1, prevY = -1;

    for (int i = 0; i < NUM_ANGLES; i++) {
      float spd = speeds[i][s];
      if (spd <= 0) continue;

      float angle_rad = radians(twa[i]);
      float r = spd * scale;

      int x = centerX + cos(angle_rad) * r;
      int y = centerY - sin(angle_rad) * r;

      if (prevX != -1) {
        display.drawLine(prevX, prevY, x, y, currentColor);
      }

      display.fillCircle(x, y, 2, WHITE);

      prevX = x;
      prevY = y;
    }
  }

  display.setTextColor(WHITE);
  //display.setFont(1);
  display.setCursor(10, 10);
  display.setTextSize(3); //adjust text size
  display.print("Hanse 315 Polar Diagram");
}

void loop() {
  // Nothing in loop
}


