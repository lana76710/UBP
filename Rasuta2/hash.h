#ifndef HASH_DATOTEKA_H
#define HASH_DATOTEKA_H
#include <stdio.h>
#include "bucket.h"
int kreirajHashDatoteku(FILE *pDatoteka);
int inicijalizujHashDatoteku(FILE *pDatoteka, FILE *pUlaznaDatoteka);
RezultatTrazenja pronadjiSlog(FILE *pDatoteka, int kljuc);
int ubaciSlog(FILE *pDatoteka, Slog slog);
int modifikujSlog(FILE *pDatoteka, Slog slog);
int obrisiSlog(FILE *pDatoteka, int kljuc);
void stampajSadrzaj(FILE *pDatoteka);
#endif
