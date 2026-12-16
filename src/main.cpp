
#include <Arduino.h>

#define BUTTON_PIN 4

void setup()
{
    Serial.begin(115200);

    pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop()
{
    int buttonState = digitalRead(BUTTON_PIN);

    if (buttonState == LOW)
    {
        Serial.println("Button Pressed");
    }
}
