/* ******************************* c206.c *********************************** */
/*  Předmět: Algoritmy (IAL) - FIT VUT v Brně                                 */
/*  Úkol: c206 - Dvousměrně vázaný lineární seznam                            */
/*  Návrh a referenční implementace: Bohuslav Křena, říjen 2001               */
/*  Vytvořil: Martin Tuček, říjen 2004                                        */
/*  Upravil: Kamil Jeřábek, září 2020                                         */
/*           Daniel Dolejška, září 2021                                       */
/*           Daniel Dolejška, září 2022                                       */
/* ************************************************************************** */
/*
** Implementujte abstraktní datový typ dvousměrně vázaný lineární seznam.
** Užitečným obsahem prvku seznamu je hodnota typu int. Seznam bude jako datová
** abstrakce reprezentován proměnnou typu DLList (DL znamená Doubly-Linked
** a slouží pro odlišení jmen konstant, typů a funkcí od jmen u jednosměrně
** vázaného lineárního seznamu). Definici konstant a typů naleznete
** v hlavičkovém souboru c206.h.
**
** Vaším úkolem je implementovat následující operace, které spolu s výše
** uvedenou datovou částí abstrakce tvoří abstraktní datový typ obousměrně
** vázaný lineární seznam:
**
**      DLL_Init ........... inicializace seznamu před prvním použitím,
**      DLL_Dispose ........ zrušení všech prvků seznamu,
**      DLL_InsertFirst .... vložení prvku na začátek seznamu,
**      DLL_InsertLast ..... vložení prvku na konec seznamu,
**      DLL_First .......... nastavení aktivity na první prvek,
**      DLL_Last ........... nastavení aktivity na poslední prvek,
**      DLL_GetFirst ....... vrací hodnotu prvního prvku,
**      DLL_GetLast ........ vrací hodnotu posledního prvku,
**      DLL_DeleteFirst .... zruší první prvek seznamu,
**      DLL_DeleteLast ..... zruší poslední prvek seznamu,
**      DLL_DeleteAfter .... ruší prvek za aktivním prvkem,
**      DLL_DeleteBefore ... ruší prvek před aktivním prvkem,
**      DLL_InsertAfter .... vloží nový prvek za aktivní prvek seznamu,
**      DLL_InsertBefore ... vloží nový prvek před aktivní prvek seznamu,
**      DLL_GetValue ....... vrací hodnotu aktivního prvku,
**      DLL_SetValue ....... přepíše obsah aktivního prvku novou hodnotou,
**      DLL_Previous ....... posune aktivitu na předchozí prvek seznamu,
**      DLL_Next ........... posune aktivitu na další prvek seznamu,
**      DLL_IsActive ....... zjišťuje aktivitu seznamu.
**
** Při implementaci jednotlivých funkcí nevolejte žádnou z funkcí
** implementovaných v rámci tohoto příkladu, není-li u funkce explicitně
** uvedeno něco jiného.
**
** Nemusíte ošetřovat situaci, kdy místo legálního ukazatele na seznam
** předá někdo jako parametr hodnotu NULL.
**
** Svou implementaci vhodně komentujte!
**
** Terminologická poznámka: Jazyk C nepoužívá pojem procedura.
** Proto zde používáme pojem funkce i pro operace, které by byly
** v algoritmickém jazyce Pascalovského typu implemenovány jako procedury
** (v jazyce C procedurám odpovídají funkce vracející typ void).
**
**/

#include "c206.h"

bool error_flag;
bool solved;

/**
 * Vytiskne upozornění na to, že došlo k chybě.
 * Tato funkce bude volána z některých dále implementovaných operací.
 */
void DLL_Error(void) {
    printf("*ERROR* The program has performed an illegal operation.\n");
    error_flag = true;
}

/**
 * Provede inicializaci seznamu list před jeho prvním použitím (tzn. žádná
 * z následujících funkcí nebude volána nad neinicializovaným seznamem).
 * Tato inicializace se nikdy nebude provádět nad již inicializovaným seznamem,
 * a proto tuto možnost neošetřujte.
 * Vždy předpokládejte, že neinicializované proměnné mají nedefinovanou hodnotu.
 *
 * @param list Ukazatel na strukturu dvousměrně vázaného seznamu
 */
void DLL_Init( DLList *list ) {
    // Inicializuje zoznam, nastavi prvky na NULL a dlzku na 0
    list->firstElement = NULL;
    list->activeElement = NULL;
    list->lastElement = NULL;
    list->currentLength = 0;
}

/**
 * Zruší všechny prvky seznamu list a uvede seznam do stavu, v jakém se nacházel
 * po inicializaci.
 * Rušené prvky seznamu budou korektně uvolněny voláním operace free.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Dispose( DLList *list ) {
// Postupne uvolnuje vsetky prvky zoznamu
    while(list->firstElement != NULL)
    {
        if(list->firstElement == list->activeElement) // Ak je aktivny prvok, zrusime aktivitu
            list->activeElement = NULL;

        DLLElementPtr tmp = list->firstElement; // Docasne ulozime prvy prvok
        list->firstElement = list->firstElement->nextElement; // Posunieme ukazatel na dalsi prvok

        free(tmp); // Uvolnime pamat
    }
    list->lastElement = NULL; // Nastavime posledny prvok na NULL
    list->currentLength = 0; // Vynulujeme dlzku zoznamu
}

/**
 * Vloží nový prvek na začátek seznamu list.
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení na začátek seznamu
 */
void DLL_InsertFirst( DLList *list, long data ) {
    // Vlozi novy prvok na zaciatok zoznamu
    DLLElementPtr new = malloc(sizeof(struct DLLElement));
    if(new == NULL) {
        DLL_Error(); // Ak nie je dostatok pamate, vyvola chybu
        return;
    }
    new->data = data; // Nastavi data do noveho prvku
    new->nextElement = list->firstElement; // Pripoji novy prvok pred existujuci prvy prvok
    new->previousElement = NULL; // Prvy prvok nema predchodcu

    if(list->firstElement != NULL)
    {
        list->firstElement->previousElement = new; // Nastavi novy prvok ako predchodcu stareho prveho prvku
    }
    else
    {
        list->lastElement = new; // Ak bol zoznam prazdny, nastavi novy prvok ako posledny
    }

    list->firstElement = new; // Novy prvok sa stava prvym prvkom
    list->currentLength++; // Zvysi pocet prvkov v zozname
}

/**
 * Vloží nový prvek na konec seznamu list (symetrická operace k DLL_InsertFirst).
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení na konec seznamu
 */
void DLL_InsertLast( DLList *list, long data ) {
    // Vlozi novy prvok na koniec zoznamu
    DLLElementPtr new = malloc(sizeof(struct DLLElement));
    if(new == NULL)
    {
        DLL_Error(); // Ak nie je dostatok pamate, vyvola chybu
        return;
    }

    new->data = data; // Nastavi data do noveho prvku
    new->nextElement = NULL; // Posledny prvok nema nasledovnika
    new->previousElement = list->lastElement; // Novy prvok pripoji za posledny prvok

    if(list->lastElement != NULL)
    {
        list->lastElement->nextElement = new; // Prepoji predchadzajuci posledny prvok na novy
    }
    else
    {
        list->firstElement = new; // Ak bol zoznam prazdny, nastavi novy prvok ako prvy
    }

    list->lastElement = new; // Novy prvok sa stava poslednym
    list->currentLength++; // Zvysi pocet prvkov v zozname
}

/**
 * Nastaví první prvek seznamu list jako aktivní.
 * Funkci implementujte jako jediný příkaz, aniž byste testovali,
 * zda je seznam list prázdný.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_First( DLList *list ) {
    // Nastavi prvy prvok ako aktivny
    list->activeElement = list->firstElement;
}

/**
 * Nastaví poslední prvek seznamu list jako aktivní.
 * Funkci implementujte jako jediný příkaz, aniž byste testovali,
 * zda je seznam list prázdný.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Last( DLList *list ) {
    // Nastavi posledny prvok ako aktivny
    list->activeElement = list->lastElement;
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu prvního prvku seznamu list.
 * Pokud je seznam list prázdný, volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void DLL_GetFirst( DLList *list, long *dataPtr ) {
    // Vrati hodnotu prveho prvku, ak zoznam nie je prazdny
    if(list->firstElement == NULL)
    {
        DLL_Error(); // Ak je zoznam prazdny, vyvola chybu
        return;
    }
    *dataPtr = list->firstElement->data; // Vrati hodnotu prveho prvku
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu posledního prvku seznamu list.
 * Pokud je seznam list prázdný, volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void DLL_GetLast( DLList *list, long *dataPtr ) {
    // Vrati hodnotu posledneho prvku, ak zoznam nie je prazdny
    if(list->lastElement == NULL)
    {
        DLL_Error(); // Ak je zoznam prazdny, vyvola chybu
        return;
    }
    *dataPtr = list->lastElement->data; // Vrati hodnotu posledneho prvku
}

/**
 * Zruší první prvek seznamu list.
 * Pokud byl první prvek aktivní, aktivita se ztrácí.
 * Pokud byl seznam list prázdný, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteFirst( DLList *list ) {
    // Odstrani prvy prvok zoznamu
    if(list->firstElement == NULL) return; // Ak je zoznam prazdny, nic nerobime

    if(list->activeElement == list->firstElement) // Ak je prvy prvok aktivny, zrusime aktivitu
        list->activeElement = NULL;

    DLLElementPtr next = list->firstElement->nextElement; // Ziskame ukazatel na dalsi prvok

    if(next == NULL)
    {
        list->lastElement = NULL; // Ak bol prvy prvok aj posledny, vynulujeme ukazatele
    }
    else
    {
        next->previousElement = NULL; // Ak je zoznam dlhsi, odstranime ukazovatel na prvy prvok
    }

    free(list->firstElement); // Uvolnime pamat prveho prvku
    list->firstElement = next; // Nastavime novy prvy prvok
    list->currentLength--; // Znizime pocet prvkov
}

/**
 * Zruší poslední prvek seznamu list.
 * Pokud byl poslední prvek aktivní, aktivita seznamu se ztrácí.
 * Pokud byl seznam list prázdný, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteLast( DLList *list ) {
    // Odstrani posledny prvok zoznamu
    if(list->lastElement == NULL) return; // Ak je zoznam prazdny, nic nerobime

    if(list->activeElement == list->lastElement) // Ak je posledny prvok aktivny, zrusime aktivitu
        list->activeElement = NULL;

    DLLElementPtr prev = list->lastElement->previousElement; // Ziskame ukazatel na predosly prvok

    if(prev == NULL)
    { // Ak bol posledny prvok aj prvy, vynulujeme ukazatele
        list->firstElement = NULL;
    }
    else
    {
        prev->nextElement = NULL; // Ak je zoznam dlhsi, odstranime ukazovatel na posledny prvok
    }

    free(list->lastElement); // Uvolnime pamat posledneho prvku
    list->lastElement = prev; // Nastavime novy posledny prvok
    list->currentLength--; // Znizime pocet prvkov
}

/**
 * Zruší prvek seznamu list za aktivním prvkem.
 * Pokud je seznam list neaktivní nebo pokud je aktivní prvek
 * posledním prvkem seznamu, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteAfter( DLList *list ) {
    // Odstrani prvok za aktivnym prvkom
    if(list->activeElement == NULL || list->activeElement->nextElement == NULL)
        return; // Ak nie je aktivny prvok alebo nema nasledovnika, nic nerobime

    DLLElementPtr next = list->activeElement->nextElement; // Ziskame ukazatel na nasledovnika
    list->activeElement->nextElement = next->nextElement; // Prepojime aktivny prvok s nasledovnikom

    if(next->nextElement != NULL)
    {
        next->nextElement->previousElement = list->activeElement; // Prepojime nasledovnika s aktivnym prvkom
    }
    else
    {
        list->lastElement = list->activeElement; // Ak je to posledny prvok, upravime ukazatel na posledny
    }

    free(next); // Uvolnime pamat odstraneneho prvku
    list->currentLength--; // Znizime pocet prvkov
}

/**
 * Zruší prvek před aktivním prvkem seznamu list .
 * Pokud je seznam list neaktivní nebo pokud je aktivní prvek
 * prvním prvkem seznamu, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_DeleteBefore( DLList *list ) {
    // Odstrani prvok pred aktivnym prvkom
    if(list->activeElement == NULL || list->activeElement->previousElement == NULL)
        return; // Ak nie je aktivny prvok alebo nema predchodcu, nic nerobime

    DLLElementPtr prev = list->activeElement->previousElement; // Ziskame ukazatel na predchodcu
    list->activeElement->previousElement = prev->previousElement; // Prepojime aktivny prvok s predchodcom

    if(prev->previousElement != NULL)
    {
        prev->previousElement->nextElement = list->activeElement; // Prepojime predchodcu s aktivnym prvkom
    }
    else
    { // Ak je to prvy prvok, upravime ukazatel na prvy prvok
        list->firstElement = list->activeElement;
    }

    free(prev); // Uvolnime pamat odstraneneho prvku
    list->currentLength--; // Znizime pocet prvkov
}

/**
 * Vloží prvek za aktivní prvek seznamu list.
 * Pokud nebyl seznam list aktivní, nic se neděje.
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení do seznamu za právě aktivní prvek
 */
void DLL_InsertAfter( DLList *list, long data ) {
    // Vlozi novy prvok za aktivny prvok
    if(list->activeElement == NULL) return; // Ak nie je aktivny prvok, nic nerobime

    DLLElementPtr new = malloc(sizeof(struct DLLElement)); // Vytvorime novy prvok
    if(new == NULL)
    {
        DLL_Error(); // Ak nie je dostatok pamate, vyvolame chybu
        return;
    }
    new->data = data; // Nastavime data do noveho prvku
    new->previousElement = list->activeElement; // Pripojime novy prvok za aktivny prvok
    new->nextElement = list->activeElement->nextElement; // Prepojime novy prvok s nasledovnikom
    list->activeElement->nextElement = new; // Nastavime novy prvok ako nasledovnika

    if(list->activeElement != list->lastElement)
    {
        new->nextElement->previousElement = new; // Prepojime nasledovnika s novym prvkom
    }
    else
    {
        list->lastElement = new; // Ak bol aktivny prvok posledny, novy prvok sa stava poslednym
    }
    list->currentLength++; // Zvysime pocet prvkov
}

/**
 * Vloží prvek před aktivní prvek seznamu list.
 * Pokud nebyl seznam list aktivní, nic se neděje.
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci DLL_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Hodnota k vložení do seznamu před právě aktivní prvek
 */
void DLL_InsertBefore( DLList *list, long data ) {
    // Vlozi novy prvok pred aktivny prvok
    if(list->activeElement == NULL) return; // Ak nie je aktivny prvok, nic nerobime

    DLLElementPtr new = malloc(sizeof(struct DLLElement)); // Vytvorime novy prvok
    if(new == NULL)
    {
        DLL_Error(); // Ak nie je dostatok pamate, vyvolame chybu
        return;
    }

    new->data = data; // Nastavime data do noveho prvku
    new->nextElement = list->activeElement; // Pripojime novy prvok pred aktivny prvok
    new->previousElement = list->activeElement->previousElement; // Prepojime novy prvok s predchodcom
    list->activeElement->previousElement = new; // Nastavime novy prvok ako predchodcu

    if(list->activeElement != list->firstElement)
    {
        new->previousElement->nextElement = new; // Prepojime predchodcu s novym prvkom
    }
    else
    {
        list->firstElement = new; // Ak bol aktivny prvok prvy, novy prvok sa stava prvym
    }

    list->currentLength++; // Zvysime pocet prvkov
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu aktivního prvku seznamu list.
 * Pokud seznam list není aktivní, volá funkci DLL_Error ().
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void DLL_GetValue( DLList *list, long *dataPtr ) {
    // Vrati hodnotu aktivneho prvku, ak je aktivny
    if(list->activeElement == NULL)
    {
        DLL_Error(); // Ak zoznam nie je aktivny, vyvolame chybu
        return;
    }
    *dataPtr = list->activeElement->data; // Vrati hodnotu aktivneho prvku
}

/**
 * Přepíše obsah aktivního prvku seznamu list.
 * Pokud seznam list není aktivní, nedělá nic.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param data Nová hodnota právě aktivního prvku
 */
void DLL_SetValue( DLList *list, long data ) {
    // Nastavi novu hodnotu aktivneho prvku, ak je aktivny
    if (list->activeElement == NULL) {
        return; // Ak nie je aktivny prvok, nic nerobime
    }
    list->activeElement->data = data; // Nastavime novu hodnotu do aktivneho prvku
}

/**
 * Posune aktivitu na následující prvek seznamu list.
 * Není-li seznam aktivní, nedělá nic.
 * Všimněte si, že při aktivitě na posledním prvku se seznam stane neaktivním.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Next( DLList *list ) {
    // Posunie aktivitu na dalsi prvok
    if(list->activeElement == NULL)
    {
        return; // Ak nie je aktivny prvok, nic nerobime
    }
    list->activeElement = list->activeElement->nextElement; // Posunieme aktivitu na dalsi prvok
}


/**
 * Posune aktivitu na předchozí prvek seznamu list.
 * Není-li seznam aktivní, nedělá nic.
 * Všimněte si, že při aktivitě na prvním prvku se seznam stane neaktivním.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 */
void DLL_Previous( DLList *list ) {
    // Posunie aktivitu na predchadzajuci prvok
    if(list->activeElement == NULL)
    {
        return; // Ak nie je aktivny prvok, nic nerobime
    }
    list->activeElement = list->activeElement->previousElement; // Posunieme aktivitu na predchadzajuci prvok
}

/**
 * Je-li seznam list aktivní, vrací nenulovou hodnotu, jinak vrací 0.
 * Funkci je vhodné implementovat jedním příkazem return.
 *
 * @param list Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 *
 * @returns Nenulovou hodnotu v případě aktivity prvku seznamu, jinak nulu
 */
bool DLL_IsActive( DLList *list ) {
    // Zisti, ci je zoznam aktivny
    return (list->activeElement != NULL); // Ak je aktivny prvok, vracia nenulovu hodnotu, inak nulu
}

/* Konec c206.c */
