#include "../include/card.h"
#include <stdlib.h>
#include <stdio.h>

struct card{
    int id;
    int value;

};

//On stock les carte dans une liste statique
typedef struct card_node{
    card carte;
    card_node* next;
} card_node;

//initialisation de la liste
card_node* card_list= NULL;


//Compteur pour l'id
static int next_card_id = 1;

//On utilise un compteur pour avoir des id unique pour chaque cartes.
card create_card(){
    //création de la carte
    card_node* new=malloc(sizeof(card_node));
    if (!new){
        fprintf(stderr, "Erreur d'allocation mémoire\n");
        exit(1);
    }

    new->carte.id=next_card_id++;
    new->carte.value=0;
    new->next=card_list;
    card_list=new;

    return card_list->carte;
}

void free_card(card c) {
    card_node* prev = NULL;
    card_node* current = card_list;

    while (current != NULL) {
        if (current->carte.id == c.id) {
            if (prev == NULL) {
                card_list = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
        }
        prev = current;
        current = current->next;
    }
    fprintf(stderr, "Carte non trouvée\n");
}