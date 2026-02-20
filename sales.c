#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sales.h"

Tranzactie* citire_fisier(const char *nume_fisier, int *n)
{
    FILE *f=fopen(nume_fisier, "r");
    if(!f)
    {
        printf("Eroare la deschiderea fisierului!\n");
        return NULL;
    }

    Tranzactie *v=NULL;
    *n=0;
    char buffer[512];
    fgets(buffer, sizeof(buffer),f);
    while (fgets(buffer, sizeof(buffer), f))
    {
        Tranzactie t;
        char data[20];
        if (sscanf(buffer, "%[^,],%[^,],%[^,],%[^,],%[^,],%lf,%d,%[^,],%[^\n]",data, t.id_produs, t.nume_produs,t.categorie, t.subcategorie,&t.pret_unitar, &t.cantitate,t.tara, t.oras) == 9)
        {
            sscanf(data, "%d-%d-%d", &t.an, &t.luna, &t.zi);
            v=realloc(v, (*n+1) * sizeof(Tranzactie));
            v[*n]=t;
            (*n)++;
        }
    }
    fclose(f);
    return v;
}

void venit_lunar(Tranzactie *t, int n)
{
    double venit_luna[12]={0};
    for(int i=0; i<n; i++)
    {
        double venit=t[i].pret_unitar * t[i].cantitate;
        venit_luna[t[i].luna-1]+=venit;
    }
    printf("\nVenitul total generat pe luna\n");
    for(int i=0; i<12; i++)
    {
        printf("Luna %d: %2f\n", i+1, venit_luna[i]);
    }
}

int cauta_produs(Produs *p, int n, char *nume)
{
    for(int i=0; i<n; i++)
        if(strcmp(p[i].nume, nume)==0)
        return i;
    return -1;
}

void top_5_produs(Tranzactie *t, int n)
{
    Produs *p=NULL;
    int m=0;
    for(int i=0; i<n; i++)
    {
        double venit=t[i].pret_unitar*t[i].cantitate;
        int x=cauta_produs(p, m, t[i].nume_produs);
    if(x==-1)
    {
        p=realloc(p,(m+1)*sizeof(Produs));
        strcpy(p[m].nume, t[i].nume_produs);
        p[m].venit_total=venit;
        m++;
    }
    else p[x].venit_total+=venit;
    }

    for(int i=0; i<m-1; i++)
        for(int j=i+1; j<m; j++)
        if(p[i].venit_total < p[j].venit_total)
    {
        Produs a=p[i];
        p[i]=p[j];
        p[j]=a;
    }

    printf("\nTop 5 produse:\n");
    for(int i=0; i<5 && i<m; i++)
        printf("%d. %s - %.2f\n",i+1, p[i].nume, p[i].venit_total);
}

int cauta_categorie(Categorie *c, int n, char *nume)
{
    for(int i=0; i<n; i++)
        if(strcmp(c[i].nume, nume)==0)
        return i;
    return -1;
}

void distributia_categorie(Tranzactie *t, int n)
{
    Categorie *c=NULL;
    int m=0;
    for(int i=0; i<n; i++)
    {
        double venit=t[i].pret_unitar*t[i].cantitate;
        int x=cauta_categorie(c, m, t[i].categorie);
    if(x==-1)
    {
        c=realloc(c,(m+1)*sizeof(Categorie));
        strcpy(c[m].nume, t[i].categorie);
        c[m].venit_total=venit;
        m++;
    }
    else c[x].venit_total+=venit;
    }

    printf("\nDistributia pe categorii a vanzarilor:\n");
    for(int i=0; i<m; i++)
        printf("%s - %.2f\n", c[i].nume, c[i].venit_total);
}

int cauta_oras_tara(OrasTara *v, int n, char *tara, char *oras)
{
    for (int i = 0; i < n; i++)
        if (strcmp(v[i].tara, tara) == 0 &&
            strcmp(v[i].oras, oras) == 0)
            return i;

    return -1;
}


OrasTara* agregare_orase(Tranzactie *t, int n, int *m)
{
    OrasTara *v = NULL;
    *m = 0;

    for (int i = 0; i < n; i++)
    {
        double venit = t[i].pret_unitar * t[i].cantitate;

        int poz = cauta_oras_tara(v, *m, t[i].tara, t[i].oras);

        if (poz == -1)
        {
            v = realloc(v, (*m + 1) * sizeof(OrasTara));

            strcpy(v[*m].tara, t[i].tara);
            strcpy(v[*m].oras, t[i].oras);
            v[*m].venit_total = venit;

            (*m)++;
        }
        else
        {
            v[poz].venit_total += venit;
        }
    }

    return v;
}


void oras_maxim_pe_tara(OrasTara *v, int m)
{
    for (int i = 0; i < m; i++)
    {
        int deja_verificat = 0;

        // verificăm dacă țara a fost deja procesată
        for (int k = 0; k < i; k++)
            if (strcmp(v[k].tara, v[i].tara) == 0)
                deja_verificat = 1;

        if (deja_verificat)
            continue;

        double max = 0;
        int poz_max = -1;

        for (int j = 0; j < m; j++)
        {
            if (strcmp(v[i].tara, v[j].tara) == 0)
            {
                if (v[j].venit_total > max)
                {
                    max = v[j].venit_total;
                    poz_max = j;
                }
            }
        }

        if (poz_max != -1)
        {
            printf("Tara: %s\n", v[poz_max].tara);
            printf("Oras cu vanzari maxime: %s\n", v[poz_max].oras);
            printf("Venit total: %.2f\n\n", v[poz_max].venit_total);
        }
    }
}

int cauta_subcategorie(Subcategorie *v, int n, char *nume)
{
    for (int i = 0; i < n; i++)
        if (strcmp(v[i].subcategorie, nume) == 0)
            return i;
    return -1;
}

Subcategorie* agregare_subcategorii(Tranzactie *t, int n, int *m)
{
    Subcategorie *v = NULL;
    *m = 0;
    for (int i = 0; i < n; i++)
    {
        double venit = t[i].pret_unitar * t[i].cantitate;
        int poz = cauta_subcategorie(v, *m, t[i].subcategorie);
        if (poz == -1)
        {
            v = realloc(v, (*m + 1) * sizeof(Subcategorie));
            strcpy(v[*m].subcategorie, t[i].subcategorie);
            for (int j = 0; j < 12; j++)
                v[*m].venit_lunar[j] = 0;
            v[*m].venit_lunar[t[i].luna - 1] = venit;
            (*m)++;
        }
        else
        {
            v[poz].venit_lunar[t[i].luna - 1] += venit;
        }
    }
    return v;
}

void afisare_tendinte(Subcategorie *v, int m)
{
    for (int i = 0; i < m; i++)
    {
        printf("Subcategorie: %s\n", v[i].subcategorie);
        for (int luna = 0; luna < 12; luna++)
        {
            printf("Luna %d: %.2f\n", luna + 1, v[i].venit_lunar[luna]);
        }
        printf("\n");
    }
}








