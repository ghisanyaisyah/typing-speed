#include <ncurses.h>
#include <unistd.h>
#include <ctime>
#include <cstdlib>
#include <cstring>
#include <windows.h>
using namespace std;

const int WAKTU_EASY   = 40;
const int WAKTU_MEDIUM = 30;
const int WAKTU_HARD   = 15;

const double TARGET_WPM = 30.0;   

const int KOLOM_AWAL = 5;    
const int KOLOM_MAKS = 55;   

int main() {

    const char* kalimat[] = {
        "hidup sekedar hidup monyet pun hidup pintar sekedar pintar gajah pun pintar",
        "pernah gk ready pernah, pernah gk ready pernah",
        "pucuk ubi pucuk kangkung banyak bunyi pecah muncung",
        "yo ndak tau kok tanya saya",
        "ke ambon a akhlak bon semua direbonkan",
        "saya akan kembali ke kota saya solo, sebagai rakyat biasa",
        "ayo ayo ganyang fufufafa ganyang fufufafa sekarang juga",
        "dihina hina saya diam, tapi hari ini saya akan lawan",
        "mbg mas bahlil ganteng, buah apa yang paling manis, buahlil tambah ganteng aja"
    };
    int jumlahKalimat = 9;

    srand(time(0));

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    start_color();
    init_pair(1, COLOR_GREEN,  COLOR_BLACK);
    init_pair(2, COLOR_RED,    COLOR_BLACK);
    init_pair(3, COLOR_YELLOW, COLOR_BLACK);

    
    int         batasWaktu = 0;
    const char* namaLevel  = "";
    int         pilihan;

    while (batasWaktu == 0) {
        clear();
        attron(COLOR_PAIR(3));
        mvprintw(2, 5, "=== GAME TYPING SPEED ===");
        attroff(COLOR_PAIR(3));

        mvprintw(4, 5, "Ketik kalimat yang muncul secepat mungkin.");
        mvprintw(6, 5, "Pilih level:");
        mvprintw(7, 5, "  [1] Easy   (%d detik)", WAKTU_EASY);
        mvprintw(8, 5, "  [2] Medium (%d detik)", WAKTU_MEDIUM);
        mvprintw(9, 5, "  [3] Hard   (%d detik)", WAKTU_HARD);
        mvprintw(11, 5, "Tekan 1, 2, atau 3: ");
        refresh();

        pilihan = getch();

        switch (pilihan) {
            case '1':
                batasWaktu = WAKTU_EASY;
                namaLevel  = "EASY";
                break;
            case '2':
                batasWaktu = WAKTU_MEDIUM;
                namaLevel  = "MEDIUM";
                break;
            case '3':
                batasWaktu = WAKTU_HARD;
                namaLevel  = "HARD";
                break;
            default:
                attron(COLOR_PAIR(2));
                mvprintw(13, 5, "Pilihan tidak valid! Coba lagi.");
                attroff(COLOR_PAIR(2));
                refresh();
                Sleep(800);
                break;
        }
    }

    
    clear();
    attron(COLOR_PAIR(3));
    mvprintw(2, 5, "=== LEVEL %s ===", namaLevel);
    attroff(COLOR_PAIR(3));
    mvprintw(4, 5, "Waktu bermain: %d detik.", batasWaktu);
    mvprintw(6, 5, "Tekan tombol apa saja untuk mulai...");
    refresh();
    getch();

    
    int  indeks         = rand() % jumlahKalimat;  
    int  posisi         = 0;                       
    int  salah          = 0;                      
    bool adaSalah       = false;                   
    int  kataBenar      = 0;                     
    int  kataSelesai    = 0;                       
    int  kalimatSelesai = 0;                       
    int  sisa           = batasWaktu;

    nodelay(stdscr, TRUE);
    time_t mulai = time(0);

    
    while (sisa > 0) {

        sisa = batasWaktu - (int)(time(0) - mulai);

        int ch = getch();
        if (ch != ERR) {

            if (ch == kalimat[indeks][posisi]) {
                posisi++;

                
                bool kataTuntas = (ch == ' ') || (posisi == (int)strlen(kalimat[indeks]));

                if (kataTuntas) {
                    kataSelesai++;
                    if (!adaSalah) {
                        kataBenar++;     
                    }
                    adaSalah = false;    
                }

                
                if (posisi == (int)strlen(kalimat[indeks])) {
                    kalimatSelesai++;
                    indeks = rand() % jumlahKalimat;
                    posisi = 0;
                }

            } else if (ch >= 32 && ch <= 126) {
                salah++;
                adaSalah = true;
            }
        }

        
        erase();

        attron(COLOR_PAIR(3));
        mvprintw(1, 5, "=== LEVEL %s ===", namaLevel);
        attroff(COLOR_PAIR(3));

        if (sisa < 0) sisa = 0;
        mvprintw(3, 5, "Waktu : %2d detik", sisa);
        mvprintw(4, 5, "[");
        for (int i = 0; i < batasWaktu; i++) {
            if (i < sisa) mvprintw(4, 6 + i, ">");
        }
        mvprintw(4, 6 + batasWaktu, "]");

        mvprintw(6, 5, "Kata benar : %d", kataBenar);
        mvprintw(7, 5, "Salah      : %d", salah);

        mvprintw(9, 5, "Ketik kalimat ini:");

        int baris = 11;
        int kolom = KOLOM_AWAL;

        for (int i = 0; i < (int)strlen(kalimat[indeks]); i++) {
            char c = kalimat[indeks][i];

            if (c == ' ' && kolom >= KOLOM_MAKS) {
                baris++;
                kolom = KOLOM_AWAL;
                continue;
            }

            if (i < posisi) {
                attron(COLOR_PAIR(1));            
                mvprintw(baris, kolom, "%c", c);
                attroff(COLOR_PAIR(1));
            } else {
                mvprintw(baris, kolom, "%c", c);  
            }
            kolom++;
        }

        refresh();
        Sleep(10);
    }

    
    double menit   = batasWaktu / 60.0;
    double wpm     = kataBenar / menit;           

    double akurasi = 0.0;
    if (kataSelesai > 0) {
        akurasi = (kataBenar * 100.0) / kataSelesai;   
    }

    double nilai = (wpm / TARGET_WPM) * akurasi;
    if (nilai > 100) {
        nilai = 100;
    }

    const char* predikat;
    int         warna;

    if (nilai >= 90) {
        predikat = "A - JosJis";
        warna = 1;
    } else if (nilai >= 75) {
        predikat = "B - Uhuy";
        warna = 3;
    } else if (nilai >= 60) {
        predikat = "C - ok";
        warna = 3;
    } else {
        predikat = "D - hell nah";
        warna = 2;
    }

    
    nodelay(stdscr, FALSE);
    flushinp();
    clear();

    attron(COLOR_PAIR(2));
    mvprintw(2, 5, "=== WAKTU HABIS! (Level %s) ===", namaLevel);
    attroff(COLOR_PAIR(2));

    mvprintw(4, 5, "Kalimat selesai : %d", kalimatSelesai);
    mvprintw(5, 5, "Kata selesai    : %d", kataSelesai);
    mvprintw(6, 5, "Kata benar      : %d", kataBenar);
    mvprintw(7, 5, "Ketikan salah   : %d", salah);
    mvprintw(8, 5, "Kecepatan (WPM) : %.1f", wpm);
    mvprintw(9, 5, "Akurasi         : %.1f %%", akurasi);
    mvprintw(11, 5, "Nilai           : %.1f", nilai);

    mvprintw(12, 5, "Predikat        : ");
    attron(COLOR_PAIR(warna));
    mvprintw(12, 23, "%s", predikat);
    attroff(COLOR_PAIR(warna));

    mvprintw(14, 5, "Tekan ENTER untuk keluar...");
    refresh();

    Sleep(1000);

    int tombol = getch();
    while (tombol != '\n' && tombol != KEY_ENTER && tombol != '\r') {
        tombol = getch();
    }

    endwin();
    return 0;
}
