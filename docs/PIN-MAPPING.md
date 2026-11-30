# Pemetaan pin MIDI-ku-kopi C6

## Matriks keyboard 61 tuts

| Jalur | Pin STM32 |
|---|---|
| ROW 1 | PC13 |
| ROW 2 | PC14 |
| ROW 3 | PC15 |
| ROW 4 | PA0 |
| ROW 5 | PA1 |
| ROW 6 | PA2 |
| ROW 7 | PA3 |
| ROW 8 | PA4 |
| COL 1 | PA15 |
| COL 2 | PB3 |
| COL 3 | PB4 |
| COL 4 | PB5 |
| COL 5 | PB6 |
| COL 6 | PB7 |
| COL 7 | PB8 |
| COL 8 | PB9 |

## USB
| Sinyal | Pin |
|---|---|
| D- | PA11 |
| D+ | PA12 |

PA15, PB3, dan PB4 dipakai sebagai GPIO. Firmware menonaktifkan JTAG
dan mempertahankan SWD untuk ST-Link.

Pemetaan ini mengikuti dokumentasi proyek. Pastikan urutan kabel fisik
PCB lama memang sama sebelum uji tombol.
