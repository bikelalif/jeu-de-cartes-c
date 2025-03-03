    #include "../include/card.h"
    #include <stdlib.h>
    #include <stdio.h>

    struct card {
        int id;
        int value;
    };

    // Liste chaînée des cartes
    typedef struct card_node {
        card carte;
        struct card_node* next;
    } card_node;

    static card_node* card_list = NULL;
    static int next_card_id = 1;

    // Création d'une nouvelle carte
    card create_card() {
        card_node* new = malloc(sizeof(card_node));
        if (!new) {
            fprintf(stderr, "Erreur d'allocation mémoire\n");
            exit(1);
        }

        new->carte = malloc(sizeof(struct card));;
        if (!(new->carte)) {
            fprintf(stderr, "Erreur d'allocation mémoire\n");
            exit(1);
        }

        new->carte->id = next_card_id++;
        new->carte->value = 0;  // On fixe la valeur initiale de la carte
        new->next = card_list;
        card_list = new;

        return new->carte;
    }

    // Libération de la mémoire allouée pour une carte
    void free_card(card c) {
        card_node* prev = NULL;
        card_node* current = card_list;

        while (current != NULL) {
            if (current->carte->id == c->id) {
                if (prev == NULL) {
                    card_list = current->next; 
                } else {
                    prev->next = current->next;  // Délinkage de la carte
                }
                free(current->carte);
                free(current);  // Libération de la mémoire
                return;  // Terminer la fonction après avoir supprimé la carte (Comme l'id est unique)
            }
            prev = current;
            current = current->next;
        }

        fprintf(stderr, "Carte d'id %d non trouvée\n", c->id);
    }


    // Obtenir l'identifiant de la carte
    int get_card_id(card c) {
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

        //à ce stade la carte est non trouvée
        fprintf(stderr, "La carte d'id %d n'existe pas\n", card_id);
        return NULL;
    }

    //obtenir la valeur de la carte
    int get_value(card c){
        return c->value;
    }

    //fixer la valeur d'une carte
    void set_value(card c, int value){
        if(c==NULL){
            fprintf(stderr,"Erreur: carte invalide\n");
            exit(1);
        }
        c->value=value;
    }

