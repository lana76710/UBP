#include "hash.h"
#include <stdio.h>
#include <stdlib.h>
#define PREKORACILAC_DATOTEKA "prekoracilac.dat"
int kreirajHashDatoteku(FILE *pDatoteka) {
    Baket *praznaSadrzina = calloc(B, sizeof(Baket));
    fseek(pDatoteka, 0, SEEK_SET);
    int povratnaVrednost = fwrite(praznaSadrzina, sizeof(Baket), B, pDatoteka);
    free(praznaSadrzina);
    return povratnaVrednost;
}
int sacuvajBaket(FILE *pDatoteka, Baket* pBaket, int indeksBaketa) {
    fseek(pDatoteka, indeksBaketa * sizeof(Baket), SEEK_SET);
    int povratnaVrednost = fwrite(pBaket, sizeof(Baket), 1, pDatoteka) == 1;
    fflush(pDatoteka);
    return povratnaVrednost;
}
int procitajBaket(FILE *pDatoteka, Baket *pBaket, int indeksBaketa) {
    fseek(pDatoteka, indeksBaketa * sizeof(Baket), SEEK_SET);
    return fread(pBaket, sizeof(Baket), 1, pDatoteka) == 1;
}
int procitajSlogIzSerijskeDatoteke(FILE *pDatoteka, Slog *pSlog) {
    return fread(pSlog, sizeof(Slog), 1, pDatoteka);
}
int sacuvajSlogUPrekoracilacDatoteku(FILE *pDatoteka, Slog *pSlog) {
    return fwrite(pSlog, sizeof(Slog), 1, pDatoteka);
}
int daLiJeBaketPun(Baket baket) {
    return baket.slogovi[VELICINA_BAKETA - 1].status != PRAZAN;
}
int inicijalizujHashDatoteku(FILE *pDatoteka, FILE *pUlaznaDatoteka) {
    if (feof(pDatoteka)) {
        kreirajHashDatoteku(pDatoteka);
    }
    FILE *pPrekoracilacDatoteka = fopen(PREKORACILAC_DATOTEKA, "wb+");
    Slog s;
    while(procitajSlogIzSerijskeDatoteke(pUlaznaDatoteka, &s)) {
        int h = transformisiKljuc(s.idu);
        Baket baket;
        procitajBaket(pDatoteka, &baket, h);
        if (daLiJeBaketPun(baket)) {
            sacuvajSlogUPrekoracilacDatoteku(pPrekoracilacDatoteka, &s);
        } else {
            ubaciSlog(pDatoteka, s);
        }
    }
    fclose(pUlaznaDatoteka);
    rewind(pPrekoracilacDatoteka);
    while(procitajSlogIzSerijskeDatoteke(pPrekoracilacDatoteka, &s)) {
        ubaciSlog(pDatoteka, s);
    }
    fclose(pPrekoracilacDatoteka);
    remove(PREKORACILAC_DATOTEKA);
    return 0;
}
RezultatTrazenja pronadjiSlog(FILE *pDatoteka, int kljuc) {
    int indeksBaketa = transformisiKljuc(kljuc);
    int pocetniIndeks = indeksBaketa;
    Baket baket;
    RezultatTrazenja povratnaVrednost;
    povratnaVrednost.ind1 = 99;
    povratnaVrednost.ind2 = 0;
    while (povratnaVrednost.ind1 == 99) {
        int q = 0;
        procitajBaket(pDatoteka, &baket, indeksBaketa);
        povratnaVrednost.baket = baket;
        povratnaVrednost.indeksBaketa = indeksBaketa;
        while (q < VELICINA_BAKETA && povratnaVrednost.ind1 == 99) {
            Slog slog = baket.slogovi[q];
            povratnaVrednost.slog = slog;
            povratnaVrednost.indeksSloga = q;
            if (kljuc == slog.idu && slog.status != PRAZAN) {
                povratnaVrednost.ind1 = 0;
            } else if (slog.status == PRAZAN) {
                povratnaVrednost.ind1 = 1;
            } else {
                q++;
            }
        }
        if (q >= VELICINA_BAKETA) {
            indeksBaketa = sledeciBaketIndeks(indeksBaketa);
            if (indeksBaketa == pocetniIndeks) {
                povratnaVrednost.ind1 = 1;
                povratnaVrednost.ind2 = 1;
            }
        }
    }
    return povratnaVrednost;
}
int vePostojiZaUnos(RezultatTrazenja rezultatTrazenja) {
    if (rezultatTrazenja.ind1 == 0) {
        if (rezultatTrazenja.slog.status == AKTIVAN) {
            return 1;
        }
    }
    return 0;
}
int ubaciSlog(FILE *pDatoteka, Slog slog) {
    slog.status = AKTIVAN;
    slog.aktivan = 'A';
    RezultatTrazenja rezultatTrazenja = pronadjiSlog(pDatoteka, slog.idu);
    if (vePostojiZaUnos(rezultatTrazenja)) {
        return -1;
    }
    rezultatTrazenja.baket.slogovi[rezultatTrazenja.indeksSloga] = slog;
    if(sacuvajBaket(pDatoteka, &rezultatTrazenja.baket, rezultatTrazenja.indeksBaketa)) {
        return rezultatTrazenja.indeksBaketa;
    } else {
        return -2;
    }
}
int vePostojiZaModifikaciju(RezultatTrazenja rezultatTrazenja) {
    if (rezultatTrazenja.ind1) {
        return 0;
    }
    if (rezultatTrazenja.slog.status == OBRISAN) {
        return 0;
    }
    return 1;
}
int modifikujSlog(FILE *pDatoteka, Slog slog) {
    slog.status = AKTIVAN;
    slog.aktivan = 'A';
    RezultatTrazenja rezultatTrazenja = pronadjiSlog(pDatoteka, slog.idu);
    if (!vePostojiZaModifikaciju(rezultatTrazenja)) {
        return -1;
    }
    rezultatTrazenja.baket.slogovi[rezultatTrazenja.indeksSloga] = slog;
    if(sacuvajBaket(pDatoteka, &rezultatTrazenja.baket, rezultatTrazenja.indeksBaketa)) {
        return rezultatTrazenja.indeksBaketa;
    } else {
        return -2;
    }
}
int obrisiSlog(FILE *pDatoteka, int kljuc) {
    RezultatTrazenja rezultatTrazenja = pronadjiSlog(pDatoteka, kljuc);
    if (rezultatTrazenja.ind1) {
        return -1;
    }
    rezultatTrazenja.baket.slogovi[rezultatTrazenja.indeksSloga].status = OBRISAN;
    rezultatTrazenja.baket.slogovi[rezultatTrazenja.indeksSloga].aktivan = 'O';
    if(sacuvajBaket(pDatoteka, &rezultatTrazenja.baket, rezultatTrazenja.indeksBaketa)) {
        return rezultatTrazenja.indeksBaketa;
    } else {
        return -2;
    }
}
void stampajSadrzaj(FILE *pDatoteka) {
    int i;
    Baket baket;
    for (i = 0; i < B; i++) {
        procitajBaket(pDatoteka, &baket, i);
        printf("\n####### BAKET - %d #######\n", i+1);
        stampajBaket(baket);
    }
}
