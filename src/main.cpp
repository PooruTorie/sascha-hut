#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>

Adafruit_SSD1306 display(64, 48);

String messages[] = {"IO", "NIO", "No Problemo"};
int pins[] = {33, 4, -1};
String message;
int lastPin = -1;
short int x, minX, maxX;

void changeMessage(const int index) {
    if(index < 0 || index >= std::size(messages)) return;
    message = messages[index];
    int pin = pins[index];
    x = maxX;
    minX = -18 * message.length();
    if (lastPin != pin) {
        if (lastPin != -1) {
            digitalWrite(lastPin, LOW);
            pinMode(lastPin, INPUT);
        }
        if (pin != -1) {
            pinMode(pin, OUTPUT);
            digitalWrite(pin, HIGH);
        }
        lastPin = pin;
    }
}

void setup() {
    Serial.begin(9600);
    display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
    display.setTextSize(3, 2);
    display.setTextColor(WHITE);
    display.setTextWrap(false);
    display.clearDisplay();
    maxX = display.width();
    changeMessage(0);
}

void loop() {
    display.clearDisplay();
    display.setCursor(x,0);
    display.print(message);
    display.display();
    x -= 2;
    if(x < minX) {
        x = maxX;
        changeMessage(random(0, std::size(messages)));
    }
    delay(20);
}