#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define I2C_ADDRESS 0x3C

#define SDA_PIN 6
#define SCL_PIN 7

Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Eye positions
int eyeY = 32;
int leftEyeX = 40;
int rightEyeX = 88;

// Eye sizes
int eyeRadius = 16;
int pupilRadius = 5;

void drawEyes(int offsetX, int offsetY)
{
    display.clearDisplay();

    // Left eye white
    display.fillCircle(leftEyeX, eyeY, eyeRadius, SH110X_WHITE);
    // Right eye white
    display.fillCircle(rightEyeX, eyeY, eyeRadius, SH110X_WHITE);

    // Left pupil (black)
    display.fillCircle(leftEyeX + offsetX, eyeY + offsetY, pupilRadius, SH110X_BLACK);
    // Right pupil (black)
    display.fillCircle(rightEyeX + offsetX, eyeY + offsetY, pupilRadius, SH110X_BLACK);

    display.display();
}

void setup()
{
    // Wire.begin();
    Wire.begin(SDA_PIN, SCL_PIN);
    display.begin(I2C_ADDRESS, true);
}

void loop()
{
    // Center
    drawEyes(0, 0);
    delay(300);

    // Look left
    drawEyes(-6, 0);
    delay(300);

    // Look right
    drawEyes(6, 0);
    delay(300);

    // Look up
    drawEyes(0, -4);
    delay(300);

    // Look down
    drawEyes(0, 4);
    delay(300);
}
