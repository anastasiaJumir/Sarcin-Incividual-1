#ifndef SALES_H_INCLUDED
#define SALES_H_INCLUDED

typedef struct
{
    int zi, luna, an;
    char id_produs[50];
    char nume_produs[50];
    char categorie[50];
    char subcategorie[50];
    double pret_unitar;
    int cantitate;
    char tara[50];
    char oras[50];
}Tranzactie;

typedef struct
{
    char nume[50];
    double venit_total;
}Produs;

typedef struct
{
    char nume[50];
    double venit_total;
}Categorie;

typedef struct
{
    char tara[50];
    char oras[50];
    double venit_total;
} OrasTara;

typedef struct {
    char subcategorie[50];
    double venit_lunar[12];
} Subcategorie;

Tranzactie* citire_fisier(const char *nume_fisier, int *n);

void venit_lunar(Tranzactie *t, int n);

int cauta_produs(Produs *p, int n, char *nume);

void top_5_produs(Tranzactie *t, int n);

int cauta_categorie(Categorie*c, int n, char *nume);

void distributia_categorie(Tranzactie *t, int n);

int cauta_oras_tara(OrasTara *v, int n, char *tara, char *oras);

OrasTara* agregare_orase(Tranzactie *t, int n, int *m);

void oras_maxim_pe_tara(OrasTara *v, int m);

int cauta_subcategorie(Subcategorie *v, int n, char *nume);

Subcategorie* agregare_subcategorii(Tranzactie *t, int n, int *m);

void afisare_tendinte(Subcategorie *v, int m);

#endif // SALES_H_INCLUDED
