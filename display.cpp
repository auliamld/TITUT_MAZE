// Bagian Display: interface dan menu game Labirin (hanya ncurses)

#include <ncurses.h>
#include "display.h"
#include "maze.h"   // getIsiLabirin(), getTinggiLabirin(), getLebarLabirin()

enum { C_DINDING = 1, C_PEMAIN, C_KELUAR, C_MERAH, C_JUDUL };
#define WARNA(c) (COLOR_PAIR(c) | A_BOLD)
#define TENGAH -1

// Cetak teks berwarna; kolom = TENGAH berarti di tengah layar
static void cetak(int baris, int kolom, const char *teks, int atr = A_NORMAL) {
    if (kolom == TENGAH) {
        int n = 0;
        while (teks[n]) n++;
        kolom = (getmaxx(stdscr) - n) / 2;
    }
    attron(atr);
    mvaddstr(baris, kolom < 0 ? 0 : kolom, teks);
    attroff(atr);
}

static int tungguTombol() { timeout(-1); flushinp(); return getch(); }

// Menu generik: W/S/panah, ENTER, atau angka. Q/ESC = -1
static int menuPilihan(const char *judul, const char *pilihan[], int jumlah, const char *petunjuk) {
    int aktif = 0;
    timeout(-1);
    while (true) {
        erase();
        cetak(2, TENGAH, judul, WARNA(C_JUDUL));
        for (int i = 0; i < jumlah; i++)
            cetak(5 + i * 2, TENGAH, pilihan[i], i == aktif ? A_REVERSE | A_BOLD : A_NORMAL);
        cetak(6 + jumlah * 2, TENGAH, petunjuk, A_DIM);

        int t = getch();
        if (t >= 'A' && t <= 'Z') t += 32;   // huruf besar -> kecil
        if (t == KEY_UP || t == 'w')        aktif = (aktif + jumlah - 1) % jumlah;
        else if (t == KEY_DOWN || t == 's') aktif = (aktif + 1) % jumlah;
        else if (t == '\n' || t == ' ')     return aktif;
        else if (t == 'q' || t == 27)       return -1;
        else if (t >= '1' && t <= '0' + jumlah) return t - '1';
    }
}

// ---------- Inisialisasi ----------

void initTampilan() {
    initscr(); cbreak(); noecho(); keypad(stdscr, TRUE); curs_set(0); set_escdelay(25);
    if (has_colors()) {
        start_color();
        use_default_colors();
        int warna[] = {COLOR_BLUE, COLOR_GREEN, COLOR_YELLOW, COLOR_RED, COLOR_CYAN};
        for (int i = 0; i < 5; i++) init_pair(i + 1, warna[i], -1);
    }
}

void akhiriTampilan() { curs_set(1); endwin(); }

// ---------- Menu ----------

int tampilMenuUtama() {
    const char *p[] = {"Mulai Permainan", "Instruksi Permainan", "Keluar"};
    int h = menuPilihan("L A B I R I N", p, 3, "Panah / W S = pilih   ENTER = ok");
    return h < 0 ? MENU_KELUAR : h + 1;
}

int tampilMenuLevel() {
    const char *p[] = {"Level 1 - Mudah", "Level 2 - Sedang", "Level 3 - Sulit", "Kembali"};
    int h = menuPilihan("PILIH LEVEL", p, 4, "Panah / W S = pilih   ENTER = ok   Q = kembali");
    return (h < 0 || h == 3) ? 0 : h + 1;   // 0 = kembali
}

// ---------- Instruksi ----------

void tampilInstruksi() {
    erase();
    cetak(1, TENGAH, "INSTRUKSI PERMAINAN", WARNA(C_JUDUL));
    cetak(4, 4, "Tujuan : antarkan pemain (P) ke pintu keluar (E) sebelum waktu habis.");
    cetak(6, 4, "Kontrol: W/A/S/D atau panah = bergerak,  Q = keluar");
    cetak(7, 4, "Simbol : ## dinding,  P pemain,  E pintu keluar");
    cetak(9, 4, "Waktu habis = GAME OVER.  Sampai di E = YOU WIN.");
    cetak(11, TENGAH, "Tekan sembarang tombol untuk kembali...", A_DIM);
    tungguTombol();
}

// ---------- Tampilan labirin saat bermain ----------

void tampilkanGame(int level, int y, int x, int waktu, int langkah) {
    erase();
    int tinggi = getTinggiLabirin(level), lebar = getLebarLabirin(level);
    int offX = (getmaxx(stdscr) - lebar * 2) / 2, offY = 3;   // 1 sel = 2 kolom
    if (offX < 0) offX = 0;

    attron(WARNA(C_JUDUL));
    mvprintw(0, offX, "LEVEL: %d  WAKTU: %d dtk  LANGKAH: %d", level, waktu, langkah);
    attroff(WARNA(C_JUDUL));

    for (int i = 0; i < tinggi; i++)
        for (int j = 0; j < lebar; j++) {
            char c = getIsiLabirin(level, i, j);
            if (i == y && j == x)  cetak(offY + i, offX + j * 2, "P ", WARNA(C_PEMAIN));
            else if (c == '#')     cetak(offY + i, offX + j * 2, "  ", COLOR_PAIR(C_DINDING) | A_REVERSE);
            else if (c == 'E')     cetak(offY + i, offX + j * 2, "E ", WARNA(C_KELUAR));
        }

    cetak(offY + tinggi + 1, TENGAH, "W/A/S/D atau panah = gerak    Q = keluar", A_DIM);
    refresh();
}

// ---------- YOU WIN / GAME OVER ----------

void tampilkanHasil(bool menang) {
    erase();
    cetak(4, TENGAH, menang ? "*** YOU WIN! ***" : "*** GAME OVER ***", WARNA(menang ? C_PEMAIN : C_MERAH));
    cetak(6, TENGAH, menang ? "SELAMAT! Kamu berhasil keluar dari labirin!" : "Waktu habis! Coba lagi ya.", A_BOLD);
    cetak(9, TENGAH, "Tekan sembarang tombol untuk melanjutkan...", A_DIM);
    tungguTombol();
}
