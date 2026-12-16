#include <Adafruit_NeoPixel.h>

const int RGB_SIGNAL_PIN    = 3;
const int PIXEL_COUNT       = 4;
const int RGB_BRIGHTNESS    = 80;
const int MIN_COLOR_VALUE   = 0;
const int MAX_COLOR_VALUE   = 255;
const int NO_ACTIVE_COLOR   = -1;
const long SERIAL_BAUD      = 9600;
const int SERIAL_TIMEOUT_MS = 25;
const int DELAY_MS          = 20;

Adafruit_NeoPixel rgbDisplay(PIXEL_COUNT, RGB_SIGNAL_PIN, NEO_GRB + NEO_KHZ800);

int previousRed   = NO_ACTIVE_COLOR;
int previousGreen = NO_ACTIVE_COLOR;
int previousBlue  = NO_ACTIVE_COLOR;

void initRgbMatrix() {
  rgbDisplay.begin();
  rgbDisplay.setBrightness(RGB_BRIGHTNESS);
  applyMatrixColor(MIN_COLOR_VALUE, MIN_COLOR_VALUE, MIN_COLOR_VALUE);
}

void clearNonDigitBytes() {
  while (Serial.available() > 0 && !isDigit(Serial.peek())) {
    Serial.read();
  }
}

bool readColorFromUart(int& red, int& green, int& blue) {
  clearNonDigitBytes();
  if (Serial.available() == 0) {
    return false;
  }
  red   = Serial.parseInt();
  green = Serial.parseInt();
  blue  = Serial.parseInt();
  clearNonDigitBytes();
  return true;
}

void applyMatrixColor(int red, int green, int blue) {
  int clampedRed   = constrain(red, MIN_COLOR_VALUE, MAX_COLOR_VALUE);
  int clampedGreen = constrain(green, MIN_COLOR_VALUE, MAX_COLOR_VALUE);
  int clampedBlue  = constrain(blue, MIN_COLOR_VALUE, MAX_COLOR_VALUE);

  for (int pixelIdx = 0; pixelIdx < PIXEL_COUNT; pixelIdx++) {
    rgbDisplay.setPixelColor(pixelIdx, clampedRed, clampedGreen, clampedBlue);
  }
  rgbDisplay.show();
}

void updateMatrixFromUart() {
  int activeRed   = MIN_COLOR_VALUE;
  int activeGreen = MIN_COLOR_VALUE;
  int activeBlue  = MIN_COLOR_VALUE;

  if (!readColorFromUart(activeRed, activeGreen, activeBlue)) {
    return;
  }

  bool isColorChanged = (activeRed != previousRed) || (activeGreen != previousGreen) || (activeBlue != previousBlue);

  if (isColorChanged) { 
    previousRed   = activeRed;
    previousGreen = activeGreen;
    previousBlue  = activeBlue;

    applyMatrixColor(activeRed, activeGreen, activeBlue);
  }
}

void setup() {
  Serial.begin(SERIAL_BAUD);
  Serial.setTimeout(SERIAL_TIMEOUT_MS);
  initRgbMatrix();
}

void loop() {
  updateMatrixFromUart();
  delay(DELAY_MS);
}