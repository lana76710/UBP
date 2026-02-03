#include "bucket.h"
#include <stdio.h>
int transformisiKljuc(int idu) {
    return idu % B;
}
int sledeciBaketIndeks(int trenutniIndeks) {
    return (trenutniIndeks + KORAK) % B;
}
void stampajZaglavlje() {
    printf("status \t IDU \t IDR \t\t OS \t DVD \t\t\t DVO \t\t\t BRS \t AKTIVAN\n");
}
void stampajSlog(Slog slog, int zaglavlje) {
    if (zaglavlje) stampajZaglavlje();
    printf("%d \t %d \t %s \t %s \t %s \t %s \t %d \t %c\n",
           slog.status, slog.idu, slog.idr, slog.os, slog.dvd, slog.dvo, slog.brs, slog.aktivan);
}
void stampajBaket(Baket baket) {
    int i;
    stampajZaglavlje();
    for (i = 0; i < VELICINA_BAKETA; i++) {
        stampajSlog(baket.slogovi[i], BEZ_ZAGLAVLJA);
    }
}
Slog ucitajSlog(int saKljucem) {
    Slog slog;
    printf("\nUnesite slog: \n");
    if (saKljucem) {
        printf("IDU (identifikaciona oznaka ulaska) = ");
        scanf("%d", &slog.idu);
    }
    printf("IDR (identifikacioni broj radnika, 13 karaktera) = ");
    scanf("%s", slog.idr);
    printf("OS (oznaka sektora, 3 karaktera) = ");
    scanf("%s", slog.os);
    printf("DVD (datum i vreme dolaska) = ");
    scanf("%s", slog.dvd);
    printf("DVO (datum i vreme odlaska) = ");
    scanf("%s", slog.dvo);
    printf("BRS (broj radnih sati) = ");
    scanf("%d", &slog.brs);
    slog.aktivan = 'A';
    return slog;
}
int ucitajKljuc() {
    int kljuc;
    printf("IDU (identifikaciona oznaka ulaska) = ");
    scanf("%d", &kljuc);
    return kljuc;
}
