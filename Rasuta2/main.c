#include <stdio.h>
#include <stdlib.h>
#include "hash.h"
#include "bucket.h"
#define DUZINA 30
#define DATA_DIR "."
#define LS_CMD "dir /B "DATA_DIR""
#define PODRAZUMEVANA_DATOTEKA "evidencija.dat"
#define PODRAZUMEVANA_ULAZNA_DATOTEKA "ulaz.dat"
int meni();
FILE *bezbednoOtvori(char imeDatoteke[]);
void obradiRezultat(int povratniKod);
void obradiRezultatTrazenja(RezultatTrazenja rezultatTrazenja);
void izTxtUSerijskuDatoteku(FILE *pTxt, FILE *pBin);
int main() {
    FILE *pDatoteka = bezbednoOtvori(PODRAZUMEVANA_DATOTEKA), *pUlaznaSerijskaDatoteka, *pUlaznaTxtDatoteka;
    char imeDatoteke[DUZINA];
    int opcija = -1, kljuc;
    Slog slog;
    while (opcija) {
        opcija = meni();
        switch (opcija) {
        case 1:
            puts("Postojece datoteke:");
            system(LS_CMD);
            if (pDatoteka != NULL) fclose(pDatoteka);
            printf("\nUnesite naziv datoteke: ");
            scanf("%s", imeDatoteke);
            pDatoteka = bezbednoOtvori(imeDatoteke);
            break;
        case 2:
            slog = ucitajSlog(SA_KLJUCEM);
            obradiRezultat(ubaciSlog(pDatoteka, slog));
            break;
        case 3:
            kljuc = ucitajKljuc();
            RezultatTrazenja rezultatTrazenja = pronadjiSlog(pDatoteka, kljuc);
            if (rezultatTrazenja.ind1 != SLOG_PRONADJEN || rezultatTrazenja.slog.status != AKTIVAN) {
                puts("Neuspesno trazenje.");
            } else {
                stampajSlog(rezultatTrazenja.slog, SA_ZAGLAVLJEM);
                slog = ucitajSlog(BEZ_KLJUCA);
                slog.idu = kljuc;
                obradiRezultat(modifikujSlog(pDatoteka, slog));
            }
            break;
        case 4:
            kljuc = ucitajKljuc();
            obradiRezultat(obrisiSlog(pDatoteka, kljuc));
            break;
        case 5:
            printf("IDU (identifikaciona oznaka ulaska) = ");
            scanf("%d", &kljuc);
            obradiRezultatTrazenja(pronadjiSlog(pDatoteka, kljuc));
            break;
        case 6:
            stampajSadrzaj(pDatoteka);
            break;
        case 7:
            pUlaznaTxtDatoteka = fopen("ulaz.txt", "r");
            pUlaznaSerijskaDatoteka = fopen(PODRAZUMEVANA_ULAZNA_DATOTEKA, "wb+");
            izTxtUSerijskuDatoteku(pUlaznaTxtDatoteka, pUlaznaSerijskaDatoteka);
            rewind(pUlaznaSerijskaDatoteka);
            inicijalizujHashDatoteku(pDatoteka, pUlaznaSerijskaDatoteka);
            fclose(pUlaznaSerijskaDatoteka);
            remove(PODRAZUMEVANA_ULAZNA_DATOTEKA);
            break;
        default:
            break;
        }
    }
    if (pDatoteka != NULL) fclose(pDatoteka);
    return 0;
}
int meni() {
    int opcija;
    puts("\n\n=== EVIDENCIJA DOLAZAKA/ODLAZAKA - NAUCNO-TEHNOLOSKI PARK NS ===");
    puts("\nIzaberite opciju:");
    puts("\t1. Otvaranje datoteke");
    puts("\t2. Unos novog sloga");
    puts("\t3. Modifikacija sloga");
    puts("\t4. Logicko brisanje sloga");
    puts("\t5. Trazenje sloga po IDU");
    puts("\t6. Prikaz sadrzaja datoteke");
    puts("\t7. Formiranje datoteke u dva prolaza");
    puts("\t0. Kraj programa");
    printf(">>");
    scanf("%d", &opcija);
    return opcija;
}
FILE *bezbednoOtvori(char imeDatoteke[]) {
    FILE *pDatoteka;
    char punoImeDatoteke[2*DUZINA];
    sprintf(punoImeDatoteke, "%s", imeDatoteke);
    puts(punoImeDatoteke);
    pDatoteka = fopen(punoImeDatoteke, "rb+");
    if (pDatoteka == NULL) {
        pDatoteka = fopen(punoImeDatoteke, "wb+");
        kreirajHashDatoteku(pDatoteka);
        puts("Kreirana prazna datoteka.");
    } else {
        puts("Otvorena postojeca datoteka.");
    }
    if (pDatoteka == NULL) {
        printf("Nije moguce otvoriti/kreirati datoteku: %s.\n", imeDatoteke);
    }
    return pDatoteka;
}
void obradiRezultat(int povratniKod) {
    if (povratniKod < 0) {
        puts("Operacija neuspesna.");
    } else {
        puts("Operacija uspesna.");
    }
}
void obradiRezultatTrazenja(RezultatTrazenja rezultatTrazenja) {
    if (rezultatTrazenja.ind1 != SLOG_PRONADJEN) {
        puts("Neuspesno trazenje.");
    } else {
        stampajSlog(rezultatTrazenja.slog, SA_ZAGLAVLJEM);
    }
}
void izTxtUSerijskuDatoteku(FILE *pUlaznaTxtDatoteka, FILE *pIzlaznaSerijskaDatoteka) {
    Slog s;
    while(fscanf(pUlaznaTxtDatoteka, "%d%s%s%s%s%d",
                 &s.idu, s.idr, s.os, s.dvd, s.dvo, &s.brs) != EOF) {
        s.aktivan = 'A';
        s.status = AKTIVAN;
        fwrite(&s, sizeof(Slog), 1, pIzlaznaSerijskaDatoteka);
    }
}
