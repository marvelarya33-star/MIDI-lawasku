# MIDI-ku-kopi C6

Varian eksperimen terpisah dari proyek utama **MIDI-ku-kopi** untuk
STM32F103C6T6.

## Target
- MCU: STM32F103C6T6
- Flash: 32 KB
- SRAM: 10 KB
- Clock: 72 MHz
- Upload: ST-Link
- Fungsi tahap pertama: USB-MIDI + matriks keyboard 61 tuts

## Yang sengaja belum diaktifkan
- Tombol panel
- Pitch-bend
- LED indikator

Fitur tersebut baru dipertimbangkan setelah USB-MIDI dan 61 tuts lolos uji
serta kapasitas Flash/RAM hasil build diketahui.

## Pemetaan matriks
ROW: PC13, PC14, PC15, PA0, PA1, PA2, PA3, PA4
COL: PA15, PB3, PB4, PB5, PB6, PB7, PB8, PB9

USB D-: PA11
USB D+: PA12

## Build
Jalankan `pio run -e bluepill_f103c6`.

Jangan flash sebelum GitHub Actions berhasil build dan ukuran firmware
diperiksa. Firmware ini belum dinyatakan lulus uji perangkat keras.
