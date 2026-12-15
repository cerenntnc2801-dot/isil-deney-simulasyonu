#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define N 8
#define C_SU 4186.0

void satirOku(char *buf, int boyut)
{
    if (fgets(buf, boyut, stdin) == NULL) {
        printf("\nGirdi sona erdi, program kapatılıyor.\n");
        exit(0);
    }
    if (strchr(buf, '\n') == NULL) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF)
            ;
    }
    *(buf + strcspn(buf, "\r\n")) = '\0';
}

void sayiOku(const char *mesaj, double *deger)
{
    char buf[64], *son, *p;
    while (1) {
        printf("%s", mesaj);
        satirOku(buf, sizeof buf);
        for (p = buf; *p != '\0'; p++)
            if (*p == ',')
                *p = '.';
        *deger = strtod(buf, &son);
        if (son != buf) {
            while (*son == ' ' || *son == '\t')
                son++;
            if (*son == '\0' && *deger - *deger == 0.0)
                return;
        }
        printf("Uyarı: Geçerli bir sayı giriniz.\n");
    }
}


void pozitifOku(const char *mesaj, double *deger)
{
    sayiOku(mesaj, deger);
    *deger = (*deger < 0) ? -*deger : *deger;
}


void isiMiktari(const double *c, const double *m, const double *dT, double *s)
{
    for (int i = 0; i < N; i++)
        *(s + i) = *m * *(c + i) * *dT;
}

void sicaklikDegisimi(const double *c, const double *Q, const double *m, double *s)
{
    for (int i = 0; i < N; i++)
        *(s + i) = *Q / (*m * *(c + i));
}

void kutleOlcumu(const double *rho, const double *V, double *s)
{
    for (int i = 0; i < N; i++)
        *(s + i) = *(rho + i) * *V;
}

void isiSigasi(const double *rho, const double *c, const double *V, double *s)
{
    for (int i = 0; i < N; i++)
        *(s + i) = *(rho + i) * *V * *(c + i);
}

void boycaUzama(const double *alfa, const double *L0, const double *dT, double *s)
{
    for (int i = 0; i < N; i++)
        *(s + i) = *L0 * *(alfa + i) * *dT * 1000.0;
}

void hacimceGenlesme(const double *alfa, const double *V0, const double *dT, double *s)
{
    for (int i = 0; i < N; i++)
        *(s + i) = *V0 * (3.0 * *(alfa + i)) * *dT * 1e6;
}

void isiIletimi(const double *k, const double *A, const double *d,
                const double *T1, const double *T2, double *s)
{
    for (int i = 0; i < N; i++)
        *(s + i) = *(k + i) * *A * (*T1 - *T2) / *d;
}

void isiticiSuresi(const double *c, const double *m, const double *dT,
                   const double *P, double *s)
{
    for (int i = 0; i < N; i++)
        *(s + i) = *m * *(c + i) * *dT / *P;
}

void isilDenge(const double *c, const double *m1, const double *T1,
               const double *m2, const double *T2, double *s)
{
    for (int i = 0; i < N; i++)
        *(s + i) = (*m1 * *(c + i) * *T1 + *m2 * C_SU * *T2)
                   / (*m1 * *(c + i) + *m2 * C_SU);
}


void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis)
{
    *maxIndis = 0;
    *minIndis = 0;
    for (int i = 1; i < n; i++) {
        double v = *(sonuclar + i);
        double tol = 1e-12 * (v < 0 ? -v : v);
        if (v - *(sonuclar + *maxIndis) > tol)
            *maxIndis = i;
        if (*(sonuclar + *minIndis) - v > tol)
            *minIndis = i;
    }
}


void adYazdir(const char *ad)
{
    int uzunluk = 0;
    for (const char *p = ad; *p != '\0'; p++)
        if (((unsigned char)*p & 0xC0) != 0x80)
            uzunluk++;
    printf("%s%*s", ad, 12 - uzunluk, "");
}

void sureYazdir(double t)
{
    long long toplam = (long long)(t + 0.5);
    printf("%lld:%02lld", toplam / 60, toplam % 60);
}


int deneyYap(int secim, const char *muhendis, const char *sicil,
             const char **malzemeler, const double *c, const double *rho,
             const double *alfa, const double *k)
{
    const char *adlar[9] = {"Isı Miktarı", "Sıcaklık Değişimi", "Kütle Ölçümü",
        "Isı Sığası", "Boyca Uzama", "Hacimce Genleşme", "Isı İletimi",
        "Isıtıcı Süresi", "Isıl Denge (Kalorimetre)"};
    const char *semboller[9] = {"Q", "ΔT", "m", "C", "ΔL", "ΔV", "P", "t", "T_son"};
    const char *birimler[9] = {"J", "°C", "kg", "J/K", "mm", "cm³", "W", "s", "°C"};
    const char *sembol = *(semboller + secim - 1);
    const char *birim = *(birimler + secim - 1);
    double x = 0, y = 0, z = 0, w = 0;
    int enB, enK;

    double *s = malloc(N * sizeof *s);
    if (s == NULL) {
        printf("Uyarı: Sonuç dizisi için bellek ayrılamadı!\n");
        return 0;
    }

    printf("\n--- %s Deneyi: Değerleri giriniz ---\n", *(adlar + secim - 1));
    switch (secim) {
    case 1:
        pozitifOku("Kütle m (kg): ", &x);
        sayiOku("Sıcaklık değişimi ΔT (°C): ", &y);
        break;
    case 2:
        sayiOku("Verilen ısı Q (J): ", &x);
        pozitifOku("Kütle m (kg): ", &y);
        while (y == 0) {
            printf("Uyarı: Kütle sıfır olamaz.\n");
            pozitifOku("Kütle m (kg): ", &y);
        }
        break;
    case 3:
    case 4:
        pozitifOku("Numune hacmi V (m³): ", &x);
        break;
    case 5:
        pozitifOku("İlk boy L0 (m): ", &x);
        sayiOku("Sıcaklık değişimi ΔT (°C): ", &y);
        break;
    case 6:
        pozitifOku("İlk hacim V0 (m³): ", &x);
        sayiOku("Sıcaklık değişimi ΔT (°C): ", &y);
        break;
    case 7:
        pozitifOku("Levha alanı A (m²): ", &x);
        pozitifOku("Kalınlık d (m): ", &y);
        while (y == 0) {
            printf("Uyarı: Kalınlık sıfır olamaz.\n");
            pozitifOku("Kalınlık d (m): ", &y);
        }
        sayiOku("Sıcak taraf T1 (°C): ", &z);
        sayiOku("Soğuk taraf T2 (°C): ", &w);
        break;
    case 8:
        pozitifOku("Kütle m (kg): ", &x);
        sayiOku("Sıcaklık artışı ΔT (°C): ", &y);
        while (y < 0) {
            printf("Uyarı: Isıtıcı soğutma yapamaz, ΔT negatif olamaz.\n");
            sayiOku("Sıcaklık artışı ΔT (°C): ", &y);
        }
        pozitifOku("Isıtıcı gücü P (W): ", &z);
        while (z == 0) {
            printf("Uyarı: Güç sıfır olamaz.\n");
            pozitifOku("Isıtıcı gücü P (W): ", &z);
        }
        break;
    case 9:
        while (1) {
            pozitifOku("Malzeme kütlesi m1 (kg): ", &x);
            sayiOku("Malzeme sıcaklığı T1 (°C): ", &y);
            pozitifOku("Su kütlesi m2 (kg): ", &z);
            sayiOku("Su sıcaklığı T2 (°C): ", &w);
            if (x != 0 || z != 0)
                break;
            printf("Uyarı: m1 ve m2 birlikte sıfır olamaz.\n");
        }
        break;
    }

    printf("\n========== DENEY TUTANAĞI ==========\n");
    printf("Mühendis : %s\nSicil No : %s\n", muhendis, sicil);
    printf("Deney %d  : %s\n", secim, *(adlar + secim - 1));
    printf("Girdiler : ");

    switch (secim) {
    case 1:
        printf("m = %.2f kg, ΔT = %.2f °C", x, y);
        isiMiktari(c, &x, &y, s);
        break;
    case 2:
        printf("Q = %.2f J, m = %.2f kg", x, y);
        sicaklikDegisimi(c, &x, &y, s);
        break;
    case 3:
        printf("V = %g m³", x);
        kutleOlcumu(rho, &x, s);
        break;
    case 4:
        printf("V = %g m³", x);
        isiSigasi(rho, c, &x, s);
        break;
    case 5:
        printf("L0 = %.2f m, ΔT = %.2f °C", x, y);
        boycaUzama(alfa, &x, &y, s);
        break;
    case 6:
        printf("V0 = %g m³, ΔT = %.2f °C", x, y);
        hacimceGenlesme(alfa, &x, &y, s);
        break;
    case 7:
        printf("A = %g m², d = %g m, T1 = %.2f °C, T2 = %.2f °C", x, y, z, w);
        isiIletimi(k, &x, &y, &z, &w, s);
        break;
    case 8:
        printf("m = %.2f kg, ΔT = %.2f °C, P = %.2f W", x, y, z);
        isiticiSuresi(c, &x, &y, &z, s);
        break;
    case 9:
        printf("m1 = %.2f kg, T1 = %.2f °C, m2 = %.2f kg, T2 = %.2f °C", x, y, z, w);
        isilDenge(c, &x, &y, &z, &w, s);
        break;
    }
    printf("\n------------------------------------\n");

    for (int i = 0; i < N; i++) {
        double v = *(s + i) + 0.0;
        adYazdir(*(malzemeler + i));
        printf(": %s = %.2f %s", sembol, v, birim);
        if (secim == 5)
            printf("   L = %.6f m", x + v / 1000.0);
        if (secim == 8) {
            printf("   (dk:sn = ");
            sureYazdir(v);
            printf(")");
        }
        printf("\n");
    }

    enBuyukEnKucuk(s, N, &enB, &enK);
    printf("------------------------------------\n");
    printf("En yüksek : %s (%.2f %s)\n", *(malzemeler + enB), *(s + enB) + 0.0, birim);
    printf("En düşük  : %s (%.2f %s)\n", *(malzemeler + enK), *(s + enK) + 0.0, birim);

    printf("Yorum     : ");
    switch (secim) {
    case 1:
        if (x == 0 || y == 0)
            printf("Isı alışverişi olmadı.");
        else
            printf(y < 0 ? "Sıcaklık düştü, cisim ısı verdi."
                         : "Sıcaklık arttı, cisim ısı aldı.");
        break;
    case 2:
        if (x == 0)
            printf("Isı verilmediği için sıcaklık değişmez.");
        else
            printf("Cisim ısı %s; özgül ısısı küçük olanın sıcaklığı daha çok değişir.",
                   x > 0 ? "aldı" : "verdi");
        break;
    case 3:
        printf("Eşit hacimde özkütlesi büyük olan malzemenin kütlesi büyüktür.");
        break;
    case 4:
        printf("Isı sığası büyük olanı 1 K ısıtmak için daha çok ısı gerekir.");
        break;
    case 5:
    case 6:
        if (x == 0 || y == 0)
            printf("Boyutta değişim olmadı.");
        else
            printf(y > 0 ? "Isınan numuneler genleşti." : "Soğuyan numuneler büzüldü.");
        break;
    case 7:
        if (x == 0 || z == w)
            printf("Isı iletimi yok.");
        else
            printf(z > w ? "Isı, T1 yüzünden T2 yüzüne akar."
                         : "T2 > T1: ısı ters yönde akar (P negatif).");
        break;
    case 8:
        printf("Kayıp yok sayıldı; gerçek ısıtma süresi daha uzun olur.");
        break;
    case 9:
        if (y > w)
            printf("Malzeme ısı verdi, su ısı aldı.");
        else if (y < w)
            printf("Malzeme ısı aldı, su ısı verdi.");
        else
            printf("Isı alışverişi olmadı.");
        break;
    }
    printf("\n====================================\n");

    free(s);
    return 1;
}

int main(void)
{
    const char *malzemeler[8] = {"Alüminyum", "Bakır", "Demir", "Gümüş",
                                 "Altın", "Kurşun", "Titanyum", "Cam"};
    const double c[N]    = {900, 385, 450, 235, 129, 128, 523, 840};
    const double rho[N]  = {2700, 8960, 7870, 10490, 19300, 11340, 4510, 2500};
    const double alfa[N] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    const double k[N]    = {237, 401, 80, 429, 318, 35, 22, 1.0};
    char muhendis[100], sicil[40], buf[32], *son;
    int sayac = 0;

#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    printf("Mühendisin adı soyadı : ");
    satirOku(muhendis, sizeof muhendis);
    printf("Laboratuvar sicil no  : ");
    satirOku(sicil, sizeof sicil);

    while (1) {
        printf("\n============ DENEY MENÜSÜ ============\n"
               " 1. Isı Miktarı\n 2. Sıcaklık Değişimi\n 3. Kütle Ölçümü\n"
               " 4. Isı Sığası\n 5. Boyca Uzama\n 6. Hacimce Genleşme\n"
               " 7. Isı İletimi\n 8. Isıtıcı Süresi\n 9. Isıl Denge (Kalorimetre)\n"
               " 0. Çıkış\n");
        printf("Seçiminiz: ");
        satirOku(buf, sizeof buf);
        long secim = strtol(buf, &son, 10);
        if (son == buf || *son != '\0' || secim < 0 || secim > 9) {
            printf("Uyarı: Geçersiz seçim, 0-9 arasında bir sayı giriniz.\n");
            continue;
        }
        if (secim == 0)
            break;
        sayac += deneyYap((int)secim, muhendis, sicil, malzemeler, c, rho, alfa, k);
    }

    printf("\n--- Oturum Özeti ---\n");
    printf("Mühendis : %s (Sicil: %s)\n", muhendis, sicil);
    printf("Yapılan deney sayısı : %d\n", sayac);
    return 0;
}
