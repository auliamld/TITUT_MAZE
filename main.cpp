
#include <ncurses.h>

#include "display.h"
#include "game.h"
#include "maze.h"
#include "player.h"

int main() {

    // Menyiapkan tampilan game
    initTampilan();

    bool jalan = true;

    while (jalan) {

        // Menampilkan menu utama
        int pilihan = tampilMenuUtama();

        if (pilihan == MENU_MULAI) {

            int level = tampilMenuLevel();

            // Menjalankan game sesuai level
            if (level >= 1 && level <= 3) {
                jalankanGame(level);
            }

        }
        else if (pilihan == MENU_INSTRUKSI) {

            tampilInstruksi();

        }
        else if (pilihan == MENU_KELUAR) {

            jalan = false;

        }
    }

    // Menutup tampilan ncurses
    akhiriTampilan();

    return 0;
}
