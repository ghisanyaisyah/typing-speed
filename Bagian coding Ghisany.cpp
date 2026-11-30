    int indeks         = rand() % jumlahKalimat;  
    int posisi         = 0;                   
    int salah          = 0;                    
    bool adaSalah      = false;
    int kataBenar      = 0;
    int kataSelesai    = 0;
    int kalimatSelesai = 0;                    
    int sisa           = batasWaktu;           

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

        mvprintw(9, 5, "Ketik kalimat ini: ");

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
            
