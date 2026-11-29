#ifndef DISPLAY_H
#define DISPLAY_H

// ============================================================
//  display.h - Interface & menu game Labirin (ncurses)
//  Dipakai oleh game.cpp: tampilkanGame() dan tampilkanHasil()
// ============================================================

// Jumlah level yang tersedia
const int JUMLAH_LEVEL = 3;

// Pilihan menu utama
enum PilihanMenu {
    MENU_MULAI     = 1,
    MENU_INSTRUKSI = 2,
    MENU_KELUAR    = 3
};

// ---------- Inisialisasi ncurses ----------
void initTampilan();      // panggil sekali di awal main()
void akhiriTampilan();    // panggil sekali sebelum program selesai

// ---------- Menu & layar ----------
int  tampilMenuUtama();   // mengembalikan 1..3 (lihat PilihanMenu)
int  tampilMenuLevel();   // mengembalikan 1..JUMLAH_LEVEL, atau 0 = kembali
void tampilInstruksi();   // layar cara bermain

// ---------- Tampilan saat bermain (dipanggil dari game.cpp) ----------
// y = baris pemain, x = kolom pemain, waktu = sisa detik, langkah = jumlah langkah
void tampilkanGame(int level, int y, int x, int waktu, int langkah);

// menang == true  -> layar YOU WIN
// menang == false -> layar GAME OVER (waktu habis)
void tampilkanHasil(bool menang);

#endif // DISPLAY_H
