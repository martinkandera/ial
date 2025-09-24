/*
 *  Předmět: Algoritmy (IAL) - FIT VUT v Brně
 *  Rozšíření pro příklad c206.c (Dvousměrně vázaný lineární seznam)
 *  Vytvořil: Daniel Dolejška, září 2024
 */

#include "c206-ext.h"

bool error_flag;
bool solved;

/**
 * Tato metoda simuluje příjem síťových paketů s určenou úrovní priority.
 * Přijaté pakety jsou zařazeny do odpovídajících front dle jejich priorit.
 * "Fronty" jsou v tomto cvičení reprezentovány dvousměrně vázanými seznamy
 * - ty totiž umožňují snazší úpravy pro již zařazené položky.
 * 
 * Parametr `packetLists` obsahuje jednotlivé seznamy paketů (`QosPacketListPtr`).
 * Pokud fronta s odpovídající prioritou neexistuje, tato metoda ji alokuje
 * a inicializuje. Za jejich korektní uvolnení odpovídá volající.
 * 
 * V případě, že by po zařazení paketu do seznamu počet prvků v cílovém seznamu
 * překročil stanovený MAX_PACKET_COUNT, dojde nejdříve k promazání položek seznamu.
 * V takovémto případě bude každá druhá položka ze seznamu zahozena nehledě
 * na její vlastní prioritu ovšem v pořadí přijetí.
 * 
 * @param packetLists Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param packet Ukazatel na strukturu přijatého paketu
 */

void DLL_RemoveElement(DLList *list, DLLElementPtr element){
    // Ak je zoznam alebo prvok null, ukoncime funkciu
    if(!list || !element) return;

    // Ak je prvok na konci zoznamu, odstranime posledny prvok
    else if(element == list->lastElement){
        DLL_DeleteLast(list);
    }

    // Ak je prvok na zaciatku zoznamu, odstranime prvy prvok
    if(element == list->firstElement){
        DLL_DeleteFirst(list);
    }

    // Ak je prvok niekde uprostred, upravime ukazovatele a odstranime ho
    else {
        element->previousElement->nextElement = element->nextElement;
        element->nextElement->previousElement = element->previousElement;
        list->currentLength--;

        free(element);
    }
}

void receive_packet( DLList *packetLists, PacketPtr packet ) {
    QosPacketListPtr targetPacketList = NULL;

    DLLElementPtr currentElement = packetLists->firstElement;

    // Hladame zoznam s rovnakou prioritou ako ma prijaty paket
    while(currentElement != NULL) {
        targetPacketList = (QosPacketListPtr)currentElement->data;

        if(packet->priority == targetPacketList->priority) {
            break; // Nasli sme zoznam s rovnakou prioritou
        }
        currentElement = currentElement->nextElement;
    }

    // Ak zoznam pre danu prioritu neexistuje, vytvorime ho
    if(currentElement == NULL) {
        targetPacketList = (QosPacketListPtr)malloc(sizeof(QosPacketList));
        targetPacketList->list = (DLList *)malloc(sizeof(DLList));
        targetPacketList->priority = packet->priority;

        DLL_Init(targetPacketList->list);  // Inicializujeme novy zoznam
        DLL_InsertLast(packetLists, (long)targetPacketList);  // Pridame novy zoznam do packetLists
    }

    if(targetPacketList == NULL) return;
    // Vlozime prijaty paket na koniec zoznamu podla priority
    DLL_InsertLast(targetPacketList->list, (long)packet);

    // Ak pocet paketov presiahne MAX_PACKET_COUNT, odstranime kazdy druhy prvok
    if(targetPacketList->list->currentLength > MAX_PACKET_COUNT) {
        int counter = 0;

        // Prechadzame zoznam a kazdy druhy prvok odstranime
        for (DLLElementPtr current = targetPacketList->list->firstElement; current != NULL; current = current->nextElement) {
            DLLElementPtr toRemove = current;

            if (counter % 2 != 0) {
                DLL_RemoveElement(targetPacketList->list, toRemove);  // Odstranime kazdy druhy prvok
            }
            counter++;
        }
    }
}

/**
 * Tato metoda simuluje výběr síťových paketů k odeslání. Výběr respektuje
 * relativní priority paketů mezi sebou, kde pakety s nejvyšší prioritou
 * jsou vždy odeslány nejdříve. Odesílání dále respektuje pořadí, ve kterém
 * byly pakety přijaty metodou `receive_packet`.
 * 
 * Odeslané pakety jsou ze zdrojového seznamu při odeslání odstraněny.
 * 
 * Parametr `packetLists` obsahuje ukazatele na jednotlivé seznamy paketů (`QosPacketListPtr`).
 * Parametr `outputPacketList` obsahuje ukazatele na odeslané pakety (`PacketPtr`).
 * 
 * @param packetLists Ukazatel na inicializovanou strukturu dvousměrně vázaného seznamu
 * @param outputPacketList Ukazatel na seznam paketů k odeslání
 * @param maxPacketCount Maximální počet paketů k odeslání
 */
void send_packets( DLList *packetLists, DLList *outputPacketList, int maxPacketCount ) {
    int packetsDispatched = 0;

    // Dynamicke prehladavanie front, hľadame tie s najvyssou prioritou
    for (; packetsDispatched < maxPacketCount;) {
        QosPacketListPtr highestPriorityQueue = NULL;

        // Prehadavanie fronty podla priorit
        for (DLLElementPtr elem = packetLists->firstElement; elem != NULL; elem = elem->nextElement) {
            QosPacketListPtr currentQueue = (QosPacketListPtr)elem->data;

            if (currentQueue->list->firstElement != NULL) {
                if (highestPriorityQueue == NULL || currentQueue->priority > highestPriorityQueue->priority) {
                    highestPriorityQueue = currentQueue;
                }
            }
        }

        if (highestPriorityQueue == NULL) {
            break;  // Nie su viac baliky na odoslanie
        }

        // Odosielanie balika z fronty s najvyssou prioritou
        DLLElementPtr firstPacket = highestPriorityQueue->list->firstElement;
        if (firstPacket != NULL) {
            PacketPtr packetToDispatch = (PacketPtr)firstPacket->data;

            // Pridanie balika do vystupneho zoznamu
            DLL_InsertLast(outputPacketList, (long)packetToDispatch);

            // Odstranenie prvého balika z fronty
            DLL_DeleteFirst(highestPriorityQueue->list);

            packetsDispatched++;
        }
    }
}
