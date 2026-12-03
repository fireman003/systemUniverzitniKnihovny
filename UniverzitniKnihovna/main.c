#include <stdio.h>

#include "ui.h"
#include "obrazovky.h"
#include "evidence.h"



static const MenuItem MENU_CTENARI[] = {
    { "Přidat čtenáře",   pridatCtenare,   ROLE_KNIHOVNIK },
    { "Zobrazit čtenáře", prehledCtenaru,  ROLE_KNIHOVNIK },
    { "Hledat čtenáře",   hledatCtenare,   ROLE_KNIHOVNIK },
    { "Výpůjčky čtenáře", vypujckyCtenare, ROLE_KNIHOVNIK }
};

static void menuCtenari(Session* s)
{
    uiRunMenu("Čtenáři", MENU_CTENARI, sizeof MENU_CTENARI / sizeof MENU_CTENARI[0], "Zpět", s);
}

static const MenuItem HLAVNI_MENU[] = {
    { "Přehled všech knih", prehledKnih, ROLE_SPRAVCE },
    { "Přidat knihu",       pridatKnihu, ROLE_SPRAVCE | ROLE_KNIHOVNIK },
    { "Hledat knihu",       hledatKnihu, ROLE_SPRAVCE | ROLE_KNIHOVNIK | ROLE_VEDOUCI | ROLE_CTENAR},
    { "Půjčit knihu",       pujcitKnihu, ROLE_KNIHOVNIK },
    { "Vrátit knihu",       vratitKnihu, ROLE_KNIHOVNIK },
    { "Čtenáři",            menuCtenari,  ROLE_KNIHOVNIK },
    { "Moje výpůjčky",      mojeVypujcky, ROLE_CTENAR },
    { "Moje rezervace", mojeRezervace, ROLE_CTENAR },
    { "Přehled podle dostupnosti", prehledDostupnosti, ROLE_VEDOUCI },
};




int main(void)
{
    Session s;

    uiInit();

    if (!evidence_nacti())
        uiError("Nepodařilo se načíst data ze souborů.");

    while (uiLogin(&s))
        uiRunMenu("Hlavní menu", HLAVNI_MENU, sizeof HLAVNI_MENU / sizeof HLAVNI_MENU[0],
            "Odhlásit se", &s);

    return 0;
}
