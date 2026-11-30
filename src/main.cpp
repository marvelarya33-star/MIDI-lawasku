#include <Arduino.h>
#include "USBAPI.h"
#include "PluggableUSB.h"
#include "MIDIUSB.h"
#include <stm32f1xx.h>

// MIDI-ku-kopi C6 - tahap uji inti
// Target: STM32F103C6T6 (32 KB Flash, 10 KB SRAM)
// Fokus: USB-MIDI + matriks keyboard 61 tuts.
// Tombol panel, pitch-bend, dan LED tidak diaktifkan pada tahap ini.

// Urutan ROW sesuai pemetaan terdokumentasi.
static const uint32_t rowPins[8] = {
    PC13, PC14, PC15, PA0, PA1, PA2, PA3, PA4
};

// Urutan COL keyboard sesuai pemetaan terdokumentasi.
static const uint32_t colPins[8] = {
    PA15, PB3, PB4, PB5, PB6, PB7, PB8, PB9
};

static const uint8_t MIDI_CHANNEL = 0;
static const uint8_t FIRST_KEY_NOTE = 60; // Tuts paling kiri: C5 pada ORG
static const uint8_t VELOCITY = 100;
static const uint8_t DEBOUNCE_LIMIT = 5;

// Simpan hanya 61 posisi yang dipakai.
// RAM: 61 byte status + 61 byte debounce.
static uint8_t keyState[61] = {0};
static uint8_t keyDebounce[61] = {0};

static void sendNote(uint8_t note, bool pressed) {
    midiEventPacket_t packet;

    if (pressed) {
        packet = {
            0x09,
            (uint8_t)(0x90 | MIDI_CHANNEL),
            note,
            VELOCITY
        };
    } else {
        packet = {
            0x08,
            (uint8_t)(0x80 | MIDI_CHANNEL),
            note,
            0
        };
    }

    MidiUSB.sendMIDI(packet);
}

static void setupMatrix() {
    // Nonaktifkan JTAG agar PA15, PB3, PB4 dapat menjadi GPIO.
    // SWD tetap aktif untuk ST-Link.
    RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;
    AFIO->MAPR = (AFIO->MAPR & ~(0x7UL << 24)) | (0x2UL << 24);

    for (uint8_t i = 0; i < 8; ++i) {
        pinMode(rowPins[i], INPUT_PULLUP);
        pinMode(colPins[i], INPUT_PULLUP);
    }
}

static void scanKeyboard() {
    for (uint8_t row = 0; row < 8; ++row) {
        pinMode(rowPins[row], OUTPUT_OPEN_DRAIN);
        digitalWrite(rowPins[row], LOW);
        delayMicroseconds(80);

        for (uint8_t col = 0; col < 8; ++col) {
            const uint8_t index = (uint8_t)(row * 8 + col);
            if (index >= 61) {
                continue;
            }

            const bool pressed = (digitalRead(colPins[col]) == LOW);
            const uint8_t newState = pressed ? 1 : 0;

            if (newState == keyState[index]) {
                keyDebounce[index] = 0;
            } else {
                if (keyDebounce[index] < DEBOUNCE_LIMIT) {
                    ++keyDebounce[index];
                }

                if (keyDebounce[index] >= DEBOUNCE_LIMIT) {
                    keyState[index] = newState;
                    keyDebounce[index] = 0;
                    sendNote((uint8_t)(FIRST_KEY_NOTE + index), pressed);
                }
            }
        }

        pinMode(rowPins[row], INPUT_PULLUP);
    }
}

void setup() {
    setupMatrix();
    USB_Begin();
}

void loop() {
    // Kosongkan paket USB-MIDI masuk agar endpoint tetap diproses.
    midiEventPacket_t packet;
    do {
        packet = MidiUSB.read();
    } while (packet.header != 0);

    scanKeyboard();
    MidiUSB.flush();
}
