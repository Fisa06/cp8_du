#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct t_rec   // zaznam
{
    char name[50];     // jmeno ridice
    double km;         // delka jizdy [km]
    double fuel;       // spotreba paliva [l]
} a_rec;

// karta jizd na 20 zaznamu
a_rec *records[20];

// pocet zaznamu v karte
int rec_count = 0;

// +++ pridani zaznamu do karty
void add_rec(char *my_name, double my_km, double my_fuel)
{
    if (rec_count >= 20)
    {
        printf("Karta je plna, nelze pridat dalsi zaznam.\n");
        return;
    }

    records[rec_count] = (a_rec *)malloc(sizeof(a_rec));
    if (records[rec_count] == NULL)
    {
        printf("Chyba alokace pameti.\n");
        return;
    }

    strcpy(records[rec_count]->name, my_name);
    records[rec_count]->km = my_km;
    records[rec_count]->fuel = my_fuel;

    rec_count++;
}

// +++ smazani i-teho zaznamu z karty
void del_rec(int ptr)
{
    int i;

    if (ptr < 0 || ptr >= rec_count)
    {
        printf("Neplatny index zaznamu.\n");
        return;
    }

    free(records[ptr]);

    for (i = ptr; i < rec_count - 1; i++)
    {
        records[i] = records[i + 1];
    }

    records[rec_count - 1] = NULL;
    rec_count--;
}

// +++ vypis vsech zaznamu z karty
void all_rec(void)
{
    int i;

    printf("----- Vypis karty jizd -----\n");
    for (i = 0; i < rec_count; i++)
    {
        printf("%d: %s, km = %.1f, fuel = %.1f\n",
               i,
               records[i]->name,
               records[i]->km,
               records[i]->fuel);
    }

    if (rec_count == 0)
    {
        printf("Karta je prazdna.\n");
    }

    printf("----------------------------\n");
}

int main(void)
{
    add_rec("pavelek", 325.0, 18.1);
    add_rec("novak", 1223.0, 72.5);
    add_rec("oliva", 13.4, 3.1);
    all_rec();

    del_rec(1);     // delete novak
    all_rec();      // print pavelek and oliva
    getchar();

    del_rec(0);     // delete pavelek
    del_rec(0);     // delete oliva

    return 0;
}