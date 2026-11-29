// Bagian Display: deklarasi interface dan menu game Labirin (hanya ncurses)

#ifndef DISPLAY_H
#define DISPLAY_H

// Hasil pilihan menu utama (dikembalikan oleh tampilMenuUtama)
enum { MENU_MULAI = 1, MENU_INSTRUKSI = 2, MENU_KELUAR = 3 };

// Inisialisasi dan penutupan ncurses
void initTampilan();
void akhiriTampilan();

// Menu
int tampilMenuUtama();   // MENU_MULAI / MENU_INSTRUKSI / MENU_KELUAR
int tampilMenuLevel();   // 1 = Easy, 2 = Medium, 3 = Hard, 0 = kembali

// Layar
void tampilInstruksi();
void tampilkanGame(int level, int y, int x, int waktu, int langkah);
void tampilkanHasil(bool menang);   // true = YOU WIN, false = GAME OVER

#endif
