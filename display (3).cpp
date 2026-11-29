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
    int h = menuPilihan("M A Z E", p, 3, "Panah / W S = pilih   ENTER = ok");
    return h < 0 ? MENU_KELUAR : h + 1;
}

int tampilMenuLevel() {
    const char *p[] = {"Level 1 - Easy", "Level 2 - Medium", "Level 3 - Hard", "Kembali"};
    int h = menuPilihan("PILIH LEVEL", p, 4, "Panah / W S = pilih   ENTER = ok   Q = kembali");
    return (h < 0 || h == 3) ? 0 : h + 1;   // 0 = kembali
}

// ---------- Instruksi ----------

void tampilInstruksi() {
    erase();
    cetak(1, TENGAH, "INSTRUKSI PERMAINAN", WARNA(C_JUDUL));
    cetak(4, 4, "Tujuan : antarkan pemain (P) ke pintu keluar (E) sebelum waktu habis.");
    cetak(6, 4, "Kontrol: W/A/S/D atau panah = bergerak,  Q = keluar");
    cetak(7, 4, "Simbol : garis = dinding,  P pemain,  E pintu keluar");
    cetak(9, 4, "Waktu habis = GAME OVER.  Sampai di E = YOU WIN.");
    cetak(11, TENGAH, "Tekan sembarang tombol untuk kembali...", A_DIM);
    tungguTombol();
}

// ---------- Tampilan labirin saat bermain ----------

// Apakah sel (i,j) adalah dinding? (aman untuk di luar batas)
static bool adaDinding(int level, int tinggi, int lebar, int i, int j) {
    if (i < 0 || j < 0 || i >= tinggi || j >= lebar) return false;
    return getIsiLabirin(level, i, j) == '#';
}

// Pilih karakter garis tipis sesuai dinding tetangga (atas/bawah/kiri/kanan)
static chtype karakterDinding(int level, int tinggi, int lebar, int i, int j) {
    int m = 0;
    if (adaDinding(level, tinggi, lebar, i - 1, j)) m |= 1;  // atas
    if (adaDinding(level, tinggi, lebar, i + 1, j)) m |= 2;  // bawah
    if (adaDinding(level, tinggi, lebar, i, j - 1)) m |= 4;  // kiri
    if (adaDinding(level, tinggi, lebar, i, j + 1)) m |= 8;  // kanan

    switch (m) {
        case 1: case 2: case 3:   return ACS_VLINE;
        case 4: case 8: case 12:  return ACS_HLINE;
        case 10: return ACS_ULCORNER;
        case 6:  return ACS_URCORNER;
        case 9:  return ACS_LLCORNER;
        case 5:  return ACS_LRCORNER;
        case 11: return ACS_LTEE;
        case 7:  return ACS_RTEE;
        case 14: return ACS_TTEE;
        case 13: return ACS_BTEE;
        case 15: return ACS_PLUS;
        default: return ACS_BULLET;   // dinding sendirian
    }
}

void tampilkanGame(int level, int y, int x, int waktu, int langkah) {
    erase();
    int tinggi = getTinggiLabirin(level), lebar = getLebarLabirin(level);
    int offX = (getmaxx(stdscr) - lebar) / 2, offY = 2;   // 1 sel = 1 kolom
    if (offX < 0) offX = 0;

    attron(WARNA(C_JUDUL));
    mvprintw(0, offX, "LEVEL:%d WAKTU:%d LANGKAH:%d", level, waktu, langkah);
    attroff(WARNA(C_JUDUL));

    for (int i = 0; i < tinggi; i++)
        for (int j = 0; j < lebar; j++) {
            char c = getIsiLabirin(level, i, j);
            if (i == y && j == x)
                cetak(offY + i, offX + j, "P", WARNA(C_PEMAIN));
            else if (c == '#') {
                attron(COLOR_PAIR(C_DINDING));
                mvaddch(offY + i, offX + j, karakterDinding(level, tinggi, lebar, i, j));
                attroff(COLOR_PAIR(C_DINDING));
            }
            else if (c == 'E')
                cetak(offY + i, offX + j, "E", WARNA(C_KELUAR));
        }

    cetak(offY + tinggi + 1, TENGAH, "W/A/S/D atau panah = gerak   Q = keluar", A_DIM);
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
