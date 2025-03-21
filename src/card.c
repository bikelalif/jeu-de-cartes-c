#include "../include/card.h"
#include <stdlib.h>
#include <stdio.h>

struct card {
    int id;
    int value;
};

// Liste chaînée pour stocker les cartes
typedef struct card_node {
    card carte;
    struct card_node* next;
} card_node;

static card_node* card_list = NULL;
// /!\ Le sujet n'importe pas la valeur initiale de l'id,
// je fixe alors le compteur à 1 //
static int next_card_id = 1;

// Création d'une nouvelle carte
card create_card() {
    card_node* new = malloc(sizeof(card_node));
    if (!new) {
        return NULL;
    }

    new->carte = malloc(sizeof(struct card));
    if (!(new->carte)){
        free(new);
        return NULL;
    }

    new->carte->id = next_card_id++;
    new->carte->value = 0;  // On fixe la valeur initiale de la carte
    new->next = card_list;
    card_list = new;

    return new->carte;
}

// Libération de la mémoire allouée pour une carte
void free_card(card c) {
    if (c == NULL) {
        return;
    }

    card_node* prev = NULL;
    card_node* current = card_list;

    while (current != NULL) {
        if (current->carte->id == c->id) {
            card_node* temp = current;
            if (prev == NULL) {
                card_list = current->next;
            } else {
                prev->next = current->next;
            }
            current = current->next;  // Avance avant la libération
            free(temp->carte);         // Libérer la carte
            free(temp);                // Libérer le noeud de la liste
            return;                    // Sortir immédiatement après avoir libéré la carte
        } else {
            prev = current;
            current = current->next;
        }
    }
}


// Obtenir l'identifiant de la carte
int get_card_id(card c) {
if (!c) {
    return -1; //c=NULL
}

return c->id;
}

// Obtenir une carte par son identifiant
card get_card_by_id(int card_id) {
card_node* temp = card_list;

while (temp != NULL) {
    if (temp->carte->id == card_id) {
        return temp->carte;
    }
    temp = temp->next;
}

//à ce stade l'id "card_id" est associé à aucune carte
return NULL;
}

//obtenir la valeur de la carte
int get_value(card c){
if (!c) {
    return -1; //c=NULL
}

return c->value;
}

//fixer la valeur d'une carte
void set_value(card c, int value){
if(c==NULL){
    return;
}
c->value=value;
}
//
