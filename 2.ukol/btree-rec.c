/*
 * Binární vyhledávací strom — rekurzivní varianta
 *
 * S využitím datových typů ze souboru btree.h a připravených koster funkcí
 * implementujte binární vyhledávací strom pomocí rekurze.
 */

#include "../btree.h"
#include <stdio.h>
#include <stdlib.h>

/*
 * Inicializace stromu.
 *
 * Uživatel musí zajistit, že inicializace se nebude opakovaně volat nad
 * inicializovaným stromem. V opačném případě může dojít k úniku paměti (memory
 * leak). Protože neinicializovaný ukazatel má nedefinovanou hodnotu, není
 * možné toto detekovat ve funkci.
 */
void bst_init(bst_node_t **tree)
{
    *tree = NULL;
}

/*
 * Vyhledání uzlu v stromu.
 *
 * V případě úspěchu vrátí funkce hodnotu true a do proměnné value zapíše
 * ukazatel na obsah daného uzlu. V opačném případě funkce vrátí hodnotu false a proměnná
 * value zůstává nezměněná.
 *
 * Funkci implementujte rekurzivně bez použité vlastních pomocných funkcí.
 */
bool bst_search(bst_node_t *tree, char key, bst_node_content_t **value)
{
    // Ak je strom alebo hladany kluc prazdny, vrati sa false
    if(tree == NULL || value == NULL)
        return false;
    // Ak je kluc rovnaky, vrati sa true a hodnota
    if(tree->key == key){
        *value = &tree->content;
        return true;
    }
    // Rekurzivne sa hlada v lavom alebo pravom podstrome
    if(key < tree->key)
    {
        return bst_search(tree->left, key, value);
    }
    else
    {
        return bst_search(tree->right, key, value);
    }
}

/*
 * Vložení uzlu do stromu.
 *
 * Pokud uzel se zadaným klíče už ve stromu existuje, nahraďte jeho hodnotu.
 * Jinak vložte nový listový uzel.
 *
 * Výsledný strom musí splňovat podmínku vyhledávacího stromu — levý podstrom
 * uzlu obsahuje jenom menší klíče, pravý větší.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_insert(bst_node_t **tree, char key, bst_node_content_t value)
{
    // Ak je strom prazdny, vytvori novy uzel s danym klucom
    if(*tree == NULL)
    {
        if ((*tree = malloc(sizeof(bst_node_t))) == NULL) {
            // Chyba pri alokacii
            return;
        }

        (*tree)->key = key;
        (*tree)->left = NULL;
        (*tree)->right = NULL;
        (*tree)->content = value;
        // Ak je kluc rovnaky, zvysi sa hodnota
    } else if((*tree)->key == key){
        (*tree)->content = value;
        // Rekurzivne sa prida uzel do laveho alebo praveho podstromu
    } else if(key < (*tree)->key){
        bst_insert(&(*tree)->left, key, value);
    } else {
        bst_insert(&(*tree)->right, key, value);
    }
}

/*
 * Pomocná funkce která nahradí uzel nejpravějším potomkem.
 *
 * Klíč a hodnota uzlu target budou nahrazeny klíčem a hodnotou nejpravějšího
 * uzlu podstromu tree. Nejpravější potomek bude odstraněný. Funkce korektně
 * uvolní všechny alokované zdroje odstraněného uzlu.
 *
 * Funkce předpokládá, že hodnota tree není NULL.
 *
 * Tato pomocná funkce bude využitá při implementaci funkce bst_delete.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_replace_by_rightmost(bst_node_t *target, bst_node_t **tree)
{
    //Pokud je pravy podstrom prazdny, hahradi ho
    if((*tree)->right == NULL){
        target->key = (*tree)->key;
        target->content = (*tree)->content;
        bst_node_t *tmp = *tree;
        *tree = (*tree)->left;
        free(tmp);
    } else{
        //Jinak se rekurzivne zavola funkce pro pravy podstrom
        bst_replace_by_rightmost(target, &(*tree)->right);
    }
}

/*
 * Odstranění uzlu ze stromu.
 *
 * Pokud uzel se zadaným klíčem neexistuje, funkce nic nedělá.
 * Pokud má odstraněný uzel jeden podstrom, zdědí ho rodič odstraněného uzlu.
 * Pokud má odstraněný uzel oba podstromy, je nahrazený nejpravějším uzlem
 * levého podstromu. Nejpravější uzel nemusí být listem.
 *
 * Funkce korektně uvolní všechny alokované zdroje odstraněného uzlu.
 *
 * Funkci implementujte rekurzivně pomocí bst_replace_by_rightmost a bez
 * použití vlastních pomocných funkcí.
 */
void bst_delete(bst_node_t **tree, char key)
{
    //Pokud je strom prazdny, nedeje se nic
    if(*tree == NULL){
        return;
    }
    //Rekurzivne se hleda v levem nebo pravem podstromu
    if((*tree)->key > key){
        bst_delete(&(*tree)->left, key);
    }
    if((*tree)->key < key){
        bst_delete(&(*tree)->right, key);
    }
    //Pokud je klic stejny, odstrani se uzel
    if((*tree)->key == key){ //odstranit?
        if((*tree)->left == NULL){
            bst_node_t *tmp = *tree;
            *tree = (*tree)->right;
            free(tmp);
            return;
        }
        //Pokud je pravy podstrom prazdny, nahrazi se nejpravejsim uzlem leveho podstromu
        if((*tree)->right == NULL){
            bst_node_t *tmp = *tree;
            *tree = (*tree)->left;
            free(tmp);
            return;
        }
        //Jinak se nahrazi nejpravejsim uzlem leveho podstromu
        if((*tree)->left == NULL && (*tree)->right == NULL){
            free(*tree);
            *tree = NULL;
            return;
        }
        bst_replace_by_rightmost(*tree, &(*tree)->left);
    }
}

/*
 * Zrušení celého stromu.
 *
 * Po zrušení se celý strom bude nacházet ve stejném stavu jako po
 * inicializaci. Funkce korektně uvolní všechny alokované zdroje rušených
 * uzlů.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_dispose(bst_node_t **tree)
{
    //Pokud je strom prazdny, nedeje se nic
    if(*tree == NULL){
        return;
    }
    //Rekurzivne se zrusi levy a pravy podstrom
    bst_dispose(&(*tree)->left);
    bst_dispose(&(*tree)->right);
    free(*tree);
    *tree = NULL;
}

/*
 * Preorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_preorder(bst_node_t *tree, bst_items_t *items)
{
    //Pokud je strom prazdny, nedeje se nic
    if(tree == NULL){
        return;
    }
    //Rekurzivne se zavola funkce pro levy a pravy podstrom
    bst_add_node_to_items(tree, items);
    bst_preorder(tree->left, items);
    bst_preorder(tree->right, items);
}

/*
 * Inorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_inorder(bst_node_t *tree, bst_items_t *items)
{
    //Pokud je strom prazdny, nedeje se nic
    if(tree == NULL){
        return;
    }
    //Rekurzivne se zavola funkce pro levy a pravy podstrom
    bst_inorder(tree->left, items);
    bst_add_node_to_items(tree, items);
    bst_inorder(tree->right, items);
}

/*
 * Postorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte rekurzivně bez použití vlastních pomocných funkcí.
 */
void bst_postorder(bst_node_t *tree, bst_items_t *items)
{
    //Pokud je strom prazdny, nedeje se nic
    if(tree == NULL){
        return;
    }
    //Rekurzivne se zavola funkce pro levy a pravy podstrom
    bst_postorder(tree->left, items);
    bst_postorder(tree->right, items);
    bst_add_node_to_items(tree, items);
}
