#ifndef Defstruct
#define Defstruct


typedef struct
{
	int den;
	int mesic;
	int rok;
} Datum;

typedef enum
{
	Nerezervovano,
	Rezervovano
} Rezervace;

typedef struct
{
	int ID;
	int	ID_knihy;
	int ID_ctenare;
	Datum Rezervovano_pro_den;
} Rezervovana;

typedef enum
{
	Vypujceno,
	V_knihovne
} Status;

typedef struct
{
	int ID;
	char nazev_knihy[50];
	char nazev_autora[50];
	char zanr[50];
	int pocet_stran;
	Rezervace je_rezervovano;
	Datum datum_vydani;
	Status status;
} Kniha;

typedef struct 
{
	int ID;
	int ID_knihy;
	int ID_ctenare;
	Datum vypujceno_od;
	Datum vypujceno_do;
} Vypujcka;

typedef struct
{
	int ID;
	char jmeno[50];
	char prijmeni[50];
	char email[50];
	int telefon;
	Vypujcka vypujcene_knihy;
	Rezervovana rezervovane_knihy;
} Ctenar;

typedef struct
{
	int ID;
	char jmeno[50];
	char prijmeni[50];
	char email[50];
	int telefon;
} Knihovnik;



int uloz_knihy(Kniha pole_knih[], int pocet_knih, const char* nazev_souboru);
int nacti_knihy(Kniha pole_knih[], int max_knih, const char* nazev_souboru);

int uloz_knihovniky(Knihovnik pole_knihovniku[], int pocet_knihovniku, const char* nazev_souboru);
int nacti_knihovniky(Knihovnik pole_knihovniku[], const char* nazev_souboru);

int uloz_ctenare(Ctenar pole_ctenaru[], int pocet_ctenaru, int pocet_knih, const char* nazev_souboru);
int nacti_ctenare(Ctenar pole_ctenaru[], int max_ctenaru, const char* nazev_souboru);

#endif // Defstruct