// Bagian Display: interface dan menu game Labirin (ncurses)

#include <ncurses.h>
#include <string>

#include "display.h"
#include "maze.h"   // getIsiLabirin(), getTinggiLabirin(), getLebarLabirin()

using namespace std;

// Pasangan warna
enum {
    WARNA_DINDING = 1,
    WARNA_PEMAIN  = 2,
    WARNA_KELUAR  = 3,
    WARNA_MERAH   = 4,
    WARNA_JUDUL   = 5
};

// ============================================================
//  UTILITAS INTERNAL
// ============================================================

// Mencetak teks di tengah layar pada baris tertentu
static void cetakTengah(int baris, const string &teks, int atribut = A_NORMAL) {
    int tinggi, lebar;
    getmaxyx(stdscr, tinggi, lebar);
    (void)tinggi;
    int kolom = (lebar - (int)teks.size()) / 2;
    if (kolom < 0) kolom = 0;
    attron(atribut);
    mvaddstr(baris, kolom, teks.c_str());
    attroff(atribut);
}

// Menunggu satu tombol (mode blocking, karena game.cpp memakai timeout(100))
static int tungguTombol() {
    timeout(-1);
    flushinp();
    return getch();
}

// Menu pilihan generik: panah atas/bawah atau W/S, ENTER untuk memilih,
// atau tekan angka langsung. Mengembalikan indeks (0..jumlah-1),
// atau -1 jika menekan Q / ESC.
static int menuPilihan(const string &judul, const string pilihan[], int jumlah,
                       const string &petunjuk) {
    int aktif = 0;
    timeout(-1);

    while (true) {
        erase();
        int tinggi, lebar;
        getmaxyx(stdscr, tinggi, lebar);
        (void)lebar;
        int mulai = tinggi / 2 - jumlah - 3;
        if (mulai < 1) mulai = 1;

        cetakTengah(mulai,     "==============================", COLOR_PAIR(WARNA_JUDUL) | A_BOLD);
        cetakTengah(mulai + 1, judul,                           COLOR_PAIR(WARNA_JUDUL) | A_BOLD);
        cetakTengah(mulai + 2, "==============================", COLOR_PAIR(WARNA_JUDUL) | A_BOLD);

        for (int i = 0; i < jumlah; i++) {
            string baris = (i == aktif ? "> " : "  ") + pilihan[i] + (i == aktif ? " <" : "  ");
            cetakTengah(mulai + 4 + i * 2, baris, i == aktif ? A_REVERSE | A_BOLD : A_NORMAL);
        }
        cetakTengah(mulai + 5 + jumlah * 2, petunjuk, A_DIM);
        refresh();

        int t = getch();
        if (t == KEY_UP   || t == 'w' || t == 'W') aktif = (aktif - 1 + jumlah) % jumlah;
        else if (t == KEY_DOWN || t == 's' || t == 'S') aktif = (aktif + 1) % jumlah;
        else if (t == '\n' || t == KEY_ENTER || t == ' ') return aktif;
        else if (t == 'q' || t == 'Q' || t == 27) return -1;
        else if (t >= '1' && t <= '0' + jumlah) return t - '1';
    }
}

// ============================================================
//  INISIALISASI
// ============================================================
void initTampilan() {
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    set_escdelay(25);

    if (has_colors()) {
        start_color();
        use_default_colors();
        init_pair(WARNA_DINDING, COLOR_BLUE,   -1);
        init_pair(WARNA_PEMAIN,  COLOR_GREEN,  -1);
        init_pair(WARNA_KELUAR,  COLOR_YELLOW, -1);
        init_pair(WARNA_MERAH,   COLOR_RED,    -1);
        init_pair(WARNA_JUDUL,   COLOR_CYAN,   -1);
    }
}

void akhiriTampilan() {
    curs_set(1);
    endwin();
}

// ============================================================
//  MENU UTAMA
// ============================================================
int tampilMenuUtama() {
    const string pilihan[3] = {
        "Mulai Permainan",
        "Instruksi Permainan",
        "Keluar"
    };
    int p = menuPilihan("L A B I R I N", pilihan, 3,
                        "Panah / W S = pilih   ENTER = ok   1-3 = langsung");
    if (p < 0) return MENU_KELUAR;
    return p + 1;
}

// ============================================================
//  MENU PEMILIHAN LEVEL
// ============================================================
int tampilMenuLevel() {
    const string pilihan[4] = {
        "Level 1 - Mudah",
        "Level 2 - Sedang",
        "Level 3 - Sulit",
        "Kembali"
    };
    int p = menuPilihan("PILIH LEVEL", pilihan, 4,
                        "Panah / W S = pilih   ENTER = ok   Q = kembali");
    if (p < 0 || p == 3) return 0;
    return p + 1;
}

// ============================================================
//  TAMPILAN INSTRUKSI PERMAINAN
// ============================================================
void tampilInstruksi() {
    erase();
    int y = 1;
    cetakTengah(y++, "==============================", COLOR_PAIR(WARNA_JUDUL) | A_BOLD);
    cetakTengah(y++, "INSTRUKSI PERMAINAN",            COLOR_PAIR(WARNA_JUDUL) | A_BOLD);
    cetakTengah(y++, "==============================", COLOR_PAIR(WARNA_JUDUL) | A_BOLD);
    y++;

    mvaddstr(y++, 4, "Tujuan:");
    mvaddstr(y, 6, "Antarkan pemain (");
    attron(COLOR_PAIR(WARNA_PEMAIN) | A_BOLD); addstr("P"); attroff(COLOR_PAIR(WARNA_PEMAIN) | A_BOLD);
    addstr(") ke pintu keluar (");
    attron(COLOR_PAIR(WARNA_KELUAR) | A_BOLD); addstr("E"); attroff(COLOR_PAIR(WARNA_KELUAR) | A_BOLD);
    addstr(") sebelum waktu habis.");
    y += 2;

    mvaddstr(y++, 4, "Kontrol:");
    mvaddstr(y++, 6, "W / Panah atas    : gerak ke atas");
    mvaddstr(y++, 6, "S / Panah bawah   : gerak ke bawah");
    mvaddstr(y++, 6, "A / Panah kiri    : gerak ke kiri");
    mvaddstr(y++, 6, "D / Panah kanan   : gerak ke kanan");
    mvaddstr(y++, 6, "Q                 : keluar dari permainan");
    y++;

    mvaddstr(y++, 4, "Simbol:");
    attron(COLOR_PAIR(WARNA_DINDING)); mvaddstr(y, 6, "##"); attroff(COLOR_PAIR(WARNA_DINDING));
    addstr(" : dinding (tidak bisa dilewati)");
    y++;
    attron(COLOR_PAIR(WARNA_PEMAIN) | A_BOLD); mvaddstr(y, 6, "P "); attroff(COLOR_PAIR(WARNA_PEMAIN) | A_BOLD);
    addstr(" : pemain");
    y++;
    attron(COLOR_PAIR(WARNA_KELUAR) | A_BOLD); mvaddstr(y, 6, "E "); attroff(COLOR_PAIR(WARNA_KELUAR) | A_BOLD);
    addstr(" : pintu keluar");
    y += 2;

    mvaddstr(y++, 4, "Aturan:");
    mvaddstr(y++, 6, "- Waktu berkurang tiap detik; waktu habis = GAME OVER.");
    mvaddstr(y++, 6, "- Sampai di E sebelum waktu habis = YOU WIN.");
    y++;

    cetakTengah(y, "Tekan sembarang tombol untuk kembali...", A_DIM);
    refresh();
    tungguTombol();
}

// ============================================================
//  TAMPILAN LABIRIN SAAT BERMAIN
// ============================================================
void tampilkanGame(int level, int y, int x, int waktu, int langkah) {
    erase();

    int tinggiLayar, lebarLayar;
    getmaxyx(stdscr, tinggiLayar, lebarLayar);
    (void)tinggiLayar;

    // Header status
    string status = "LEVEL: " + to_string(level) +
                    "    WAKTU: " + to_string(waktu) + " dtk" +
                    "    LANGKAH: " + to_string(langkah);
    cetakTengah(0, status, COLOR_PAIR(WARNA_JUDUL) | A_BOLD);
    cetakTengah(1, string(status.size(), '='), COLOR_PAIR(WARNA_JUDUL));

    // Labirin (tiap sel = 2 kolom agar proporsional) diletakkan di tengah
    int tinggi = getTinggiLabirin(level);
    int lebar  = getLebarLabirin(level);
    int offY = 3;
    int offX = (lebarLayar - lebar * 2) / 2;
    if (offX < 0) offX = 0;

    for (int i = 0; i < tinggi; i++) {
        for (int j = 0; j < lebar; j++) {
            char c = getIsiLabirin(level, i, j);
            int px = offX + j * 2;

            if (i == y && j == x) {
                attron(COLOR_PAIR(WARNA_PEMAIN) | A_BOLD);
                mvaddstr(offY + i, px, "P ");
                attroff(COLOR_PAIR(WARNA_PEMAIN) | A_BOLD);
            } else if (c == '#') {
                attron(COLOR_PAIR(WARNA_DINDING) | A_REVERSE);
                mvaddstr(offY + i, px, "  ");
                attroff(COLOR_PAIR(WARNA_DINDING) | A_REVERSE);
            } else if (c == 'E') {
                attron(COLOR_PAIR(WARNA_KELUAR) | A_BOLD);
                mvaddstr(offY + i, px, "E ");
                attroff(COLOR_PAIR(WARNA_KELUAR) | A_BOLD);
            }
            // selain itu = jalan kosong, tidak digambar
        }
    }

    cetakTengah(offY + tinggi + 1,
                "W/A/S/D atau panah = gerak    Q = keluar", A_DIM);
    refresh();
}

// ============================================================
//  TAMPILAN YOU WIN / GAME OVER
// ============================================================
void tampilkanHasil(bool menang) {
    erase();

    int y = 3;
    if (menang) {
        int w = COLOR_PAIR(WARNA_PEMAIN) | A_BOLD;
        cetakTengah(y++, " __   _____  _   _  __      _____ _  _ ", w);
        cetakTengah(y++, " \\ \\ / / _ \\| | | | \\ \\    / /_ _| \\| |", w);
        cetakTengah(y++, "  \\ V / (_) | |_| |  \\ \\/\\/ / | || .` |", w);
        cetakTengah(y++, "   |_| \\___/ \\___/    \\_/\\_/ |___|_|\\_|", w);
        y += 2;
        cetakTengah(y++, "SELAMAT! Kamu berhasil keluar dari labirin!", A_BOLD);
    } else {
        int w = COLOR_PAIR(WARNA_MERAH) | A_BOLD;
        cetakTengah(y++, "  ___   _   __  __ ___ ", w);
        cetakTengah(y++, " / __| /_\\ |  \\/  | __|", w);
        cetakTengah(y++, "| (_ |/ _ \\| |\\/| | _| ", w);
        cetakTengah(y++, " \\___/_/ \\_\\_|  |_|___|", w);
        y++;
        cetakTengah(y++, "  _____   _____ ___ ", w);
        cetakTengah(y++, " / _ \\ \\ / / __| _ \\", w);
        cetakTengah(y++, "| (_) \\ V /| _||   /", w);
        cetakTengah(y++, " \\___/ \\_/ |___|_|_\\", w);
        y += 2;
        cetakTengah(y++, "Waktu habis! Coba lagi ya.", A_BOLD);
    }

    y += 2;
    cetakTengah(y, "Tekan sembarang tombol untuk melanjutkan...", A_DIM);
    refresh();
    tungguTombol();
}
