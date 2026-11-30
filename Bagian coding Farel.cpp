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
