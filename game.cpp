// Bagian Nadine Imup Game System

#include <ncurses.h> 

#include "game.h"    
#include "maze.h"    
#include "player.h"  
#include "display.h" 

// Fungsi buat jalanin game
void jalankanGame(int level) {

    Player pemain;

    // posisi awal pemain
    pemain.x = 1;
    pemain.y = 1;

    int waktu = getWaktuLevel(level); 
    int langkah = 0; 
    int tick = 0; 

    bool menang = false; 
    bool keluar = false; 

    // Input dicek setiap 100 milidetik
    timeout(100);

    // Game jalan selama waktu masih ada
    while (waktu > 0) {

        // Nampilin tampilan game
        tampilkanGame(
            level,
            pemain.y,
            pemain.x,
            waktu,
            langkah
        );

         // Baca tombol yang ditekan
        int tombol = getch();

        // Keluar kalau tekan Q
        if (tombol == 'q' || tombol == 'Q') {
            keluar = true;
            break;
        }

       // Gerakin pemain dan hitung langkahnya
        if (gerakPemain(level, tombol, pemain)) {
            langkah++;
        }

         // Cek apakah pemain sudah sampai pintu keluar
        if (getIsiLabirin(level, pemain.y, pemain.x) == 'E') {
            menang = true;
            break;
        }

        // itung waktu permainan
        tick++;

        // Waktu berkurang setiap 10 tick
        if (tick >= 10) {
            waktu--;
            tick = 0;
        }
    }

    // brhenti kalau pemain memilih keluar
    if (keluar) {
        return;
    }

     // Nampilin hasil permainan
    tampilkanHasil(menang);
}