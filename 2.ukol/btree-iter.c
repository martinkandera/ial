/*
 * Binární vyhledávací strom — iterativní varianta
 *
 * S využitím datových typů ze souboru btree.h, zásobníku ze souboru stack.h
 * a připravených koster funkcí implementujte binární vyhledávací
 * strom bez použití rekurze.
 */

#include "../btree.h"
#include "stack.h"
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
    //Nastavi ukazatel na koren stromu na NULL, co znaci prazdnej strom
    *tree = NULL;
}

/*
 * Vyhledání uzlu v stromu.
 *
 * V případě úspěchu vrátí funkce hodnotu true a do proměnné value zapíše
 * ukazatel na obsah daného uzlu. V opačném případě funkce vrátí hodnotu false a proměnná
 * value zůstává nezměněná.
 *
 * Funkci implementujte iterativně bez použité vlastních pomocných funkcí.
 */
bool bst_search(bst_node_t *tree, char key, bst_node_content_t **value)
{
    // Kontrola, ci je strom alebo premenna value nulove
    if(tree == NULL || value == NULL)
        return false;

    // Iteracia cez strom, kym nedojdeme na jeho koniec
    while(tree != NULL) {
        if(tree->key == key) {
            // Ak sa kluc uzlu zhoduje s hladanym klucem, ulozime do value ukazatel na hodnotu uzlu
            *value = &tree->content;
            return true;
        }
        // Ak je hladany kluc mensi, pokracujeme do laveho podstromu
        if(key < tree->key)
        {
            tree = tree->left;
        }
        else
        {
            // Ak je hladany kluc vacsi, pokracujeme do praveho podstromu
            tree = tree->right;
        }
    }
    return false;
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
 * Funkci implementujte iterativně bez použití vlastních pomocných funkcí.
 */
void bst_insert(bst_node_t **tree, char key, bst_node_content_t value)
{
    // Kontrola vstupnych parametrov
    if(tree == NULL){
        return;
    }
    // Pokial nie je strom prazdny
    while(*tree != NULL){
        // Ak je kluc v uzle rovny hladanemu klucu,
        // nahrad hodnotu uzlu hodnotou value
        if((*tree)->key == key){
            (*tree)->content = value;
            return;
        }
        // Ak je hladany kluc mensi nez kluc v uzle,
        if(key < (*tree)->key){
            // Posun sa do laveho podstromu
            tree = &(*tree)->left;
        } else {
            // Inak posun sa do praveho podstromu
            tree = &(*tree)->right;
        }
    }
    // Ak je strom prazdny, vytvori novy uzel s danym klicem
    if((*tree = malloc(sizeof(bst_node_t))) == NULL) {
        // Chyba pri alokacii
        return;
    }
    (*tree)->key = key;
    (*tree)->left = NULL;
    (*tree)->right = NULL;
    (*tree)->content = value;
}

/*
 * Pomocná funkce která nahradí uzel nejpravějším potomkem.
 *
 * Klíč a hodnota uzlu target budou nahrazené klíčem a hodnotou nejpravějšího
 * uzlu podstromu tree. Nejpravější potomek bude odstraněný. Funkce korektně
 * uvolní všechny alokované zdroje odstraněného uzlu.
 *
 * Funkce předpokládá, že hodnota tree není NULL.
 *
 * Tato pomocná funkce bude využita při implementaci funkce bst_delete.
 *
 * Funkci implementujte iterativně bez použití vlastních pomocných funkcí.
 */
void bst_replace_by_rightmost(bst_node_t *target, bst_node_t **tree)
{
    // Kontrola vstupnych parametrov
    if(*tree == NULL || target == NULL){
        return;
    }
    // Pokial je pravy potomok neprazdny
    while((*tree)->right != NULL){
        // Posun sa do praveho potomka
        tree = &(*tree)->right;
    }
    // Nahrad kluc a hodnotu uzlu target klucem a hodnotou najpravejsieho uzlu
    target->key = (*tree)->key;
    target->content = (*tree)->content;  // Ak je 'content' správny typ hodnoty v uzle
    bst_node_t *tmp = *tree;
    *tree = (*tree)->left;
    free(tmp);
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
 * Funkci implementujte iterativně pomocí bst_replace_by_rightmost a bez
 * použití vlastních pomocných funkcí.
 */
void bst_delete(bst_node_t **tree, char key)
{
    bst_node_t *tmp = *tree;
    bst_node_t *parent = NULL;
    // Hladanie uzlu s danym klucem
    while(tmp != NULL && tmp->key != key){
        parent = tmp;
        if(key < tmp->key){
            tmp = tmp->left;
        }
        else
        {
            tmp = tmp->right;
        }
    }
    // Ak uzel neexistuje, funkce nic nerobi
    if(tmp == NULL){
        return;
    }
    // Ak je uzel list, tak ho odstran
    if(tmp->left == NULL && tmp->right == NULL){
        if(parent == NULL){
            *tree = NULL;
        }
        else if(parent->left == tmp){
            parent->left = NULL;
        }
        else
        {
            parent->right = NULL;
        }
        free(tmp);
    }
        // Ak ma uzel jeden podstrom, zdedi ho rodic odstraneneho uzlu
    else if(tmp->left == NULL){
        if(parent == NULL){
            *tree = tmp->right;
        }
        else if(parent->left == tmp){
            parent->left = tmp->right;
        }
        else
        {
            parent->right = tmp->right;
        }
        free(tmp);
    }
        // Ak ma uzel jeden podstrom, zdedi ho rodic odstraneneho uzlu
    else if(tmp->right == NULL){
        if(parent == NULL){
            *tree = tmp->left;
        }
        else if(parent->left == tmp){
            parent->left = tmp->left;
        }
        else
        {
            parent->right = tmp->left;
        }
        // Uvolni pamet
        free(tmp);
    }
    else
    {
        // Ak ma uzel oba podstromy,
        // nahrad ho najpravejsim uzlom laveho podstromu
        bst_replace_by_rightmost(tmp, &tmp->left);
    }
}

/*
 * Zrušení celého stromu.
 *
 * Po zrušení se celý strom bude nacházet ve stejném stavu jako po
 * inicializaci. Funkce korektně uvolní všechny alokované zdroje rušených
 * uzlů.
 *
 * Funkci implementujte iterativně s pomocí zásobníku a bez použití
 * vlastních pomocných funkcí.
 */
void bst_dispose(bst_node_t **tree)
{
    // Kontrola vstupnych parametrov
    if(*tree == NULL){
        return;
    }
    // Inicializacia zasobniku a vlozenie korena stromu
    stack_bst_t stack;
    stack_bst_init(&stack);
    stack_bst_push(&stack, *tree);
    // Uvolnovanie pamati pomocou zasobniku
    while(!stack_bst_empty(&stack)){
        bst_node_t *tmp = stack_bst_top(&stack);
        stack_bst_pop(&stack);

        if(tmp->left != NULL){
            stack_bst_push(&stack, tmp->left);
        }
        if(tmp->right != NULL){
            stack_bst_push(&stack, tmp->right);
        }
        free(tmp);
    }
    // Nastav ukazatel na koren stromu na NULL
    *tree = NULL;
}

/*
 * Pomocná funkce pro iterativní preorder.
 *
 * Prochází po levé větvi k nejlevějšímu uzlu podstromu.
 * Nad zpracovanými uzly zavolá bst_add_node_to_items a uloží je do zásobníku uzlů.
 *
 * Funkci implementujte iterativně s pomocí zásobníku a bez použití
 * vlastních pomocných funkcí.
 */
void bst_leftmost_preorder(bst_node_t *tree, stack_bst_t *to_visit, bst_items_t *items)
{
    // Postupuje po lavej vetvi k najlavejsiemu uzlu podstromu
    while(tree != NULL){
        stack_bst_push(to_visit, tree);
        bst_add_node_to_items(tree, items);
        tree = tree->left;
    }
}

/*
 * Preorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte iterativně pomocí funkce bst_leftmost_preorder a
 * zásobníku uzlů a bez použití vlastních pomocných funkcí.
 */
void bst_preorder(bst_node_t *tree, bst_items_t *items)
{
    stack_bst_t stack;
    stack_bst_init(&stack);
    // Zavola sa pomocna funkcia
    bst_leftmost_preorder(tree, &stack, items);
    // Pokracuje v pruchodu pravymi podstromy
    while(!stack_bst_empty(&stack)){
        tree = stack_bst_top(&stack);
        stack_bst_pop(&stack);
        bst_leftmost_preorder(tree->right, &stack, items);
    }
}

/*
 * Pomocná funkce pro iterativní inorder.
 *
 * Prochází po levé větvi k nejlevějšímu uzlu podstromu a ukládá uzly do
 * zásobníku uzlů.
 *
 * Funkci implementujte iterativně s pomocí zásobníku a bez použití
 * vlastních pomocných funkcí.
 */
void bst_leftmost_inorder(bst_node_t *tree, stack_bst_t *to_visit)
{
    // Postupuje po lavej vetvi k najlavejsiemu uzlu podstromu
    while(tree != NULL){
        stack_bst_push(to_visit, tree);
        tree = tree->left;
    }
}

/*
 * Inorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte iterativně pomocí funkce bst_leftmost_inorder a
 * zásobníku uzlů a bez použití vlastních pomocných funkcí.
 */
void bst_inorder(bst_node_t *tree, bst_items_t *items)
{
    stack_bst_t stack;
    stack_bst_init(&stack);
    // Zavola sa pomocna funkcia
    bst_leftmost_inorder(tree, &stack);
    // Pokracuje v pruchodu pravymi podstromy
    while(!stack_bst_empty(&stack)){
        tree = stack_bst_top(&stack);
        stack_bst_pop(&stack);
        bst_add_node_to_items(tree, items);
        bst_leftmost_inorder(tree->right, &stack);
    }
}

/*
 * Pomocná funkce pro iterativní postorder.
 *
 * Prochází po levé větvi k nejlevějšímu uzlu podstromu a ukládá uzly do
 * zásobníku uzlů. Do zásobníku bool hodnot ukládá informaci, že uzel
 * byl navštíven poprvé.
 *
 * Funkci implementujte iterativně pomocí zásobníku uzlů a bool hodnot a bez použití
 * vlastních pomocných funkcí.
 */
void bst_leftmost_postorder(bst_node_t *tree, stack_bst_t *to_visit,
                            stack_bool_t *first_visit)
{
    // Dokial nie je strom prazdny
    while(tree != NULL){
        // Postupuje po lavej vetvi k najlavejsiemu uzlu podstromu
        stack_bst_push(to_visit, tree);
        stack_bool_push(first_visit, true);
        tree = tree->left;
    }
}

/*
 * Postorder průchod stromem.
 *
 * Pro aktuálně zpracovávaný uzel zavolejte funkci bst_add_node_to_items.
 *
 * Funkci implementujte iterativně pomocí funkce bst_leftmost_postorder a
 * zásobníku uzlů a bool hodnot a bez použití vlastních pomocných funkcí.
 */
void bst_postorder(bst_node_t *tree, bst_items_t *items)
{
    bool fromLeft;
    stack_bst_t stackBst;
    stack_bool_t stackBool;

    stack_bst_init(&stackBst);
    stack_bool_init(&stackBool);

    // Zavola sa pomocna funkcia
    bst_leftmost_postorder(tree, &stackBst, &stackBool);

    while(!stack_bst_empty(&stackBst)){
        tree = stack_bst_top(&stackBst);
        stack_bst_pop(&stackBst);

        fromLeft = stack_bool_top(&stackBool);
        stack_bool_pop(&stackBool);

        if(fromLeft){
            // Ak je uzel navstiveny prvykrat, vloz ho spat na zasobnik
            stack_bst_push(&stackBst, tree);
            stack_bool_push(&stackBool, false);
            bst_leftmost_postorder(tree->right, &stackBst, &stackBool);
        } else {
            // Ak je uzel navstiveny druhykrat, vloz ho do items
            bst_add_node_to_items(tree, items);
        }
    }
}
