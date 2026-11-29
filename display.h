// Bagian Display: deklarasi interface dan menu game Labirin (ncurses)
#ifndef DISPLAY_H
#define DISPLAY_H

// Hasil pilihan menu utama
enum { MENU_MULAI = 1, MENU_INSTRUKSI = 2, MENU_KELUAR = 3 };

void initTampilan();      // mulai ncurses (warna, keypad, dll)
void akhiriTampilan();    // tutup ncurses

int  tampilMenuUtama();   // MENU_MULAI / MENU_INSTRUKSI / MENU_KELUAR
int  tampilMenuLevel();   // 1-3 = level, 0 = kembali
void tampilInstruksi();   // layar instruksi permainan

// Gambar labirin + status; (y, x) = posisi pemain
void tampilkanGame(int level, int y, int x, int waktu, int langkah);

// Layar akhir: true = YOU WIN, false = GAME OVER
void tampilkanHasil(bool menang);

#endif
