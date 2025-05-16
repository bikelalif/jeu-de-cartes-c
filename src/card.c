#include "../include/card.h"
#include <stdlib.h>
#include <stdio.h>

struct card {
    int id;
    int value;
    TypeCarteSpeciale special_type;
    CouleurCarte color; // ✅ Nouveau champ pour la couleur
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
card create_card(TypeCarteSpeciale card_type) {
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
    new->carte->special_type = card_type;
    new->carte->value = 0;  // On fixe la valeur initiale de la carte
    new->carte->color = COULEUR_INCONNUE; // ✅ Initialisation de la couleur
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
        return -1; // c=NULL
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

    // À ce stade l'id "card_id" est associé à aucune carte
    return NULL;
}

// Obtenir la valeur de la carte
int get_value(card c) {
    if (!c) {
        return -1; // c=NULL
    }
    return c->value;
}

// Fixer la valeur d'une carte
void set_value(card c, int value) {
    if (c == NULL) {
        return;
    }
    c->value = value; // TODO peut bloquer
}

// Vérifie si une carte est spéciale
int is_special_card(card c) {
    if (!c) {
        return 0; // carte null = sans spé
    }
    return c->special_type != CARTE_NORMALE;
}

// Obtenir le type spécial d'une carte
TypeCarteSpeciale get_special_card_type(card c) {
    if (!c) {
        return CARTE_NORMALE; 
    }
    return c->special_type;
}

// Récupérer le nom textuel d'une carte spéciale
const char* get_special_card_name(card c) {
    if (!c) {
        return "Carte Inconnue (NULL)";
    }

    switch (c->special_type) {
        case CARTE_NORMALE:
            return "Carte Normale";
        case THUY_VO:
            return "Thuy Vo";
        default:
            return "Type Spécial Non Géré"; 
    }
}

// Modifier le type spécial d'une carte
void card_set_special_type(card c, TypeCarteSpeciale new_type) {
    if (c == NULL) {
        return;
    }
    c->special_type = new_type;
}

/**
 * @brief Récupère la couleur d'une carte.
 * @param c La carte concernée.
 * @return La couleur de la carte. Retourne COULEUR_INCONNUE si la carte est NULL.
 */
CouleurCarte get_color(card c) {
    if (!c) {
        return COULEUR_INCONNUE;
    }
    return c->color;
}

/**
 * @brief Définit la couleur d'une carte.
 * @param c La carte à modifier.
 * @param color La nouvelle couleur à attribuer.
 */
void set_color(card c, CouleurCarte color) {
    if (!c) {
        return;
    }
    c->color = color;
}