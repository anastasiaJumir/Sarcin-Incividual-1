#include <stdio.h>
#include <stdlib.h>
#include "sales.c"

int main()
{
    Tranzactie *t=NULL;
    OrasTara *orase=NULL;

    int n=0, x=-1;
    printf("Citirea tranzactiilor din fisier este in proces(poate dura 1-2 minute)\n");
    t=citire_fisier("sales.csv", &n);
    if(t==NULL)
    {
        printf("Eroare la citire!\n");
        return 1;
    }
    printf("S-au citit %d tranzactii.\n", n);
    while(x!=0)
    {
        printf("\nMeniu\n");
        printf("1. Care este venitul total generat in fiecare luna a anului?\n");
        printf("2. Care sunt primele 5 produse cel mai bine vandute in functie de venitul generat?\n");
        printf("3. Cum se distribuie vanzările pe categoriile de produse?\n");
        printf("4. Care sunt orasele cu cele mai mari vanzari pentru fiecare tara?\n");
        printf("5. Ce tendinte se observa in vanzarile lunare pentru diferite subcategorii de produse?\n");
        printf("0. Esire din program\n");
        printf("\nAlege actiunea(0-5): ");
        scanf("%d", &x);
        switch(x)
        {
        case 1:
            venit_lunar(t, n);
            break;
        case 2:
            top_5_produs(t, n);
            break;
        case 3:
            distributia_categorie(t, n);
            break;
        case 4:
            {
                int m;
                OrasTara *orase = agregare_orase(t, n, &m);
                oras_maxim_pe_tara(orase, m);
                free(orase);
                break;
            }
        case 5:
            {
                int l;
                Subcategorie *sub = agregare_subcategorii(t, n, &l);
                afisare_tendinte(sub, l);
                free(sub);
            }

        }
    }
    free(t);
    return 0;
}
