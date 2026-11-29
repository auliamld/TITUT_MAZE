#ifndef DISPLAY_H
#define DISPLAY_H

// Konstanta menu utama
enum MenuUtama {
    MENU_MULAI = 1,
    MENU_INSTRUKSI = 2,
    MENU_KELUAR = 3
};

// Inisialisasi dan penutupan tampilan
void initTampilan();
void akhiriTampilan();

// Menu
int tampilMenuUtama();
int tampilMenuLevel();

// Instruksi permainan
void tampilInstruksi();

// Tampilan permainan
void tampilkanGame(int level, int y, int x, int waktu, int langkah);

// Tampilan hasil
void tampilkanHasil(bool menang);

#endif

