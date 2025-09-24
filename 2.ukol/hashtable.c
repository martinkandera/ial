/*
 * Tabulka s rozptýlenými položkami
 *
 * S využitím datových typů ze souboru hashtable.h a připravených koster
 * funkcí implementujte tabulku s rozptýlenými položkami s explicitně
 * zretězenými synonymy.
 *
 * Při implementaci uvažujte velikost tabulky HT_SIZE.
 */

#include "hashtable.h"
#include <stdlib.h>
#include <string.h>

int HT_SIZE = MAX_HT_SIZE;

/*
 * Rozptylovací funkce která přidělí zadanému klíči index z intervalu
 * <0,HT_SIZE-1>. Ideální rozptylovací funkce by měla rozprostírat klíče
 * rovnoměrně po všech indexech. Zamyslete sa nad kvalitou zvolené funkce.
 */
int get_hash(char *key) {
  int result = 1;
  int length = strlen(key);
  for (int i = 0; i < length; i++) {
    result += key[i];
  }
  return (result % HT_SIZE);
}

/*
 * Inicializace tabulky — zavolá sa před prvním použitím tabulky.
 */
void ht_init(ht_table_t *table) {
    //Projde vsechny sloty v tabulce
    for(int i = 0; i < HT_SIZE; i++) {
        //Nastavi ukazatel na NULL
        (*table)[i] = NULL;
    }
}

/*
 * Vyhledání prvku v tabulce.
 *
 * V případě úspěchu vrací ukazatel na nalezený prvek; v opačném případě vrací
 * hodnotu NULL.
 */
ht_item_t *ht_search(ht_table_t *table, char *key) {
    //Ziska index do tabulky
    int location = get_hash(key);
    ht_item_t *item = (*table)[location];
    //Projde vsechny prvky v danem slotu
    for(int i = 0; i < HT_SIZE; i++) {
        if(item != NULL) {
            if(strcmp(item->key, key) == 0) {
                return item;
            }
            item = item->next;
        }
    }
    // Vrati NULL pokud prvek nebyl nalezen
    return NULL;
}

/*
 * Vložení nového prvku do tabulky.
 *
 * Pokud prvek s daným klíčem už v tabulce existuje, nahraďte jeho hodnotu.
 *
 * Při implementaci využijte funkci ht_search. Pri vkládání prvku do seznamu
 * synonym zvolte nejefektivnější možnost a vložte prvek na začátek seznamu.
 */
void ht_insert(ht_table_t *table, char *key, float value) {
    //Ziska prvek z tabulky
    ht_item_t *element = ht_search(table, key);
    int location = get_hash(key);
    //Pokud prvek existuje, nastavi jeho hodnotu
    if(element != NULL) {
        element->value = value;
    } else if((*table)[location] != NULL) {
        //Pokud prvek neexistuje, vytvori novy a vlozi ho na zacatek seznamu
        ht_item_t *tmp = malloc(sizeof(ht_item_t));
        tmp->key = key;
        tmp->value = value;
        tmp->next = (*table)[location];
        (*table)[location] = tmp;
    }//Pokud je slot prazdny, vytvori novy prvek
    else {
        ht_item_t *tmp = malloc(sizeof(ht_item_t));
        tmp->key = key;
        tmp->value = value;
        tmp->next = NULL;
        (*table)[location] = tmp;
    }
}

/*
 * Získání hodnoty z tabulky.
 *
 * V případě úspěchu vrací funkce ukazatel na hodnotu prvku, v opačném
 * případě hodnotu NULL.
 *
 * Při implementaci využijte funkci ht_search.
 */
float *ht_get(ht_table_t *table, char *key) {
    //Ziska prvek z tabulky
    ht_item_t *element = ht_search(table, key);
    //Pokud prvek existuje, vrati jeho hodnotu
    if(element != NULL) {
        return &(element->value);
    }
    //Pokud prvek neexistuje, vrati NULL
    return NULL;
}

/*
 * Smazání prvku z tabulky.
 *
 * Funkce korektně uvolní všechny alokované zdroje přiřazené k danému prvku.
 * Pokud prvek neexistuje, funkce nedělá nic.
 *
 * Při implementaci NEPOUŽÍVEJTE funkci ht_search.
 */
void ht_delete(ht_table_t *table, char *key) {
    //Ziska index do tabulky
    int location = get_hash(key);
    ht_item_t *element = (*table)[location];
    ht_item_t *prev = NULL;
    //Pokud je slot prazdny, funkce nedela nic
    if(element == NULL) {
        return;
    }
    //Projde vsechny prvky v danem slotu
    while(element != NULL) {
        if(strcmp(element->key, key) == 0) {
            if(prev == NULL) {
                (*table)[location] = element->next;
            } else {
                prev->next = element->next;
            }
            free(element);
            return;
        }
        prev = element;
        element = element->next;
    }
    //Pokud prvek neexistuje, funkce nedela nic
}

/*
 * Smazání všech prvků z tabulky.
 *
 * Funkce korektně uvolní všechny alokované zdroje a uvede tabulku do stavu po 
 * inicializaci.
 */
void ht_delete_all(ht_table_t *table) {
    ht_item_t *element = NULL;
    ht_item_t *next = NULL;
    //Projde vsechny prvky v danem slotu
    for(int i = 0; i < HT_SIZE; i++) {
        element = (*table)[i];
        while(element != NULL) {
            next = element->next;
            free(element);
            element = next;
        }
        //Nastavi ukazatel na NULL
        (*table)[i] = NULL;
    }
}
