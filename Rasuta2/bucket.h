#ifndef BAKET_H
#define BAKET_H
#define B 4
#define KORAK 1
#define VELICINA_BAKETA 3
#define SA_ZAGLAVLJEM 1
#define BEZ_ZAGLAVLJA 0
#define SA_KLJUCEM 1
#define BEZ_KLJUCA 0
#define SLOG_PRONADJEN 0
#define IDU_LEN 8
#define IDR_LEN 14
#define OS_LEN 4
#define DVD_LEN 20
#define DVO_LEN 20
typedef enum { PRAZAN = 0, AKTIVAN, OBRISAN } STATUS_SLOGA;
typedef struct {
    int idu;
    char idr[IDR_LEN];
    char os[OS_LEN];
    char dvd[DVD_LEN];
    char dvo[DVO_LEN];
    int brs;
    char aktivan;
    STATUS_SLOGA status;
} Slog;
typedef struct {
    Slog slogovi[VELICINA_BAKETA];
} Baket;
typedef struct {
    int ind1;
    int ind2;
    Baket baket;
    Slog slog;
    int indeksBaketa;
    int indeksSloga;
} RezultatTrazenja;
int transformisiKljuc(int kljuc);
int sledeciBaketIndeks(int trenutniIndeks);
void stampajSlog(Slog slog, int zaglavlje);
void stampajBaket(Baket baket);
Slog ucitajSlog(int saKljucem);
int ucitajKljuc();
#endif
