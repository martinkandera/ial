/*
 * Použití binárních vyhledávacích stromů.
 *
 * S využitím Vámi implementovaného binárního vyhledávacího stromu (soubory ../iter/btree.c a ../rec/btree.c)
 * implementujte triviální funkci letter_count. Všimněte si, že výstupní strom může být značně degradovaný 
 * (až na úroveň lineárního seznamu). Jako typ hodnoty v uzlu stromu využijte 'INTEGER'.
 * 
 */

#include "../btree.h"
#include <stdio.h>
#include <stdlib.h>


/**
 * Vypočítání frekvence výskytů znaků ve vstupním řetězci.
 * 
 * Funkce inicilializuje strom a následně zjistí počet výskytů znaků a-z (case insensitive), znaku 
 * mezery ' ', a ostatních znaků (ve stromu reprezentováno znakem podtržítka '_'). Výstup je v 
 * uložen ve stromu.
 * 
 * Například pro vstupní řetězec: "abBccc_ 123 *" bude strom po běhu funkce obsahovat:
 * 
 * key | value
 * 'a'     1
 * 'b'     2
 * 'c'     3
 * ' '     2
 * '_'     5
 * 
 * Pro implementaci si můžete v tomto souboru nadefinovat vlastní pomocné funkce.
*/

void add_node(bst_node_t **tree, char key) {
    //Pokud je strom prazdny, vytvori novy uzel s danym klicem
    if(*tree == NULL) {
        if ((*tree = malloc(sizeof(bst_node_t))) == NULL) {
            //Chyba pri alokaci
            return;
        }
        (*tree)->key = key;
        (*tree)->right = NULL;
        (*tree)->left = NULL;

        // Nastavi obsah uzla
        (*tree)->content.type = INTEGER;
        (*tree)->content.value = malloc(sizeof(int));
        if ((*tree)->content.value == NULL) {
            // Chyba pri alokacii hodnoty
            free(*tree);
            *tree = NULL;
            return;
        }
        *((int*)(*tree)->content.value) = 1;  // Nastavi hodnotu na 1
    } else if ((*tree)->key == key) {
        //Pokud je klic stejny, zvysi se hodnota
        (*((int*)(*tree)->content.value))++;
    } else if (key < (*tree)->key) {
        //Pokud je klic mensi,
        //rekurzivne se zavola funkce pro levy podstrom
        add_node(&(*tree)->left, key);
    } else {
        //Jinak se zavola funkce pro pravy podstrom
        add_node(&(*tree)->right, key);
    }
}

void letter_count(bst_node_t **tree, char *input) {
    //Inicializace stromu
    if(*tree == NULL) {
        bst_init(tree);
    }
    int i = 0;
    //Dokud neni konec vstupniho retezce, prida se uzel do stromu
    while(input[i] != '\0') {
        char c = input[i];
        //Zmena velikosti pismen na mala
        if('A' <= c && c <= 'Z') {
            c = c + ('a' - 'A');
        } else if (!(('a' <= c && c <= 'z') || c == ' ')) {
            //Pokud neni male pismeno ani mezera, nahradi sa '_'
            c = '_';
        }
        //Pridani uzlu do stromu
        add_node(tree, c);
        i++;
    }
}