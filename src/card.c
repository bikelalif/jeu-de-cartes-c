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
                fprintf(stderr,"Erreur d'allocation");
                return NULL;
            }

            new->carte = malloc(sizeof(struct card));
            if (!(new->carte)){
                free(new);
                fprintf(stderr,"Erreur d'allocation\n");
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

        if (!c) {
            fprintf(stderr, "Erreur: tentative de libération d'une carte NULL.\n");
            return ;
        }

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
                return NULL;  // Terminer la fonction après avoir supprimé la carte (Comme l'id est unique)
            }
            prev = current;
            current = current->next;
        }
        
    }


    // Obtenir l'identifiant de la carte
    int get_card_id(card c) {
        if (!c) {
            fprintf(stderr, "Erreur: tentative d'accès à l'ID d'une carte NULL.\n");
            return -1;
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

        //à ce stade la carte est non trouvée
        fprintf(stderr,"la carte d'id %i n'existe pas",card_id);
        return NULL;
    }

    //obtenir la valeur de la carte
    int get_value(card c){
        if (!c) {
            fprintf(stderr, "Erreur: tentative d'accès à la valeur d'une carte NULL.\n");
            return -1;
        }
    
        return c->value;
    }

    //fixer la valeur d'une carte
    void set_value(card c, int value){
        if(c==NULL){
            fprintf(stderr,"Erreur: tentative de modification d'une carte NULL.\n");
            return;
        }
        c->value=value;
    }

