#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <time.h>
#include "evidence.h"

Kniha          knihy[MAX_KNIH];
int            pocet_knih = 0;
Ctenar         ctenari[MAX_CTENARU];
int            pocet_ctenaru = 0;
ZaznamVypujcky vypujcky[MAX_VYPUJCEK];
int            pocet_vypujcek = 0;

/* ======================== Data ======================== */

int evidence_nacti(void)
{
    int n = nacti_knihy(knihy, MAX_KNIH, SOUBOR_KNIH);
    if (n < 0)
        return 0;
    pocet_knih = n;

    n = nacti_ctenare(ctenari, MAX_CTENARU, SOUBOR_CTENARU);
    if (n < 0)
        return 0;
    pocet_ctenaru = n;

    return nacti_vypujcky();
}

int evidence_uloz(void)
{
    return uloz_knihy(knihy, pocet_knih, SOUBOR_KNIH)
        && uloz_ctenare(ctenari, pocet_ctenaru, pocet_knih, SOUBOR_CTENARU)
        && uloz_vypujcky();
}
/* ======================== Knihy ======================== */

const char* kontrola_knihy(const Kniha* k)
{
    if (k->nazev_knihy[0] == '\0')
        return "Název nesmí být prázdný";
    if (k->nazev_autora[0] == '\0')
        return "Autor nesmí být prázdný";
    if (k->datum_vydani.rok < 1450 || k->datum_vydani.rok > 2100)
        return "Rok vydání musí být 1450 až 2100";
    if (k->pocet_stran < 0 || k->pocet_stran > 20000)
        return "Počet stran musí být 0 až 20000";
    return NULL;
}

int pridej_knihu(Kniha* k)
{
    int max_id = 0;

    if (pocet_knih >= MAX_KNIH)
        return EV_PLNO;

    for (int i = 0; i < pocet_knih; i++)
        if (knihy[i].ID > max_id)
            max_id = knihy[i].ID;

    k->ID = max_id + 1;
    k->status = V_knihovne;
    knihy[pocet_knih++] = *k;

    return k->ID;
}

Kniha* najdi_knihu(int id)
{
    for (int i = 0; i < pocet_knih; i++)
        if (knihy[i].ID == id)
            return &knihy[i];
    return NULL;
}

int hledej_knihy(const char* text, Kniha* vysledky[], int max)
{
    int n = 0;

    for (int i = 0; i < pocet_knih && n < max; i++)
        if (strstr(knihy[i].nazev_knihy, text) != NULL ||
            strstr(knihy[i].nazev_autora, text) != NULL)
            vysledky[n++] = &knihy[i];
    return n;
}

int vsechny_knihy(Kniha* vysledky[], int max)
{
    int n = 0;

    for (int i = 0; i < pocet_knih && n < max; i++)
        vysledky[n++] = &knihy[i];
    return n;
}

int uprav_knihu(const Kniha* k)
{
    Kniha* puvodni = najdi_knihu(k->ID);
    Status stav;
    Rezervace rezervace;

    if (puvodni == NULL)
        return EV_NENALEZENO;

    stav = puvodni->status;
    rezervace = puvodni->je_rezervovano;
    *puvodni = *k;
    puvodni->status = stav;
    puvodni->je_rezervovano = rezervace;
    return EV_OK;
}

int smaz_knihu(int id)
{
    for (int i = 0; i < pocet_knih; i++) {
        if (knihy[i].ID != id)
            continue;

        if (knihy[i].status == Vypujceno)
            return EV_VYPUJCENA;
        if (knihy[i].je_rezervovano == Rezervovano)
            return EV_REZERVOVANA;

        for (int j = i; j < pocet_knih - 1; j++)
            knihy[j] = knihy[j + 1];
        pocet_knih--;
        return EV_OK;
    }
    return EV_NENALEZENO;
}

/* ======================== Čtenáři ======================== */
const char* kontrola_ctenare(const Ctenar* c)
{
    if (c->jmeno[0] == '\0')
        return "Jméno nesmí být prázdné";
    if (c->prijmeni[0] == '\0')
        return "Příjmení nesmí být prázdné";
    if (c->email[0] != '\0' && strchr(c->email, '@') == NULL)
        return "E-mail musí obsahovat @";
    if (c->telefon < 0)
        return "Telefon nesmí být záporný";
    return NULL;
}

int pridej_ctenare(Ctenar* c)
{
    int max_id = PRVNI_ID_CTENARE - 1;

    if (pocet_ctenaru >= MAX_CTENARU)
        return EV_PLNO;

    for (int i = 0; i < pocet_ctenaru; i++)
        if (ctenari[i].ID > max_id)
            max_id = ctenari[i].ID;

    c->ID = max_id + 1;
    ctenari[pocet_ctenaru++] = *c;

    return c->ID;
}

Ctenar* najdi_ctenare(int id)
{
    for (int i = 0; i < pocet_ctenaru; i++)
        if (ctenari[i].ID == id)
            return &ctenari[i];
    return NULL;
}

int hledej_ctenare(const char* text, Ctenar* vysledky[], int max)
{
    int n = 0;

    for (int i = 0; i < pocet_ctenaru && n < max; i++)
        if (strstr(ctenari[i].jmeno, text) != NULL ||
            strstr(ctenari[i].prijmeni, text) != NULL)
            vysledky[n++] = &ctenari[i];
    return n;
}

int vsichni_ctenari(Ctenar* vysledky[], int max)
{
    int n = 0;

    for (int i = 0; i < pocet_ctenaru && n < max; i++)
        vysledky[n++] = &ctenari[i];
    return n;
}

int uprav_ctenare(const Ctenar* c)
{
    Ctenar* puvodni = najdi_ctenare(c->ID);

    if (puvodni == NULL)
        return EV_NENALEZENO;

    snprintf(puvodni->jmeno, sizeof puvodni->jmeno, "%s", c->jmeno);
    snprintf(puvodni->prijmeni, sizeof puvodni->prijmeni, "%s", c->prijmeni);
    snprintf(puvodni->email, sizeof puvodni->email, "%s", c->email);
    puvodni->telefon = c->telefon;
    return EV_OK;
}

int smaz_ctenare(int id)
{
    ZaznamVypujcky* jeho[1];

    if (vypujcky_ctenare(id, jeho, 1) > 0)
        return EV_MA_VYPUJCKY;
    zrus_rezervaci(id);

    for (int i = 0; i < pocet_ctenaru; i++) {
        if (ctenari[i].ID != id)
            continue;

        for (int j = i; j < pocet_ctenaru - 1; j++)
            ctenari[j] = ctenari[j + 1];
        pocet_ctenaru--;
        return EV_OK;
    }
    return EV_NENALEZENO;
}

/* ======================== Výpůjčky ======================== */

static Datum datum_za_dni(int dni)
{
    time_t t = time(NULL) + (time_t)dni * 24 * 60 * 60;
    struct tm* tm = localtime(&t);
    Datum d;

    d.den = tm->tm_mday;
    d.mesic = tm->tm_mon + 1;
    d.rok = tm->tm_year + 1900;
    return d;
}

int vytvor_vypujcku(int id_ctenare, int id_knihy)
{
    Kniha* k = najdi_knihu(id_knihy);
    ZaznamVypujcky* v;

    if (k == NULL || najdi_ctenare(id_ctenare) == NULL)
        return EV_NENALEZENO;
    if (k->status == Vypujceno)
        return EV_VYPUJCENA;
    if (k->je_rezervovano == Rezervovano) {
        Ctenar* r = rezervujici_knihy(id_knihy);
        if (r != NULL && r->ID != id_ctenare)
            return EV_REZERVOVANA;
        zrus_rezervaci(id_ctenare);
    }
    if (pocet_vypujcek >= MAX_VYPUJCEK)
        return EV_PLNO;

    v = &vypujcky[pocet_vypujcek++];
    v->id_knihy = id_knihy;
    v->id_ctenare = id_ctenare;
    v->od = datum_za_dni(0);
    v->do_kdy = datum_za_dni(DNU_VYPUJCKY);
    v->aktivni = 1;

    k->status = Vypujceno;
    return EV_OK;
}

int ukonci_vypujcku(int id_knihy)
{
    ZaznamVypujcky* v = vypujcka_knihy(id_knihy);
    Kniha* k = najdi_knihu(id_knihy);

    if (v == NULL)
        return EV_NEVYPUJCENA;

    v->aktivni = 0;
    if (k != NULL)
        k->status = V_knihovne;
    return EV_OK;
}

ZaznamVypujcky* vypujcka_knihy(int id_knihy)
{
    for (int i = 0; i < pocet_vypujcek; i++)
        if (vypujcky[i].aktivni && vypujcky[i].id_knihy == id_knihy)
            return &vypujcky[i];
    return NULL;
}

int vypujcky_ctenare(int id_ctenare, ZaznamVypujcky* vysledky[], int max)
{
    int n = 0;

    for (int i = 0; i < pocet_vypujcek && n < max; i++)
        if (vypujcky[i].aktivni && vypujcky[i].id_ctenare == id_ctenare)
            vysledky[n++] = &vypujcky[i];
    return n;
}

/* ======================== Rezervace ======================== */

Ctenar* rezervujici_knihy(int id_knihy)
{
    for (int i = 0; i < pocet_ctenaru; i++)
        if (ctenari[i].rezervovane_knihy.ID_knihy == id_knihy)
            return &ctenari[i];
    return NULL;
}

int rezervuj_knihu(int id_ctenare, int id_knihy)
{
    Kniha* k = najdi_knihu(id_knihy);
    Ctenar* c = najdi_ctenare(id_ctenare);
    ZaznamVypujcky* v;

    if (k == NULL || c == NULL)
        return EV_NENALEZENO;
    if (k->status != Vypujceno)
        return EV_NEVYPUJCENA;
    if (k->je_rezervovano == Rezervovano)
        return EV_REZERVOVANA;
    if (c->rezervovane_knihy.ID_knihy != 0)
        return EV_MA_REZERVACI;

    v = vypujcka_knihy(id_knihy);
    if (v != NULL && v->id_ctenare == id_ctenare)
        return EV_UZ_MA_KNIHU;

    c->rezervovane_knihy.ID = id_knihy;
    if (v != NULL)
        c->rezervovane_knihy.Rezervovano_pro_den = v->do_kdy;
    k->je_rezervovano = Rezervovano;
    return EV_OK;
}

int zrus_rezervaci(int id_ctenare)
{
    Ctenar* c = najdi_ctenare(id_ctenare);
    Kniha* k;

    if (c == NULL || c->rezervovane_knihy.ID_knihy == 0)
        return EV_NENALEZENO;

    k = najdi_knihu(c->rezervovane_knihy.ID_knihy);
    if (k != NULL)
        k->je_rezervovano = Nerezervovano;

    c->rezervovane_knihy.ID_knihy = 0;
    c->rezervovane_knihy.ID_ctenare = 0;
    return EV_OK;
}

/* ======================== Ukládání výpůjček ======================== */

int uloz_vypujcky(void)
{
    FILE* f = fopen(SOUBOR_VYPUJCEK, "w");
    if (f == NULL)
        return 0;

    for (int i = 0; i < pocet_vypujcek; i++) {
        ZaznamVypujcky* v = &vypujcky[i];
        fprintf(f, "%d;%d;%d;%d;%d;%d;%d;%d;%d\n",
            v->id_knihy, v->id_ctenare,
            v->od.den, v->od.mesic, v->od.rok,
            v->do_kdy.den, v->do_kdy.mesic, v->do_kdy.rok,
            v->aktivni);
    }

    fclose(f);
    return 1;
}

int nacti_vypujcky(void)
{
    FILE* f = fopen(SOUBOR_VYPUJCEK, "r");
    if (f == NULL)
        return 1;

    pocet_vypujcek = 0;
    while (pocet_vypujcek < MAX_VYPUJCEK) {
        ZaznamVypujcky* v = &vypujcky[pocet_vypujcek];
        if (fscanf(f, "%d;%d;%d;%d;%d;%d;%d;%d;%d\n",
            &v->id_knihy, &v->id_ctenare,
            &v->od.den, &v->od.mesic, &v->od.rok,
            &v->do_kdy.den, &v->do_kdy.mesic, &v->do_kdy.rok,
            &v->aktivni) != 9)
            break;
        pocet_vypujcek++;
    }

    fclose(f);
    return 1;
}