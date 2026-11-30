# Rencana pengujian C6

1. Pastikan chip terdeteksi sebagai STM32F103C6T6 oleh ST-Link.
2. Jalankan GitHub Actions dan pastikan build berhasil.
3. Periksa ukuran Flash dan RAM pada log build.
4. Flash hanya setelah build sukses dan ukuran sesuai batas chip.
5. Sambungkan USB ke HP/komputer dan pastikan perangkat MIDI terdeteksi.
6. Uji satu tombol dahulu, kemudian semua 61 tombol.
7. Pastikan tuts paling kiri mengirim note 60 sesuai konfigurasi ORG.
8. Catat hasil sebelum mengaktifkan fitur tambahan.

Jangan membongkar atau mengubah PCB lama selama tahap verifikasi ini.
