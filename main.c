#include <stdio.h>
#include <stdlib.h>

// İşletim sistemine göre ekran temizleme makrosu
void ekraniTemizle() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Oyun tahtasını çizen fonksiyon
void tahtayiCiz(const char tahta[]) {
    ekraniTemizle();
    printf("\n=== XOX OYUNU ===\n\n");
    printf("  %c | %c | %c \n", tahta[0], tahta[1], tahta[2]);
    printf(" ---|---|---\n");
    printf("  %c | %c | %c \n", tahta[3], tahta[4], tahta[5]);
    printf(" ---|---|---\n");
    printf("  %c | %c | %c \n\n", tahta[6], tahta[7], tahta[8]);
}

// Kazanma durumunu kontrol eden fonksiyon (1: Kazanan var, 0: Devam)
int kazananKontrol(const char t[]) {
    // Olası 8 kazanma kombinasyonu (yatay, dikey, çapraz)
    const int kombinasyonlar[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8}, // Yatay
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8}, // Dikey
        {0, 4, 8}, {2, 4, 6}             // Çapraz
    };

    for (int i = 0; i < 8; i++) {
        if (t[kombinasyonlar[i][0]] == t[kombinasyonlar[i][1]] &&
            t[kombinasyonlar[i][1]] == t[kombinasyonlar[i][2]]) {
            return 1;
        }
    }
    return 0;
}

// Hatalı girişlerde tampon belleği (buffer) temizler
void tamponTemizle() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int main() {
    char tahta[9] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
    int hamleSayisi = 0;
    int secim;
    char aktifOyuncu;

    while (hamleSayisi < 9) {
        tahtayiCiz(tahta);
        aktifOyuncu = (hamleSayisi % 2 == 0) ? 'X' : 'O';
        
        printf("Oyuncu %c, hamle yapmak istediginiz kutuyu secin (1-9): ", aktifOyuncu);
        
        // Harf veya geçersiz karakter girilmesini engelleme
        if (scanf("%d", &secim) != 1) {
            tamponTemizle();
            continue;
        }

        // 1-9 aralığı ve kutunun boş olup olmadığı kontrolü
        if (secim < 1 || secim > 9 || tahta[secim - 1] == 'X' || tahta[secim - 1] == 'O') {
            continue;
        }

        // Hamleyi tahtaya işle
        tahta[secim - 1] = aktifOyuncu;
        hamleSayisi++;

        // İlk 4 hamlede kazanan olamayacağı için 5. hamleden itibaren kontrol et
        if (hamleSayisi >= 5 && kazananKontrol(tahta)) {
            tahtayiCiz(tahta);
            printf("Tebrikler! Oyuncu %c kazandi!\n", aktifOyuncu);
            return 0;
        }
    }

    tahtayiCiz(tahta);
    printf("Oyun berabere bitti!\n");
    return 0;
}

