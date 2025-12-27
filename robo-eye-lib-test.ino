// I has all the features!
// all features test for RoboEyes library with Adafruit SH1106 OLED display

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <FluxGarage_RoboEyes.h>

// ===== OLED settings =====
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define I2C_ADDRESS 0x3C
#define SDA_PIN 6
#define SCL_PIN 7

Adafruit_SH1106G display = Adafruit_SH1106G(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// ===== RoboEyes instance =====
RoboEyes<Adafruit_SH1106G> roboEyes(display);

void setup()
{
    Serial.begin(115200);
    delay(250); // wait for OLED to power up
    Wire.begin(SDA_PIN, SCL_PIN);

    // Initialize display
    if (!display.begin(I2C_ADDRESS, true))
    {
        Serial.println("OLED not found");
        while (1)
            ;
    }
    display.clearDisplay();
    display.display();

    // Initialize RoboEyes
    roboEyes.begin(SCREEN_WIDTH, SCREEN_HEIGHT, 100); // width, height, max framerate

    // ===== Automated behaviors =====
    roboEyes.setAutoblinker(ON, 3, 2); // auto blink: active, interval(sec), variation(sec)
    roboEyes.setIdleMode(ON, 2, 2);    // idle movement: active, interval(sec), variation(sec)

    // ===== Eye shapes =====
    roboEyes.setWidth(36, 36);
    roboEyes.setHeight(36, 36);
    roboEyes.setBorderradius(8, 8);
    roboEyes.setSpacebetween(10);

    // ===== Modes & expressions =====
    roboEyes.setCyclops(OFF);
    roboEyes.setMood(DEFAULT);
    roboEyes.setPosition(DEFAULT);
    roboEyes.setCuriosity(ON);

    // ===== Flickering =====
    roboEyes.setHFlicker(ON, 2);
    roboEyes.setVFlicker(ON, 2);

    // ===== Startup animation =====
    roboEyes.anim_confused();
    delay(500);
    roboEyes.anim_laugh();
    delay(500);
}

void loop()
{
    // Always update RoboEyes for smooth animation
    roboEyes.update();

    // ===== Random emotion generator =====
    static unsigned long lastEmotion = 0;
    if (millis() - lastEmotion > 5000)
    { // every 5 seconds
        lastEmotion = millis();
        int r = random(0, 6); // pick 0-5

        switch (r)
        {
        case 0:
            roboEyes.setMood(DEFAULT);
            break;
        case 1:
            roboEyes.setMood(HAPPY);
            break;
        case 2:
            roboEyes.setMood(TIRED);
            break;
        case 3:
            roboEyes.setMood(ANGRY);
            break;
        case 4:
            roboEyes.setMood(HAPPY);
            roboEyes.anim_laugh();
            break;
        case 5:
            roboEyes.anim_confused();
            break;
        }
    }
}
