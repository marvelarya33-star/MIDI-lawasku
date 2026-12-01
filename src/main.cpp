#include <Arduino.h>
#include "USBAPI.h"
#include "PluggableUSB.h"
#include "MIDIUSB.h"

#define USB_LED PB10

unsigned long lastBlink = 0;
bool ledState = false;

void setup() {
pinMode(USB_LED, OUTPUT);
digitalWrite(USB_LED, LOW);

MidiUSB.available();
USB_Begin();

while (!USB_Running()) {
    delay(5);
}

}

void loop() {
while (MidiUSB.available() > 0) {
MidiUSB.read();
}

unsigned long now = millis();

if (now - lastBlink >= 500) {
    lastBlink = now;
    ledState = !ledState;
    digitalWrite(USB_LED, ledState ? HIGH : LOW);
}

delay(2);

}
