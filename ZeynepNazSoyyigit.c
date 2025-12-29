#include <stdio.h>
#include <stdlib.h>

int esitMi(char *s1, char *s2) {
    while (*s1 && (*s1 == *s2)) { s1++; s2++; }
    return (*s1 == '\0' && *s2 == '\0');
}


void buyut(char *s) {
    while (*s) {
        if (*s >= 'a' && *s <= 'z') *s -= 32;
        s++;
    }
}


void kopyala(char *hedef, char *kaynak) {
    int i = 0;
    while (kaynak[i] != '\0') {
        hedef[i] = kaynak[i];
        i++;
    }
    hedef[i] = '\0';
}


void dosyayaYaz(char kitaplar[][100], int *okundu, float *puanlar, int adet) {
    FILE *f = fopen("kullanici_verileri.txt", "w");
    if (f != NULL) {
        for (int i = 0; i < adet; i++) {
            char gecici[100];
            kopyala(gecici, kitaplar[i]);
            for (int j = 0; gecici[j]; j++) if (gecici[j] == ' ') gecici[j] = '_';
            fprintf(f, "%s %d %.1f\n", gecici, okundu[i], puanlar[i]);
        }
        fclose(f);
    }
}


int main() {
    int toplam = 150;
    char (*kitaplar)[100] = calloc(toplam, 100);
    char (*yazarlar)[100] = calloc(toplam, 100);
    char (*turler)[100]   = calloc(toplam, 100);
    char (*altTurler)[100]= calloc(toplam, 100);
    int *yazarGrup        = calloc(toplam, sizeof(int));
    int *okundu           = calloc(toplam, sizeof(int));
    float *puanlar        = calloc(toplam, sizeof(float));


    char *isimler[] = {
        "Suc ve Ceza", "Anna Karenina", "Savas ve Baris", "Karamazov Kardesler", "Budala", "Olu Canlar", "Babalar ve Ogullar", "Dirilis", "Ezilenler", "Haci Murat",
        "Kumarbaz", "Genc Werther'in Acilari", "Sefiller", "Notre Dame'in Kamburu", "Madame Bovary", "Vadideki Zambak", "Goriot Baba", "Kirmizi ve Siyah", "Parma Manastiri", "Oliver Twist",
        "Buyuk Umutlar", "Iki Sehrin Hikayesi", "Jane Eyre", "Ugurultulu Tepeler", "Gurur ve Onyargi", "Emma", "Moby Dick", "Maceraci Simplicissimus", "Don Kisot", "Robinson Crusoe",
        "Gulliver'in Gezileri", "David Copperfield", "Ivanhoe", "Utopya", "Denemeler", "Prens", "Toplum Sozlesmesi", "Boyle Buyurdu Zerdust", "Devlet", "Solen",
        "Safahat", "Cile", "Mesnevi", "Yunus Emre Divani", "Rubailer", "Kendi Gokkubbemiz", "Han Duvarlari", "Otuz Bes Yas", "Monna Rosa", "Hasretinden Prangalar Eskittim",
        "Memleketimden Insan Manzaralari", "Gece Yarisi", "Sair Evlenmesi", "Makber", "Eylul", "Mai ve Siyah", "Ask-i Memnu", "Yaprak Dokumu", "Calikusu", "Kuyucakli Yusuf",
        "Icimizdeki Seytan", "Kurk Mantolu Madonna", "Dokuzuncu Hariciye Kogusu", "Fatih-Harbiye", "Yaban", "Sinekli Bakkal", "Atesden Gomlek", "Vurun Kahpeye", "Kuyruklu Yildiz Altinda Bir Izdivac", "Gulyabani",
        "Mufettis", "Donusum", "Satranc", "Bilinmeyen Bir Kadinin Mektubu", "Amok Kosucusu", "Olaganustu Bir Gece", "Ay Isigi Sokagi", "Korku", "Mecburiyet", "Yakici Sir",
        "Semaver", "Sarnic", "Mahalle Kahvesi", "Luzumsuz Adam", "Kumpanya", "Alemisdag'da Var Bir Yilan", "Son Kuslar", "Degirmen", "Ses", "Yeni Dunya",
        "Kasagi", "Falaka", "Yuksek Okceler", "Bomba", "Pembe Incili Kaftan", "Beyaz Lale", "Diyet", "Forsa", "Primo Turk Cocugu", "Harem",
        "Hamlet", "Macbeth", "Kral Lear", "Othello", "Romeo ve Juliet", "Venedik Taciri", "Firtina", "Antonius ve Kleopatra", "Julius Caesar", "Yanlisliklar Komedisi",
        "Antigone", "Kral Oedipus", "Elektra", "Medea", "Faust", "Cimri", "Tartuffe", "Kibarlik Budalasi", "Hastalik Hastasi", "Don Juan",
        "Mizantrop", "Gokturkler", "Vatan Yahut Silistre", "Zavalli Cocuk", "Akif Bey", "Gulyabani", "Kosebasi", "Paydos", "Bir Pazar Gunu", "Kiralik Konak",
        "Murtaza", "Hanimin Ciftligi", "Bereketli Topraklar Uzerinde", "Eskici ve Ogullari", "Yilanlarin Ocu", "Kaplumbagalar", "Tirpan", "Ince Memed", "Yer Demir Gok Bakir", "Demirciler Carsisi Cinayeti",
        "Tutunamayanlar", "Tehlikeli Oyunlar", "Anayurt Oteli", "Aylak Adam", "Puslu Kitalar Atlasi", "Amat", "Suskunlar", "Sevgili Arsiz Olum", "Berci Kristin Cop Masallari", "Gece"
    };

    char *y_isimler[] = {
        "Dostoyevski", "Tolstoy", "Tolstoy", "Dostoyevski", "Dostoyevski", "Gogol", "Turgenyev", "Tolstoy", "Dostoyevski", "Tolstoy",
        "Dostoyevski", "Goethe", "Victor Hugo", "Victor Hugo", "Flaubert", "Balzac", "Balzac", "Stendhal", "Stendhal", "Dickens",
        "Dickens", "Dickens", "Charlotte Bronte", "Emily Bronte", "Jane Austen", "Jane Austen", "Melville", "Grimmelshausen", "Cervantes", "Daniel Defoe",
        "Jonathan Swift", "Dickens", "Walter Scott", "Thomas More", "Montaigne", "Machiavelli", "Rousseau", "Nietzsche", "Platon", "Platon",
        "Mehmet Akif", "Necip Fazil", "Mevlana", "Yunus Emre", "Omer Hayyam", "Yahya Kemal", "Faruk Nafiz", "Cahit Sitki", "Sezai Karakoc", "Ahmed Arif",
        "Nazim Hikmet", "Nazim Hikmet", "Sinasi", "Abdulhak Hamit", "Mehmet Rauf", "Halit Ziya", "Halit Ziya", "Resat Nuri", "Resat Nuri", "Sabahattin Ali",
        "Sabahattin Ali", "Sabahattin Ali", "Peyami Safa", "Peyami Safa", "Yakup Kadri", "Halide Edip", "Halide Edip", "Halide Edip", "Huseyin Rahmi", "Huseyin Rahmi",
        "Gogol", "Kafka", "Zweig", "Zweig", "Zweig", "Zweig", "Zweig", "Zweig", "Zweig", "Zweig",
        "Sait Faik", "Sait Faik", "Sait Faik", "Sait Faik", "Sait Faik", "Sait Faik", "Sait Faik", "Sabahattin Ali", "Sabahattin Ali", "Sabahattin Ali",
        "Omer Seyfettin", "Omer Seyfettin", "Omer Seyfettin", "Omer Seyfettin", "Omer Seyfettin", "Omer Seyfettin", "Omer Seyfettin", "Omer Seyfettin", "Omer Seyfettin", "Omer Seyfettin",
        "Shakespeare", "Shakespeare", "Shakespeare", "Shakespeare", "Shakespeare", "Shakespeare", "Shakespeare", "Shakespeare", "Shakespeare", "Shakespeare",
        "Sofokles", "Sofokles", "Sofokles", "Euripides", "Goethe", "Moliere", "Moliere", "Moliere", "Moliere", "Moliere",
        "Moliere", "Nazim Hikmet", "Namik Kemal", "Namik Kemal", "Namik Kemal", "Huseyin Rahmi", "Ahmet Kutsi Tecer", "Cevat Fehmi Baskut", "Cevat Fehmi Baskut", "Yakup Kadri",
        "Orhan Kemal", "Orhan Kemal", "Orhan Kemal", "Orhan Kemal", "Fakir Baykurt", "Fakir Baykurt", "Fakir Baykurt", "Yasar Kemal", "Yasar Kemal", "Yasar Kemal",
        "Oguz Atay", "Oguz Atay", "Yusuf Atilgan", "Yusuf Atilgan", "Ihsan Oktay Anar", "Ihsan Oktay Anar", "Ihsan Oktay Anar", "Latife Tekin", "Latife Tekin", "Bilge Karasu"
    };
    

    for(int i = 0; i < toplam; i++) {
        kopyala(kitaplar[i], isimler[i]);
        kopyala(yazarlar[i], y_isimler[i]);
        if (i < 40) { kopyala(turler[i], "ROMAN"); kopyala(altTurler[i], (i < 20 ? "DRAM" : "ROMANTIK")); yazarGrup[i] = (i < 20 ? 1 : 2); } 
        else if (i < 80) { kopyala(turler[i], "SIIR"); kopyala(altTurler[i], (i < 60 ? "MISTIK" : "LIRIK")); yazarGrup[i] = (i < 60 ? 3 : 4); } 
        else if (i < 120) { kopyala(turler[i], "HIKAYE"); kopyala(altTurler[i], (i < 100 ? "MODERN" : "GERCEKCI")); yazarGrup[i] = (i < 100 ? 5 : 6); } 
        else { kopyala(turler[i], "TIYATRO"); kopyala(altTurler[i], (i < 135 ? "TRAJEDI" : "KOMEDI")); yazarGrup[i] = (i < 135 ? 7 : 8); }
    }

    FILE *f = fopen("kullanici_verileri.txt", "r");
    if (f != NULL) {
        char gecici[100];
        for (int i = 0; i < toplam; i++) {
            if (fscanf(f, "%s %d %f", gecici, &okundu[i], &puanlar[i]) != 3) break;
        }
        fclose(f);
    }
    

    char arananTur[100], favAltTur[100] = "";
    int devam = 1;
   

    printf("--- 150 Kitaplik Gelismis Oneri Sistemi ---\n");

    while (devam) {
        int gecerli = 0;
        while (!gecerli) {
            printf("\nTur seciniz (ROMAN, SIIR, HIKAYE, TIYATRO): ");
            scanf("%s", arananTur);
            buyut(arananTur);
            if (esitMi(arananTur, "ROMAN") || esitMi(arananTur, "SIIR") || esitMi(arananTur, "HIKAYE") || esitMi(arananTur, "TIYATRO")) gecerli = 1;
            else printf("[!] Gecersiz tur, tekrar deneyin.\n");
        }


        int enIyiGrup = -1;
        float maxPuan = 0;
        for (int i = 0; i < toplam; i++) {
            if (okundu[i] == 1 && puanlar[i] > maxPuan) {
                maxPuan = puanlar[i];
                enIyiGrup = yazarGrup[i];
            }
        }
        int secilen = -1;
       

        for (int i = 0; i < toplam; i++) {
            if (okundu[i] == 0 && esitMi(turler[i], arananTur) && esitMi(altTurler[i], favAltTur)) {
                secilen = i; break;
            }
        }


        if (secilen == -1 && enIyiGrup != -1) {
            for (int i = 0; i < toplam; i++) {
                if (okundu[i] == 0 && esitMi(turler[i], arananTur) && yazarGrup[i] == enIyiGrup) {
                    secilen = i; break;
                }
            }
        }


        if (secilen == -1) {
            for (int i = 0; i < toplam; i++) {
                if (okundu[i] == 0 && esitMi(turler[i], arananTur)) {
                    secilen = i; break;
                }
            }
        }
        

        if (secilen != -1) {
            printf("\n==> ONERILEN: %s\nYazar: %s\nAlt Tur: %s\n", kitaplar[secilen], yazarlar[secilen], altTurler[secilen]);
            printf("Okudunuz mu? (1: Evet, 0: Hayir): ");
            int cevap; scanf("%d", &cevap);
       

            if (cevap == 1) {
                okundu[secilen] = 1;
                printf("Puani (1-5): ");
                scanf("%f", &puanlar[secilen]);
                if (puanlar[secilen] >= 4) kopyala(favAltTur, altTurler[secilen]);
                dosyayaYaz(kitaplar, okundu, puanlar, toplam);
                printf("[Bilgi] Kayit basarili.\n");
            }
        } else printf("\nBu turde yeni onerimiz kalmadi.\n");

        printf("\nBaska islem yapmak ister misiniz? (1: Evet, 0: Hayir): ");
        scanf("%d", &devam);
    }


    printf("\n***********************************************");
    printf("\n* *");
    printf("\n* kayitlariniz güvenle saklandi.         *");
    printf("\n* keyifli okumalar!              *");
    printf("\n* *");
    printf("\n***********************************************\n");

    free(kitaplar); free(yazarlar); free(turler); free(altTurler); 
    free(yazarGrup); free(okundu); free(puanlar);
  
    
    return 0;
}