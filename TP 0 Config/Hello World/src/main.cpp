#include <M5Unified.h>

void setup(void)
{
  auto cfg = M5.config();
  // Initialize M5Stack CoreS3
  M5.begin(cfg);
  // initialize Serial for debugging
  Serial.begin(115200);

  // Configure the built-in display
  M5.Display.setRotation(1);  // Landscape mode
  M5.Display.setTextSize(2);
  M5.Display.setTextColor(WHITE, BLACK);
  M5.Display.fillScreen(BLACK);

  // Display welcome message
  M5.Display.setCursor(0, 0);
  M5.Display.println("M5Stack CoreS3");
  M5.Display.println("Hello IUT !");
  M5.Display.printf("Display: %dx%d\n", M5.Display.width(), M5.Display.height());

  delay(2000);
  M5.Display.fillScreen(BLACK);
}

void loop(void)
{
  // Draw random circles on the display
  int x = random(M5.Display.width());
  int y = random(M5.Display.height());
  int r = random(10, 30);
  uint16_t color = random(0xFFFF);

  M5.Display.fillCircle(x, y, r, color);
  Serial.println("Je dessine un cercle de rayon " + String(r));

  // Draw random rectangles
  x = random(M5.Display.width());
  y = random(M5.Display.height());
  int w = random(20, 60);
  int h = random(20, 60);
  color = random(0xFFFF);

  M5.Display.fillRect(x, y, w, h, color);
  Serial.println("Je dessine un rectangle de " + String(w) + "x" + String(h));

  delay(10);
}