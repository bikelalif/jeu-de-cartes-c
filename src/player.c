#include "../include/player.h"
#include <stdio.h>
#include <stdlib.h> // Ajout nécessaire pour malloc et free
#include "../include/card.h"

// Implémentation de liste chaînée pour les cartes
typedef struct listecarte {
    card carte;
    int index;
    struct listecarte* next;
} listecarte;

// Fonction pour libérer une liste de cartes
void free_card_list(listecarte* head) {
    while (head != NULL) {
        listecarte* temp = head;
        head = head->next;
        free_card(temp->carte);
        free(temp);
    }
}

// Structure du joueur
typedef struct player_struct {
    int id;
    listecarte* hand_cards;  // Liste chaînée des cartes en main
    listecarte* table_cards; // Liste chaînée des cartes posées sur la table
    char* pari; // Ardoise, NULL si vide
} player_struct;

// Assimilation de `struct player_struct*` à `player`
typedef struct player_struct* player;

// Liste des joueurs
typedef struct listejoueur {
    player joueur;
    struct listejoueur* next;
} listejoueur;

// Initialisation de la liste des joueurs
listejoueur* liste_joueurs = NULL;

// Compteur d'ID unique
static int next_player_id = 1;

// Fonction pour créer un joueur
player create_player() {
    player new = malloc(sizeof(struct player_struct));
    new->id = next_player_id++;
    new->hand_cards = NULL;
    new->table_cards = NULL;
    new->pari = NULL;

    // Ajouter à la liste des joueurs
    listejoueur* node = malloc(sizeof(listejoueur));
    node->joueur = new;
    node->next = liste_joueurs;
    liste_joueurs = node;

    return new;
}

// Fonction pour libérer la mémoire d'un joueur
void free_player(player p) {
    if (!p) return;

    // Supprimer le joueur de la liste chaînée
    listejoueur* curr = liste_joueurs;
    listejoueur* prev = NULL;

    while (curr != NULL) {
        if (curr->joueur == p) {
            if (prev == NULL) {
                liste_joueurs = curr->next;
            } else {
                prev->next = curr->next;
            }
            free_card_list(p->hand_cards);
            free_card_list(p->table_cards);
            if (p->pari) free(p->pari);
            free(p);
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

// Fonction qui renvoie l'ID d'un joueur
int get_player_id(player p) {
    return p ? p->id : -1;
}

// Fonction qui renvoie le joueur associé à un ID donné
player get_player_by_id(int id) {
    listejoueur* temp = liste_joueurs;
    while (temp != NULL) {
        if (temp->joueur->id == id) {
            return temp->joueur;
        }
        temp = temp->next;
    }
    return NULL; // Aucun joueur trouvé
}

// Fonction pour ajouter une carte à la main d'un joueur
void add_card_to_hand(player p, card c) {
    // Création d'un nouveau nœud pour la carte
    listecarte* node = malloc(sizeof(listecarte));
    if (!node) return;  // Assurer que malloc n'a pas échoué

    // Initialisation de l'index
    int index = 0;
    listecarte* temp = p->hand_cards;

    if (!temp) {
        // Si la main est vide
        node->index = 0;
    } else {
            while (temp->next) {
            temp = temp->next;
            index++;
        }
        node->index = index + 1;
    }

    // Assignation de la carte et mise à jour des liens
    node->carte = c;
    node->next = p->hand_cards;
    p->hand_cards = node;  // La nouvelle carte devient la première dans la liste
}

//Fonction qui permet d'obtenir la taille ed la main d'un joueur
int get_size_of_hand(player p){
    listejoueur* temp=p->hand_cards;
    int taille=0;
    while(temp!=NULL){
        taille+=1;
        temp=temp->next;
    }
    return taille;
}

//Fonction qui permet d'obtenir la carte d'index card_index
card get_card_in_hand(player p, int card_index){
    listecarte* temp=p->hand_cards;
    while(temp!=NULL){
        if(temp->index==card_index){
            return temp->carte;
        }
        temp=temp->next;
    }
    exit(-1);
}

void remove_card_from_hand(player p, card c){
    listecarte* prev=NULL;
    listecarte* curr=p->hand_cards;

    if(curr->carte=c){
        if(prev=NULL){
            p->hand_cards=curr->next;
        }
        if(prev!=NULL){
            prev->next=curr->next;
        }
        free(curr);
    }
    //à ce stade la carte est supprimé il suffit de réindexer
    int compteur=0;
    listecarte* temp=p->hand_cards;
    while(temp!=NULL){
        temp->index=compteur;
        compteur++;
        temp=temp->next;
    }

}

//
void play_card(player p, card c){
    listecarte* node=malloc(sizeof(listecarte));
    node->carte=c;
    node->next=p->table_cards;
    p->table_cards=node;

    
} 
