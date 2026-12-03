#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "obrazovky.h"
#include "evidence.h"

#define MAX_VYSLEDKU    15
#define RADKU_NA_STRANU 15

/* ======================== Pomocné ======================== */

static void cisloNaText(int cislo, char* buf, size_t size)
{
    if (cislo > 0)
        snprintf(buf, size, "%d", cislo);
    else
        buf[0] = '\0';
}

static void stavKnihy(const Kniha* k, char* buf, size_t size)
{
    const ZaznamVypujcky* v = vypujcka_knihy(k->ID);
    const char* rez = k->je_rezervovano == Rezervovano ? ", rezervovaná" : "";

    if (k->status != Vypujceno)
        snprintf(buf, size, "dostupná%s", rez);
    else if (v != NULL)
        snprintf(buf, size, "vypůjčená do %02d.%02d.%d%s", v->do_kdy.den, v->do_kdy.mesic, v->do_kdy.rok, rez);
    else
        snprintf(buf, size, "vypůjčená%s", rez);
}

static void hlavickaTabulkyKnih(const char* nadpis, int pocet)
{
    uiClear();
    printf("  %s   (celkem %d)\n\n", nadpis, pocet);
    printf("    ID  Název                          Autor                Rok   Stav\n");
    printf("  ------------------------------------------------------------------------------\n");
}

static void vypisTabulkuKnih(const char* nadpis, Kniha* seznam[], int pocet)
{
    char stav[48];

    hlavickaTabulkyKnih(nadpis, pocet);
    for (int i = 0; i < pocet; i++) {
        if (i > 0 && i % RADKU_NA_STRANU == 0) {
            uiPause();
            hlavickaTabulkyKnih(nadpis, pocet);
        }
        stavKnihy(seznam[i], stav, sizeof stav);
        printf("  %4d  %-30.30s %-20.20s %-5d %s\n", seznam[i]->ID, seznam[i]->nazev_knihy,
            seznam[i]->nazev_autora, seznam[i]->datum_vydani.rok, stav);
    }
    uiPause();
}

/* ======================== Formulář knihy ======================== */

typedef struct {
    char      rok[6];
    char      stran[6];
    FormField pole[5];
} FormularKnihy;

static void pripravFormularKnihy(FormularKnihy* f, Kniha* k)
{
    cisloNaText(k->datum_vydani.rok, f->rok, sizeof f->rok);
    cisloNaText(k->pocet_stran, f->stran, sizeof f->stran);

    FormField p[5] = {
        { "Název",       k->nazev_knihy,  sizeof k->nazev_knihy,  FIELD_TEXT,   0 },
        { "Autor",       k->nazev_autora, sizeof k->nazev_autora, FIELD_TEXT,   0 },
        { "Žánr",        k->zanr,         sizeof k->zanr,         FIELD_TEXT,   0 },
        { "Počet stran", f->stran,        sizeof f->stran,        FIELD_NUMBER, 1 },
        { "Rok vydání",  f->rok,          sizeof f->rok,          FIELD_NUMBER, 0 }
    };
    memcpy(f->pole, p, sizeof p);
}

/* vrací 1 = vyplněno správně, 0 = Esc */
static int vyplnFormularKnihy(const char* titulek, Kniha* k)
{
    FormularKnihy f;
    char err[100] = "";

    pripravFormularKnihy(&f, k);

    for (;;) {
        if (!uiForm(titulek, f.pole, 5, err[0] ? err : NULL))
            return 0;

        k->datum_vydani.rok = atoi(f.rok);
        k->pocet_stran = atoi(f.stran);

        const char* chyba = kontrola_knihy(k);
        if (chyba == NULL)
            return 1;
        snprintf(err, sizeof err, "%s", chyba);

        if (k->datum_vydani.rok < 0 || k->datum_vydani.rok > 2100)
            f.rok[0] = '\0';
        else
            f.stran[0] = '\0';
    }
}

/* ======================== Knihy: akce ======================== */

static void upravitKnihu(int idKnihy)
{
    Kniha* k = najdi_knihu(idKnihy);
    Kniha kopie;

    if (k == NULL)
        return;

    kopie = *k;
    if (!vyplnFormularKnihy("Upravit knihu", &kopie))
        return;
    if (!uiConfirm("Uložit změny?"))
        return;

    if (uprav_knihu(&kopie) == EV_OK)
        uiSuccess("Změny byly uloženy.");
    else
        uiError("Knihu se nepodařilo upravit.");
}

/* vrací 1 = kniha smazána */
static int smazatKnihu(int idKnihy)
{
    if (!uiConfirm("Opravdu smazat knihu?"))
        return 0;

    switch (smaz_knihu(idKnihy)) {
    case EV_OK:
        uiSuccess("Kniha byla smazána.");
        return 1;
    case EV_VYPUJCENA:
        uiError("Knihu nelze smazat, je vypůjčená.");
        return 0;
    case EV_REZERVOVANA:
        uiError("Knihu nelze smazat, je rezervovaná.");
        return 0;
    default:
        uiError("Kniha nebyla nalezena.");
        return 0;
    }
}

static void pujcitKnihuId(int idKnihy)
{
    Kniha* k = najdi_knihu(idKnihy);
    Ctenar* c;
    ZaznamVypujcky* v;
    int idCtenare;
    char zprava[200];

    if (k == NULL) {
        uiError("Kniha s tímto ID neexistuje.");
        return;
    }
    if (k->status == Vypujceno) {
        uiError("Kniha je už vypůjčená.");
        return;
    }

    if (!uiReadInt("ID čtenáře", PRVNI_ID_CTENARE, 999999, &idCtenare))
        return;

    c = najdi_ctenare(idCtenare);
    if (c == NULL) {
        uiError("Čtenář s tímto ID neexistuje.");
        return;
    }

    switch (vytvor_vypujcku(idCtenare, idKnihy)) {
        case EV_OK:
            break;
        case EV_REZERVOVANA:
            uiError("Kniha je rezervovaná pro jiného čtenáře.");
            return;
        default:
            uiError("Výpůjčku se nepodařilo vytvořit.");
            return;
    }

    v = vypujcka_knihy(idKnihy);
    snprintf(zprava, sizeof zprava,
        "Výpůjčka vytvořena.\n\nKniha:  %.30s\nČtenář: %s %s\nVrátit do: %02d.%02d.%d",
        k->nazev_knihy, c->jmeno, c->prijmeni, v->do_kdy.den, v->do_kdy.mesic, v->do_kdy.rok);
    uiSuccess(zprava);
}

static void vratitKnihuId(int idKnihy)
{
    Kniha* k = najdi_knihu(idKnihy);

    if (k == NULL) {
        uiError("Kniha s tímto ID neexistuje.");
        return;
    }
    if (k->status != Vypujceno) {
        uiError("Kniha není vypůjčená, nelze ji vrátit.");
        return;
    }
    if (!uiConfirm("Opravdu vrátit knihu?"))
        return;

    if (ukonci_vypujcku(idKnihy) == EV_OK)
        uiSuccess("Kniha byla vrácena a je opět dostupná.");
    else
        uiError("Výpůjčku se nepodařilo ukončit.");
}

static void rezervovatKnihuId(Session* s, int idKnihy)
{
    char zprava[160];
    Ctenar* c;

    if (!uiConfirm("Opravdu rezervovat knihu?"))
        return;

    switch (rezervuj_knihu(s->id, idKnihy)) {
    case EV_OK:
        c = najdi_ctenare(s->id);
        snprintf(zprava, sizeof zprava, "Kniha je rezervovaná.\nMěla by se vrátit %02d.%02d.%d.",
            c->rezervovane_knihy.Rezervovano_pro_den.den,
            c->rezervovane_knihy.Rezervovano_pro_den.mesic,
            c->rezervovane_knihy.Rezervovano_pro_den.rok);
        uiSuccess(zprava);
        break;
    case EV_NEVYPUJCENA:
        uiError("Kniha je dostupná, není potřeba ji rezervovat.");
        break;
    case EV_REZERVOVANA:
        uiError("Kniha je už rezervovaná jiným čtenářem.");
        break;
    case EV_MA_REZERVACI:
        uiError("Už máte jinou rezervaci, nejdřív ji zrušte.");
        break;
    case EV_UZ_MA_KNIHU:
        uiError("Tuto knihu máte právě vypůjčenou.");
        break;
    default:
        uiError("Rezervaci se nepodařilo vytvořit.");
        break;
    }
}

static void zrusitRezervaci(Session* s)
{
    if (!uiConfirm("Opravdu zrušit rezervaci?"))
        return;

    if (zrus_rezervaci(s->id) == EV_OK)
        uiSuccess("Rezervace byla zrušena.");
    else
        uiError("Nemáte žádnou rezervaci.");
}

/* ======================== Knihy: detail ======================== */

static void popisKnihy(const Kniha* k, char* buf, size_t size)
{
    const ZaznamVypujcky* v = vypujcka_knihy(k->ID);
    char stav[64];
    int o;

    stavKnihy(k, stav, sizeof stav);
    o = snprintf(buf, size,
        "ID:           %d\n"
        "Název:        %s\n"
        "Autor:        %s\n"
        "Žánr:         %s\n"
        "Počet stran:  %d\n"
        "Rok vydání:   %d\n"
        "\n"
        "Stav:         %s",
        k->ID, k->nazev_knihy, k->nazev_autora, k->zanr[0] ? k->zanr : "-",
        k->pocet_stran, k->datum_vydani.rok, stav);

    if (v != NULL && o > 0 && (size_t)o < size)
        o += snprintf(buf + o, size - o, "\nČtenář (ID): %d", v->id_ctenare);

    if (k->je_rezervovano == Rezervovano && o > 0 && (size_t)o < size) {
        const Ctenar* r = rezervujici_knihy(k->ID);
        if (r != NULL)
            snprintf(buf + o, size - o, "\nRezervace:   čtenář ID %d", r->ID);
    }
}

static void detailKnihy(Session* s, int idKnihy)
{
    enum { UPRAVIT, SMAZAT, PUJCIT, VRATIT, REZERVOVAT, ZRUSIT, ZPET };
    const char* volby[5];
    int akce[5];
    char popis[512];

    for (;;) {
        Kniha* k = najdi_knihu(idKnihy);
        int n = 0;

        if (k == NULL)
            return;
        popisKnihy(k, popis, sizeof popis);

        if (s->role == ROLE_SPRAVCE) {
            volby[n] = "Upravit knihu"; akce[n++] = UPRAVIT;
            volby[n] = "Smazat knihu";  akce[n++] = SMAZAT;
        }
        if (s->role == ROLE_KNIHOVNIK) {
            volby[n] = "Půjčit knihu";  akce[n++] = PUJCIT;
            volby[n] = "Vrátit knihu";  akce[n++] = VRATIT;
        }
        if (s->role == ROLE_CTENAR) {
            Ctenar* ja = najdi_ctenare(s->id);
            if (ja != NULL && ja->rezervovane_knihy.ID_knihy == idKnihy) {
                volby[n] = "Zrušit rezervaci"; akce[n++] = ZRUSIT;
            }
            else if (k->status == Vypujceno && k->je_rezervovano != Rezervovano) {
                volby[n] = "Rezervovat knihu"; akce[n++] = REZERVOVAT;
            }
        }
        volby[n] = "Zpět"; akce[n++] = ZPET;

        int sel = uiChoice("Detail knihy", popis, volby, n);
        if (sel < 0 || akce[sel] == ZPET)
            return;

        switch (akce[sel]) {
        case UPRAVIT:    upravitKnihu(idKnihy); break;
        case SMAZAT:     if (smazatKnihu(idKnihy)) return; break;
        case PUJCIT:     pujcitKnihuId(idKnihy); break;
        case VRATIT:     vratitKnihuId(idKnihy); break;
        case REZERVOVAT: rezervovatKnihuId(s, idKnihy); break;
        case ZRUSIT:     zrusitRezervaci(s); break;
        }
    }
}

/* ======================== Knihy: menu ======================== */

void prehledKnih(Session* s)
{
    static Kniha* seznam[MAX_KNIH];
    (void)s;

    int n = vsechny_knihy(seznam, MAX_KNIH);
    if (n == 0) {
        uiMessage("Přehled knih", "V evidenci nejsou žádné knihy.");
        return;
    }
    vypisTabulkuKnih("Všechny knihy", seznam, n);
}

void pridatKnihu(Session* s)
{
    Kniha k = { 0 };
    char zprava[100];
    (void)s;

    if (!vyplnFormularKnihy("Nová kniha", &k))
        return;

    int id = pridej_knihu(&k);
    if (id <= 0) {
        uiError("Evidence knih je plná.");
        return;
    }

    snprintf(zprava, sizeof zprava, "Kniha přidána pod ID %d.", id);
    uiSuccess(zprava);
}

void hledatKnihu(Session* s)
{
    char text[50];
    char radky[MAX_VYSLEDKU][120];
    const char* volby[MAX_VYSLEDKU];
    Kniha* nalez[MAX_VYSLEDKU];
    int sel = 0;

    if (!uiReadText("Název nebo autor (i část)", text, sizeof text, 0))
        return;

    for (;;) {
        int n = hledej_knihy(text, nalez, MAX_VYSLEDKU);
        if (n == 0) {
            uiMessage("Hledání", "Kniha nebyla nalezena.");
            return;
        }

        for (int i = 0; i < n; i++) {
            snprintf(radky[i], sizeof radky[i], "%4d  %.25s - %.18s  [%s]", nalez[i]->ID,
                nalez[i]->nazev_knihy, nalez[i]->nazev_autora,
                nalez[i]->status == Vypujceno ? "vypůjčená" : "dostupná");
            volby[i] = radky[i];
        }

        sel = uiSelect("Výsledky hledání", volby, n, sel);
        if (sel < 0)
            return;
        detailKnihy(s, nalez[sel]->ID);
    }
}

void pujcitKnihu(Session* s)
{
    int idKnihy;
    (void)s;

    if (uiReadInt("ID knihy", 1, 999999, &idKnihy))
        pujcitKnihuId(idKnihy);
}

void vratitKnihu(Session* s)
{
    int idKnihy;
    (void)s;

    if (uiReadInt("ID knihy", 1, 999999, &idKnihy))
        vratitKnihuId(idKnihy);
}

/* ======================== Formulář čtenáře ======================== */

static int vyplnFormularCtenare(const char* titulek, Ctenar* c)
{
    char telefon[10];
    char err[100] = "";

    cisloNaText(c->telefon, telefon, sizeof telefon);

    FormField f[4] = {
        { "Jméno",    c->jmeno,    sizeof c->jmeno,    FIELD_TEXT,   0 },
        { "Příjmení", c->prijmeni, sizeof c->prijmeni, FIELD_TEXT,   0 },
        { "E-mail",   c->email,    sizeof c->email,    FIELD_TEXT,   1 },
        { "Telefon",  telefon,     sizeof telefon,     FIELD_NUMBER, 1 }
    };

    for (;;) {
        if (!uiForm(titulek, f, 4, err[0] ? err : NULL))
            return 0;

        c->telefon = atoi(telefon);

        const char* chyba = kontrola_ctenare(c);
        if (chyba == NULL)
            return 1;
        snprintf(err, sizeof err, "%s", chyba);

        if (c->email[0] != '\0' && strchr(c->email, '@') == NULL)
            c->email[0] = '\0';
        else
            telefon[0] = '\0';
    }
}

/* ======================== Výpis výpůjček ======================== */

static void vypisVypujcky(int idCtenare, const char* nadpis)
{
    ZaznamVypujcky* seznam[50];
    int n = vypujcky_ctenare(idCtenare, seznam, 50);

    if (n == 0) {
        uiMessage(nadpis, "Žádné vypůjčené knihy.");
        return;
    }

    uiClear();
    printf("  %s   (%d)\n\n", nadpis, n);
    printf("    ID  Název                          Autor                Půjčeno     Vrátit do\n");
    printf("  ------------------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        const Kniha* k = najdi_knihu(seznam[i]->id_knihy);
        printf("  %4d  %-30.30s %-20.20s %02d.%02d.%d  %02d.%02d.%d\n", seznam[i]->id_knihy,
            k ? k->nazev_knihy : "(smazaná kniha)", k ? k->nazev_autora : "",
            seznam[i]->od.den, seznam[i]->od.mesic, seznam[i]->od.rok,
            seznam[i]->do_kdy.den, seznam[i]->do_kdy.mesic, seznam[i]->do_kdy.rok);
    }
    uiPause();
}

/* ======================== Čtenáři: detail ======================== */

static void detailCtenare(int idCtenare)
{
    static const char* volby[] = { "Výpůjčky čtenáře", "Upravit čtenáře", "Smazat čtenáře", "Zpět" };
    char popis[400];
    char nadpis[120];

    for (;;) {
        Ctenar* c = najdi_ctenare(idCtenare);
        ZaznamVypujcky* jeho[50];

        if (c == NULL)
            return;

        snprintf(popis, sizeof popis,
            "ID:        %d\n"
            "Jméno:     %s\n"
            "Příjmení:  %s\n"
            "E-mail:    %s\n"
            "Telefon:   %d\n"
            "\n"
            "Vypůjčeno knih: %d",
            c->ID, c->jmeno, c->prijmeni, c->email[0] ? c->email : "-", c->telefon,
            vypujcky_ctenare(c->ID, jeho, 50));

        switch (uiChoice("Detail čtenáře", popis, volby, 4)) {
        case 0:
            snprintf(nadpis, sizeof nadpis, "Výpůjčky: %s %s", c->jmeno, c->prijmeni);
            vypisVypujcky(idCtenare, nadpis);
            break;

        case 1: {
            Ctenar kopie = *c;
            if (vyplnFormularCtenare("Upravit čtenáře", &kopie) && uiConfirm("Uložit změny?")) {
                if (uprav_ctenare(&kopie) == EV_OK)
                    uiSuccess("Změny byly uloženy.");
                else
                    uiError("Čtenáře se nepodařilo upravit.");
            }
            break;
        }

        case 2:
            if (!uiConfirm("Opravdu smazat čtenáře?"))
                break;
            switch (smaz_ctenare(idCtenare)) {
            case EV_OK:
                uiSuccess("Čtenář byl smazán.");
                return;
            case EV_MA_VYPUJCKY:
                uiError("Čtenáře nelze smazat, má vypůjčené knihy.");
                break;
            default:
                uiError("Čtenář nebyl nalezen.");
                break;
            }
            break;

        default:
            return;
        }
    }
}

/* ======================== Čtenáři: menu ======================== */

void pridatCtenare(Session* s)
{
    Ctenar c = { 0 };
    char zprava[200];
    (void)s;

    if (!vyplnFormularCtenare("Nový čtenář", &c))
        return;

    int id = pridej_ctenare(&c);
    if (id <= 0) {
        uiError("Evidence čtenářů je plná.");
        return;
    }

    snprintf(zprava, sizeof zprava, "Čtenář %s %s přidán.\nPřidělené ID: %d", c.jmeno, c.prijmeni, id);
    uiSuccess(zprava);
}

void prehledCtenaru(Session* s)
{
    static Ctenar* seznam[MAX_CTENARU];
    ZaznamVypujcky* jeho[50];
    (void)s;

    int n = vsichni_ctenari(seznam, MAX_CTENARU);
    if (n == 0) {
        uiMessage("Čtenáři", "V evidenci nejsou žádní čtenáři.");
        return;
    }

    uiClear();
    printf("  Čtenáři   (celkem %d)\n\n", n);
    printf("    ID  Jméno           Příjmení        E-mail                    Telefon    Výpůjčky\n");
    printf("  -------------------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        if (i > 0 && i % RADKU_NA_STRANU == 0) {
            uiPause();
            uiClear();
        }
        printf("  %4d  %-15.15s %-15.15s %-25.25s %-10d %d\n", seznam[i]->ID, seznam[i]->jmeno,
            seznam[i]->prijmeni, seznam[i]->email, seznam[i]->telefon,
            vypujcky_ctenare(seznam[i]->ID, jeho, 50));
    }
    uiPause();
}

void hledatCtenare(Session* s)
{
    char text[50];
    char radky[MAX_VYSLEDKU][120];
    const char* volby[MAX_VYSLEDKU];
    Ctenar* nalez[MAX_VYSLEDKU];
    int sel = 0;
    (void)s;

    if (!uiReadText("Jméno nebo příjmení (i část)", text, sizeof text, 0))
        return;

    for (;;) {
        int n = hledej_ctenare(text, nalez, MAX_VYSLEDKU);
        if (n == 0) {
            uiMessage("Hledání", "Čtenář nebyl nalezen.");
            return;
        }

        for (int i = 0; i < n; i++) {
            snprintf(radky[i], sizeof radky[i], "%4d  %.20s %.20s", nalez[i]->ID,
                nalez[i]->jmeno, nalez[i]->prijmeni);
            volby[i] = radky[i];
        }

        sel = uiSelect("Výsledky hledání", volby, n, sel);
        if (sel < 0)
            return;
        detailCtenare(nalez[sel]->ID);
    }
}

void vypujckyCtenare(Session* s)
{
    int idCtenare;
    char nadpis[120];
    (void)s;

    if (!uiReadInt("ID čtenáře", PRVNI_ID_CTENARE, 999999, &idCtenare))
        return;

    Ctenar* c = najdi_ctenare(idCtenare);
    if (c == NULL) {
        uiError("Čtenář s tímto ID neexistuje.");
        return;
    }

    snprintf(nadpis, sizeof nadpis, "Výpůjčky: %s %s", c->jmeno, c->prijmeni);
    vypisVypujcky(idCtenare, nadpis);
}

void mojeVypujcky(Session* s)
{
    vypisVypujcky(s->id, "Moje výpůjčky");
}

void mojeRezervace(Session* s)
{
    static const char* volby[] = { "Zrušit rezervaci", "Zpět" };
    Ctenar* c = najdi_ctenare(s->id);
    char popis[300];
    Kniha* k;

    if (c == NULL || c->rezervovane_knihy.ID_knihy == 0) {
        uiMessage("Moje rezervace", "Nemáte žádnou rezervaci.\nRezervovat lze přes Hledat knihu.");
        return;
    }

    k = najdi_knihu(c->rezervovane_knihy.ID_knihy);
    if (k == NULL) {
        zrus_rezervaci(s->id);
        uiMessage("Moje rezervace", "Rezervovaná kniha už neexistuje, rezervace zrušena.");
        return;
    }

    snprintf(popis, sizeof popis,
        "Kniha:   %s\n"
        "Autor:   %s\n"
        "\n"
        "%s",
        k->nazev_knihy, k->nazev_autora,
        k->status == Vypujceno ? "Kniha je zatím vypůjčená." : "Kniha je vrácená, můžete si ji vyzvednout.");

    if (uiChoice("Moje rezervace", popis, volby, 2) == 0)
        zrusitRezervaci(s);
}

static int porovnejDostupnost(const void* a, const void* b)
{
    const Kniha* x = *(Kniha* const*)a;
    const Kniha* y = *(Kniha* const*)b;
    int vx = x->status == Vypujceno;
    int vy = y->status == Vypujceno;

    if (vx != vy)
        return vx - vy;
    return x->ID - y->ID;
}

void prehledDostupnosti(Session* s)
{
    static Kniha* seznam[MAX_KNIH];
    char nadpis[120];
    int vypujcenych = 0;
    (void)s;

    int n = vsechny_knihy(seznam, MAX_KNIH);
    if (n == 0) {
        uiMessage("Přehled knih", "V evidenci nejsou žádné knihy.");
        return;
    }

    for (int i = 0; i < n; i++)
        if (seznam[i]->status == Vypujceno)
            vypujcenych++;

    qsort(seznam, n, sizeof seznam[0], porovnejDostupnost);
    snprintf(nadpis, sizeof nadpis, "Knihy podle dostupnosti - dostupných %d, vypůjčených %d",
        n - vypujcenych, vypujcenych);
    vypisTabulkuKnih(nadpis, seznam, n);
}