#include <Arduino.h>
#include "USBComposite.h"

#define USB_LED PB10

USBMIDI midi;
unsigned long lastBlink = 0;
bool ledState = false;

void setup() {
pinMode(USB_LED, OUTPUT);
digitalWrite(USB_LED, LOW);

midi.begin();

}

void loop() {
unsigned long now = millis();

while (midi) {
    midi.poll();
    break;
}

if (now - lastBlink >= 500) {
    lastBlink = now;
    ledState = !ledState;
    digitalWrite(USB_LED, ledState ? HIGH : LOW);
}

}
