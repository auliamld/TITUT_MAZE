// File utama: menjalankan menu dan loop permainan Labirin (ncurses)

#include "display.h"
#include "game.h"

int main() {
    initTampilan();

    bool jalan = true;
    while (jalan) {
        int pilihan = tampilMenuUtama();

        if (pilihan == MENU_MULAI) {
            int level = tampilMenuLevel();   // 0 = kembali ke menu utama
            if (level >= 1 && level <= 3) {
                jalankanGame(level);
            }
        }
        else if (pilihan == MENU_INSTRUKSI) {
            tampilInstruksi();
        }
        else {   // MENU_KELUAR
            jalan = false;
        }
    }

    akhiriTampilan();
    return 0;
}
