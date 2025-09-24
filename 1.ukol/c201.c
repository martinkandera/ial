/* c201.c **********************************************************************
** Téma: Jednosměrný lineární seznam
**
**                     Návrh a referenční implementace: Petr Přikryl, říjen 1994
**                                          Úpravy: Andrea Němcová listopad 1996
**                                                   Petr Přikryl, listopad 1997
**                                Přepracované zadání: Petr Přikryl, březen 1998
**                                  Přepis do jazyka C: Martin Tuček, říjen 2004
**                                              Úpravy: Kamil Jeřábek, září 2020
**                                                    Daniel Dolejška, září 2021
**                                                    Daniel Dolejška, září 2022
**
** Implementujte abstraktní datový typ jednosměrný lineární seznam.
** Užitečným obsahem prvku seznamu je celé číslo typu int.
** Seznam bude jako datová abstrakce reprezentován proměnnou typu List.
** Definici konstant a typů naleznete v hlavičkovém souboru c201.h.
**
** Vaším úkolem je implementovat následující operace, které spolu s výše
** uvedenou datovou částí abstrakce tvoří abstraktní datový typ List:
**
**      List_Dispose ....... zrušení všech prvků seznamu,
**      List_Init .......... inicializace seznamu před prvním použitím,
**      List_InsertFirst ... vložení prvku na začátek seznamu,
**      List_First ......... nastavení aktivity na první prvek,
**      List_GetFirst ...... vrací hodnotu prvního prvku,
**      List_DeleteFirst ... zruší první prvek seznamu,
**      List_DeleteAfter ... ruší prvek za aktivním prvkem,
**      List_InsertAfter ... vloží nový prvek za aktivní prvek seznamu,
**      List_GetValue ...... vrací hodnotu aktivního prvku,
**      List_SetValue ...... přepíše obsah aktivního prvku novou hodnotou,
**      List_Next .......... posune aktivitu na další prvek seznamu,
**      List_IsActive ...... zjišťuje aktivitu seznamu.
**
** Nemusíte ošetřovat situaci, kdy místo legálního ukazatele na seznam předá
** někdo jako parametr hodnotu NULL.
**
** Svou implementaci vhodně komentujte!
**/

#include "c201.h"

#include <stdio.h> // printf
#include <stdlib.h> // malloc, free

bool error_flag;
bool solved;

/**
 * Vytiskne upozornění na to, že došlo k chybě. Nastaví error_flag na logickou 1.
 * Tato funkce bude volána z některých dále implementovaných operací.
 */
void List_Error(void) {
	printf("*ERROR* The program has performed an illegal operation.\n");
	error_flag = true;
}

/**
 * Provede inicializaci seznamu list před jeho prvním použitím (tzn. žádná
 * z následujících funkcí nebude volána nad neinicializovaným seznamem).
 * Tato inicializace se nikdy nebude provádět nad již inicializovaným
 * seznamem, a proto tuto možnost neošetřujte. Vždy předpokládejte,
 * že neinicializované proměnné mají nedefinovanou hodnotu.
 *
 * @param list Ukazatel na strukturu jednosměrně vázaného seznamu
 */
void List_Init( List *list ) {
    // Inicializuje zoznam - nastavi firstElement a activeElement na NULL
    list->firstElement = NULL;
    list->activeElement = NULL;
}

/**
 * Zruší všechny prvky seznamu list a uvede seznam list do stavu, v jakém se nacházel
 * po inicializaci. Veškerá paměť používaná prvky seznamu list bude korektně
 * uvolněna voláním operace free.
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 **/
void List_Dispose( List *list ) {
    // Uvolni vsetky prvky zoznamu a resetuje jeho stav
    if(list == NULL || list->firstElement == NULL){
        return; // Ak je zoznam prazdny alebo ukazatel je NULL, nic sa nedeje
    }

    ListElementPtr element = list->firstElement; // Ukazatel na prvy prvok
    while (element != NULL){ // Prechadza zoznam a postupne uvolnuje prvky
        ListElementPtr tmp = element; // Docasne ulozi aktualny prvok
        element = element->nextElement; // Posunie ukazatel na dalsi prvok
        free(tmp); // Uvolni pamat aktualneho prvku
    }
    list->firstElement = NULL; // Resetuje ukazatel na prvy prvok
    list->activeElement = NULL; // Resetuje aktivny prvok
}

/**
 * Vloží prvek s hodnotou data na začátek seznamu list.
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * volá funkci List_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 * @param data Hodnota k vložení na začátek seznamu
 */
void List_InsertFirst( List *list, int data ) {
    // Vlozi novy prvok na zaciatok zoznamu
    ListElementPtr newElement = malloc(sizeof(struct ListElement));
    if(newElement == NULL){
        List_Error(); // Ak nie je dostatok pamate, vyvola chybu
    }
    else
    {
        newElement->data = data; // Nastavi hodnotu noveho prvku
        newElement->nextElement = list->firstElement; // Novy prvok ukazuje na prvy prvok zoznamu
        list->firstElement = newElement; // Nastavi novy prvok ako prvy v zozname
    }
}

/**
 * Nastaví aktivitu seznamu list na jeho první prvek.
 * Funkci implementujte jako jediný příkaz, aniž byste testovali,
 * zda je seznam list prázdný.
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 */
void List_First( List *list ) {
    // Nastavi aktivny prvok na prvy prvok zoznamu
    list->activeElement = list->firstElement;
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu prvního prvku seznamu list.
 * Pokud je seznam list prázdný, volá funkci List_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void List_GetFirst( List *list, int *dataPtr ) {
    // Ziska hodnotu prveho prvku zoznamu
    if(list->firstElement != NULL){
        *dataPtr = list->firstElement->data; // Ulozi hodnotu prveho prvku
    }
    else
    {
        List_Error(); // Ak je zoznam prazdny, vyvola chybu
    }
}

/**
 * Zruší první prvek seznamu list a uvolní jím používanou paměť.
 * Pokud byl rušený prvek aktivní, aktivita seznamu se ztrácí.
 * Pokud byl seznam list prázdný, nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 */
void List_DeleteFirst( List *list ) {
    // Odstrani prvy prvok zoznamu
    if(list->firstElement != NULL){
        if(list->firstElement == list->activeElement) list->activeElement = NULL; // Zrusi aktivitu, ak je aktivny prvok odstraneny
        ListElementPtr tmp = list->firstElement; // Docasne ulozi prvy prvok
        list->firstElement = list->firstElement->nextElement; // Posunie prvy prvok
        free(tmp); // Uvolni pamat prveho prvku
    }
}

/**
 * Zruší prvek seznamu list za aktivním prvkem a uvolní jím používanou paměť.
 * Pokud není seznam list aktivní nebo pokud je aktivní poslední prvek seznamu list,
 * nic se neděje.
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 */
void List_DeleteAfter( List *list ) {
    // Odstrani prvok za aktivnym prvkom
    if(list->activeElement != NULL && list->activeElement->nextElement != NULL){
        ListElementPtr tmp = list->activeElement->nextElement; // Docasne ulozi prvok za aktivnym
        list->activeElement->nextElement = tmp->nextElement; // Prepoji aktivny prvok s dalsim prvkom
        free(tmp); // Uvolni pamat odstraneneho prvku
    }
}

/**
 * Vloží prvek s hodnotou data za aktivní prvek seznamu list.
 * Pokud nebyl seznam list aktivní, nic se neděje!
 * V případě, že není dostatek paměti pro nový prvek při operaci malloc,
 * zavolá funkci List_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 * @param data Hodnota k vložení do seznamu za právě aktivní prvek
 */
void List_InsertAfter( List *list, int data ) {
    // Vlozi novy prvok za aktivny prvok
    if(list->activeElement != NULL){
        ListElementPtr newElement = malloc(sizeof(struct ListElement));
        if(newElement == NULL){
            List_Error(); // Ak nie je dostatok pamate, vyvola chybu
        }
        else
        {
            newElement->data = data; // Nastavi hodnotu noveho prvku
            newElement->nextElement = list->activeElement->nextElement; // Novy prvok ukazuje na prvok za aktivnym
            list->activeElement->nextElement = newElement; // Nastavi novy prvok za aktivny
        }
    }
}

/**
 * Prostřednictvím parametru dataPtr vrátí hodnotu aktivního prvku seznamu list.
 * Pokud seznam není aktivní, zavolá funkci List_Error().
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 * @param dataPtr Ukazatel na cílovou proměnnou
 */
void List_GetValue( List *list, int *dataPtr ) {
    // Ziska hodnotu aktivneho prvku
    if(list->activeElement != NULL){
        *dataPtr = list->activeElement->data; // Ulozi hodnotu aktivneho prvku
    }
    else
    {
        List_Error(); // Ak nie je aktivny prvok, vyvola chybu
    }
}

/**
 * Přepíše data aktivního prvku seznamu list hodnotou data.
 * Pokud seznam list není aktivní, nedělá nic!
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 * @param data Nová hodnota právě aktivního prvku
 */
void List_SetValue( List *list, int data ) {
    // Nastavi novu hodnotu pre aktivny prvok
    if(list->activeElement != NULL){
        list->activeElement->data = data; // Nastavi novu hodnotu aktivneho prvku
    }
}

/**
 * Posune aktivitu na následující prvek seznamu list.
 * Všimněte si, že touto operací se může aktivní seznam stát neaktivním.
 * Pokud není předaný seznam list aktivní, nedělá funkce nic.
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 */
void List_Next( List *list ) {
    // Posunie aktivitu na dalsi prvok
    if(list->activeElement != NULL){
        list->activeElement = list->activeElement->nextElement; // Nastavi aktivny prvok na dalsi
    }
}

/**
 * Je-li seznam list aktivní, vrací nenulovou hodnotu, jinak vrací 0.
 * Tuto funkci je vhodné implementovat jedním příkazem return.
 *
 * @param list Ukazatel na inicializovanou strukturu jednosměrně vázaného seznamu
 */
int List_IsActive( List *list ) {
    // Zisti, ci je zoznam aktivny
    return list->activeElement != NULL; // Vrati nenulovu hodnotu, ak je zoznam aktivny
}

/* Konec c201.c */
