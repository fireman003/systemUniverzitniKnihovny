Vývojový deník

https://canva.link/8eoq8jrl7zcpuhh

9.11 - Marek Havel - Dokončení modulu uživatelského rozhraní (ui.h, ui.c). Ovládání šipkami, okna uprostřed obrazovky, přihlášení a registrace, menu podle role, formuláře s kontrolou vstupů (prázdné pole, číslo, max. délka, zakázaný znak ;), hlášky a potvrzení Ano/Ne.

9.11 - Jan Kološ - Definování struktury knihy

9.11. - Jakub Lhota - Dokončený prototyp základu ukládání dat. Právě řeším, jak napojit ukládání na struktury knihy od Jana Kološe. Problém bylo, že mi chybělo pár závorek. :)

15.11. - Jan Kološ - definovaní struktury Knihovníka a Čtenáře. Spravení syntaxe. Čekaní na zpětnou vazbu.

16.11. - Filip Bobvoš - Pridanie diagramu celého programu spolu s diagramami jednotlivých úloh.

17.11. - Jakub Lhota - upravení ukládání knih, aby to sedělo se strukturou od Honzy a přidání funkce na načtení uloženého souboru knih. Právě řeším jak přidat zbylé struktury na uložení. Problém byl napasování ukládání na jinou hlavičku.

22.11. - Jakub Lhota - Přidání ukládání čtenářů a knihovníků, podle Honzovy hlavičky. Knihovníci se ukládají stejně jako knihy, akorát čtenářům se ukládá i ID vypujčených a rezervovaných knih. Teď čekám na další úpravu hlavičky abych přidal nové ukládání a načítání. Problém byl vymyslet ukládání ID těch rezervovaných a vypujčených knih.

22.11 - Marek Havel - Vytvoření hlavičkových souborů s metodami podle UML návrhu.

23.11. - Marek Havel - Oprava syntaktických chyb v projektu. Odebrání diakritiky z názvů ve strukturách. Přejmenování Header1.h na uloziste.h a doplnění deklarací metod. Vytvoření nastaveni.h pro #define (název souboru knih, max. počet knih). Základní logika v mainu, program se poprvé spustí.

25.11. - Marek Havel - Přihlášení podle UML přes ID.

27.11. - Marek Havel - Obrazovky pro knihy: přehled, přidání, hledání, detail, úprava a smazání. Nový soubor obrazovky.c/h a funkce uiChoice pro detail s výběrem akcí.

29.11. - Jakub Lhota - upravení uloziste.c, aby bylo kompatibilní s uloziste.h a předělání načítání knih,aby se ukládaly do pole knih. Další drobné úpravy zbytku ukládání podle uloziste.h 

29.11. - Marek Havel - Výpůjčky: půjčení a vrácení knihy (z detailu i podle ID), kontrola dostupnosti a existence čtenáře, datum vrácení +30 dní.

30.11. - Marek Havel - Obrazovky pro čtenáře (přidání, přehled, hledání, detail, úprava, smazání, výpůjčky čtenáře, moje výpůjčky). Rezervace vypůjčených knih. Kontrola e-mailu při registraci. Problém byl, že nové knihy byly rovnou rezervované kvůli pořadí v enumu, vyřešeno prohozením.

1.12. - Marek Havel - Přehled knih podle dostupnosti pro vedoucího. Ukládání a načítání výpůjček a čtenářů, data se ukládají po každé akci a načtou se při spuštění.

1.12. - Jakub Lhota - Velké zpřehlednění kódu. Znovu přidání načítání čtenářů a ukládání knihovníků, které někam někdy zmizelo. Nahrazeny všechny printf zprávy při erroru a úspěšném ukládání a načítání, za Markovy uiError a uiSuccess zprávy.

3.12. - Filip Bobvoš - Upravil som diagram PRIDANIE_knihy_1 (Knihovník) a PRIDANIE_knihy (Správca_dat).

3.12. - Marek Havel - Poslední úpravy před prezentací: oprava menu (pořadí definic v main.c), úprava rezervací na novou strukturu (ID_knihy, ID_ctenare), oprava hlášky při vrácení nevypůjčené knihy a ladění ukládání a načítání čtenářů.
