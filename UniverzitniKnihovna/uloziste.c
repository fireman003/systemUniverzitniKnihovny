#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>

#include "../uloziste.h"
#include "ui.h"




/* ======================== Knihy: ukládání a načítání ======================== */


int uloz_knihy(Kniha pole_knih[], int pocet_knih, const char* nazev_souboru)
{

    FILE* fptr = fopen(nazev_souboru, "w");
    if (fptr == NULL)
    {
        uiError("Nepodarilo se otevrit soubor s knihami pro zapis.");
        return 0;
    }

    for (int i = 0; i < pocet_knih; i++)
    {

        fprintf(fptr, "%d;%s;%s;%s;%d;%d;%d;%d;%d;%d\n",

            pole_knih[i].ID,
            pole_knih[i].nazev_knihy,
            pole_knih[i].nazev_autora,
            pole_knih[i].zanr,
            pole_knih[i].pocet_stran,
            pole_knih[i].je_rezervovano,
            pole_knih[i].datum_vydani.den,
            pole_knih[i].datum_vydani.mesic,
            pole_knih[i].datum_vydani.rok,
            pole_knih[i].status
        );
    }


    fclose(fptr);
    
    return 1;
}




int nacti_knihy(Kniha pole_knih[], int max_knih, const char* nazev_souboru)
{
    FILE* fptr = fopen(nazev_souboru, "r");
    if (fptr == NULL)
    {
        uiError("Nepodarilo se otevrit soubor s knihami pro nacteni.");
        return 0;
    }

    int i = 0;
    int pom_rezervace;
    int pom_status;

    while (i < max_knih && fscanf(fptr, "%d;%49[^;];%49[^;];%49[^;];%d;%d;%d;%d;%d;%d\n",
        &pole_knih[i].ID,
        pole_knih[i].nazev_knihy,
        pole_knih[i].nazev_autora,
        pole_knih[i].zanr,
        &pole_knih[i].pocet_stran,
        &pom_rezervace,
        &pole_knih[i].datum_vydani.den,
        &pole_knih[i].datum_vydani.mesic,
        &pole_knih[i].datum_vydani.rok,
        &pom_status) == 10)
    {
        pole_knih[i].je_rezervovano = (Rezervace)pom_rezervace;
        pole_knih[i].status = (Status)pom_status;
        i++;
    }

    fclose(fptr);
    
    return i;

}




/* ======================== Knihovníci: ukládání a načítání ======================== */


int uloz_knihovniky(Knihovnik pole_knihovniku[], int pocet_knihovniku, const char* nazev_souboru)
{
    FILE* fptr = fopen(nazev_souboru, "w");
    if (fptr == NULL)
    {
        uiError("Nepodarilo se otevrit soubor s knihovniky pro zapis.");
        return 0;
    }

    for (int i = 0; i < pocet_knihovniku; i++)
    {
        fprintf(fptr, "%d;%s;%s;%s;%d\n",
            pole_knihovniku[i].ID,
            pole_knihovniku[i].jmeno,
            pole_knihovniku[i].prijmeni,
            pole_knihovniku[i].email,
            pole_knihovniku[i].telefon
        );
    }

    fclose(fptr);
    
    return 1;
}




int nacti_knihovniky(Knihovnik pole_knihovniku[], const char* nazev_souboru)
{
    FILE* fptr = fopen(nazev_souboru, "r");
    if (fptr == NULL)
    {
        uiError("Nepodarilo se otevrit soubor s knihovniky pro cteni.");
        return 0;
    }

    int i = 0;
    while (fscanf(fptr, "%d;%49[^;];%49[^;];%49[^;];%d\n",
        &pole_knihovniku[i].ID,
        pole_knihovniku[i].jmeno,
        pole_knihovniku[i].prijmeni,
        pole_knihovniku[i].email,
        &pole_knihovniku[i].telefon) == 5)
    {
        i++;
    }

    fclose(fptr);
    
    return i;
}




/* ======================== Čtenáři: ukládání a načítání ======================== */


int uloz_ctenare(Ctenar pole_ctenaru[], int pocet_ctenaru, int pocet_knih, const char* nazev_souboru)
{
    FILE* fptr = fopen(nazev_souboru, "w");
    if (fptr == NULL)
    {
        uiError("Nepodarilo se otevrit soubor se ctenari pro zapis.");
        return 0;
    }

    for (int i = 0; i < pocet_ctenaru; i++)
    {
        fprintf(fptr, "%d;%s;%s;%s;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d\n",
            pole_ctenaru[i].ID,
            pole_ctenaru[i].jmeno,
            pole_ctenaru[i].prijmeni,
            pole_ctenaru[i].email,
            pole_ctenaru[i].telefon,
            pole_ctenaru[i].vypujcene_knihy.ID,
            pole_ctenaru[i].vypujcene_knihy.ID_knihy,
            pole_ctenaru[i].vypujcene_knihy.ID_ctenare,
            pole_ctenaru[i].vypujcene_knihy.vypujceno_od.den,
            pole_ctenaru[i].vypujcene_knihy.vypujceno_od.mesic,
            pole_ctenaru[i].vypujcene_knihy.vypujceno_od.rok,
            pole_ctenaru[i].vypujcene_knihy.vypujceno_do.den,
            pole_ctenaru[i].vypujcene_knihy.vypujceno_do.mesic,
            pole_ctenaru[i].vypujcene_knihy.vypujceno_do.rok,
            pole_ctenaru[i].rezervovane_knihy.ID,
            pole_ctenaru[i].rezervovane_knihy.ID_knihy,
            pole_ctenaru[i].rezervovane_knihy.ID_ctenare,
            pole_ctenaru[i].rezervovane_knihy.Rezervovano_pro_den.den,
            pole_ctenaru[i].rezervovane_knihy.Rezervovano_pro_den.mesic,
            pole_ctenaru[i].rezervovane_knihy.Rezervovano_pro_den.rok
        );
    }

    fclose(fptr);
    return 1;
}




int nacti_ctenare(Ctenar pole_ctenaru[], int max_ctenaru, const char* nazev_souboru)
{
    FILE* fptr = fopen(nazev_souboru, "r");
    if (fptr == NULL)
    {
        uiError("Nepodarilo se otevrit soubor se ctenari pro nacteni.");
        return 0;
    }

    int i = 0;
    while (i < max_ctenaru && fscanf(fptr, "%d;%49[^;];%49[^;];%49[^;];%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d;%d\n",
        &pole_ctenaru[i].ID,
        pole_ctenaru[i].jmeno,
        pole_ctenaru[i].prijmeni,
        pole_ctenaru[i].email,
        &pole_ctenaru[i].telefon,
        &pole_ctenaru[i].vypujcene_knihy.ID,
        &pole_ctenaru[i].vypujcene_knihy.ID_knihy,
        &pole_ctenaru[i].vypujcene_knihy.ID_ctenare,
        &pole_ctenaru[i].vypujcene_knihy.vypujceno_od.den,
        &pole_ctenaru[i].vypujcene_knihy.vypujceno_od.mesic,
        &pole_ctenaru[i].vypujcene_knihy.vypujceno_od.rok,
        &pole_ctenaru[i].vypujcene_knihy.vypujceno_do.den,
        &pole_ctenaru[i].vypujcene_knihy.vypujceno_do.mesic,
        &pole_ctenaru[i].vypujcene_knihy.vypujceno_do.rok,
        &pole_ctenaru[i].rezervovane_knihy.ID,
        &pole_ctenaru[i].rezervovane_knihy.ID_knihy,
        &pole_ctenaru[i].rezervovane_knihy.ID_ctenare,
        &pole_ctenaru[i].rezervovane_knihy.Rezervovano_pro_den.den,
        &pole_ctenaru[i].rezervovane_knihy.Rezervovano_pro_den.mesic,
        &pole_ctenaru[i].rezervovane_knihy.Rezervovano_pro_den.rok) == 20)
    {
        i++;
    }

    fclose(fptr);
    return i;
}