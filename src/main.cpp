
#include <Arduino.h>
#include "USBAPI.h"
#include "PluggableUSB.h"
#include "MIDIUSB.h"

// MIDI-ku-kopi C6
// TES USB MIDI SAJA
// Tanpa matriks keyboard

#define USB_LED PB10

bool usbStarted = false;
unsigned long lastBlink = 0;
bool ledState = false;

void setup() {
    pinMode(USB_LED, OUTPUT);
    digitalWrite(USB_LED, LOW);

    // Daftarkan perangkat MIDI USB
    MidiUSB.available();

    // Mulai USB
    usbStarted = USB_Begin();
}

void loop() {
    unsigned long now = millis();

    // USB gagal dimulai
    if (!usbStarted || !USB_Running()) {
        if (now - lastBlink >= 150) {
            lastBlink = now;
            ledState = !ledState;
            digitalWrite(USB_LED, ledState);
        }
        return;
    }

    // USB berhasil terhubung ke host
    if (USB_Connected()) {
        digitalWrite(USB_LED, HIGH);
    } else {
        // USB siap, tetapi belum dikonfigurasi host
        if (now - lastBlink >= 500) {
            lastBlink = now;
            ledState = !ledState;
            digitalWrite(USB_LED, ledState);
        }
    }

    delay(2);
}
