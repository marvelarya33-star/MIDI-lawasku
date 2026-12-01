#include <Arduino.h>
#include "USBAPI.h"
#include "PluggableUSB.h"
#include "MIDIUSB.h"

// MIDI-ku-kopi C6
// USB MIDI CONNECTION TEST ONLY
// No keyboard matrix

#define USB_LED PB10

bool usbStarted = false;
bool ledState = false;

unsigned long lastBlink = 0;

void setup() {
pinMode(USB_LED, OUTPUT);
digitalWrite(USB_LED, LOW);

usbStarted = USB_Begin();

}

void loop() {
unsigned long now = millis();

if (!usbStarted || !USB_Running()) {
    if (now - lastBlink >= 200) {
        lastBlink = now;
        ledState = !ledState;
        digitalWrite(USB_LED, ledState);
    }
    return;
}

// Process incoming USB MIDI packets
while (MidiUSB.available() > 0) {
    MidiUSB.read();
}

// USB connection indicator
if (USB_Connected()) {
    digitalWrite(USB_LED, HIGH);
} else {
    if (now - lastBlink >= 500) {
        lastBlink = now;
        ledState = !ledState;
        digitalWrite(USB_LED, ledState);
    }
}

delay(2);

}
