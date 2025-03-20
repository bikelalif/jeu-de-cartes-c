#include "../include/player.h"
#include <stdio.h>
#include <stdlib.h> 
#include "../include/card.h"

// Implémentation de liste chaînée pour les cartes et les joueurs
typedef struct listecarte {
    card carte;
    int index;
    struct listecarte* next;
} listecarte;

// Liste des joueurs
typedef struct listejoueur {
    player joueur;
    struct listejoueur* next;
} listejoueur;


// Fonction pour libérer une liste de cartes
void free_card_list(listecarte* head) {
    while (head != NULL) {
        listecarte* temp = head;
        head = head->next;
        free_card(temp->carte);
        free(temp);
    }
}

// Compteur d'ID unique
static int next_player_id = 1;

// Initialisation de la liste des joueurs
listejoueur* liste_joueurs = NULL;



// Structure du joueur
struct player {
    int id;
    listecarte* hand_cards;  // Liste chaînée des cartes en main
    listecarte* table_cards; // Liste chaînée des cartes posées sur la table
    int pari; // 0 pour win, 1 pour loose et -1 si l'ardoise est vide
};


// Fonction pour créer un joueur
player create_player() {
    player new = malloc(sizeof(struct player));
    if (!new) {
        return NULL; //Erreur d'allocation
    }

    listejoueur* node = malloc(sizeof(listejoueur));
    if(!node){
        free(new);
        return NULL;
    }

    //initialisation du player
    new->id = next_player_id++;
    new->hand_cards = NULL;
    new->table_cards = NULL;
    new->pari = -1; //aucun pari

    // Ajout du player à la liste des joueurs
    node->joueur = new;
    node->next = liste_joueurs;
    liste_joueurs = node;

    return new;
}

// Fonction pour libérer la mémoire d'un joueur
void free_player(player p) {
    if (!p) return; // Si p est vide

    // Libérer les cartes avant le joueur pour éviter les fuites de mémoires
    free_card_list(p->hand_cards);
    free_card_list(p->table_cards);
    
    // Supprimer le joueur de la liste chaînée
    listejoueur* curr = liste_joueurs;
    listejoueur* prev = NULL;
    while (curr != NULL) {
        if (curr->joueur->id == p->id) {
            listejoueur* temp = curr;
            if (prev == NULL) {
                liste_joueurs = curr->next; // Le joueur est en tête de liste
            } else {
                prev->next = curr->next; // Relier le précédent au suivant
            }
            curr = curr->next; // Passer au suivant
            free(temp); // Libérer le nœud de la liste des joueurs
        } else {
            prev = curr; // Si ce n'est pas le joueur à supprimer, continuer la liste
            curr = curr->next; // Passer au suivant
        }
    }

    // Libérer la mémoire du joueur
    free(p);
}



// Fonction qui renvoie l'ID d'un joueur
int get_player_id(player p) {
    return p->id;
}

// Fonction qui renvoie le joueur associé à un ID donné
player get_player_by_id(int id) {
    listejoueur* temp = liste_joueurs;
    while (temp != NULL) {
        if(temp->joueur->id==id){
            return (player) temp->joueur;
        }
        temp = temp->next;
    }
    return NULL; // Aucun joueur trouvé
}

// Fonction pour ajouter une carte à la main d'un joueur
void add_card_to_hand(player p, card c) {
    if(!c || !p){
        return; //carte ou player null
    }
    // Création d'un nouveau noeud pour la carte
    listecarte* node = malloc(sizeof(listecarte));
    if (!node) {
        exit(-1); //Echec allocation
    }
    
    // Initialisation de l'index
    int index = 0;
    listecarte* temp = p->hand_cards;

    if (!temp) {
        // Si la main est vide
        node->index = 0;
        p->hand_cards=node;
    } else {
        while (temp->next) {
            temp = temp->next;
            index++;
        }
        node->index = index + 1;
        temp->next=node;
    }

    // Assignation de la carte et mise à jour des liens
    node->carte = c;
    node->next=NULL; //dernière carte.
}

// Fonction qui permet d'obtenir la taille de la main d'un joueur
int get_size_of_hand(player p){
    listecarte* temp = p->hand_cards;
    int taille = 0;
    while (temp != NULL) {
        taille += 1;
        temp = temp->next;
    }
    return taille;
}

// Fonction qui permet d'obtenir la carte d'index card_index
card get_card_in_hand(player p, int card_index){
    listecarte* temp = p->hand_cards;
    while (temp != NULL) {
        if (temp->index == card_index) {
            return temp->carte;
        }
        temp = temp->next;
    }
    return NULL; // Retourne NULL si la carte n'existe pas dans la main du joueur
}

void remove_card_from_hand(player p, card c) {
    listecarte* prev = NULL;
    listecarte* curr = p->hand_cards;
    
    while (curr != NULL) {
        if (curr->carte == c) {
            if (prev == NULL) {
                p->hand_cards = curr->next; // La carte est au début de la liste
            } else {
                prev->next = curr->next; // Liens de la carte précédente
            }
            break;
        }
    
        prev = curr;
        curr = curr->next;
    }
    
    // Réindexation des cartes restantes
    int index = 0;
    listecarte* temp = p->hand_cards;
    while (temp != NULL) {
        temp->index = index++;
        temp = temp->next;
    }
}

//Fonction qui ajoute une carte aux cartes jouées d'un joueur
// /!\ cette fonction change seulement la liste des cartes jouées pas la main /!\ // 
void play_card(player p, card c) {
    // Création du nouveau noeud pour la carte
    listecarte* new = malloc(sizeof(listecarte));
    new->carte = c;

    // Calcul de l'index
    int index = 0;
    listecarte* tempinx = p->table_cards;
    while (tempinx != NULL) {
        index++;
        tempinx = tempinx->next;
    }
    new->index = index;
    new->next = NULL;

    // Si la liste est vide, on insère directement le nouveau noeud
    if (p->table_cards == NULL) {
        p->table_cards = new;
    } else {
        // Sinon, on parcourt la liste jusqu'à la fin et on ajoute le noeud
        listecarte* temp = p->table_cards;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new;
    }
}


// Fonction qui retourne le nombre de carte jouées
int get_number_of_played_cards(player p){
    int count=0;
    listecarte* temp= p->table_cards;
    while(temp!=NULL){
        count++;
        temp=temp->next;
    }
    return count;
}

// Fonction qui retourne la carte d'index card_index
// jouée par un player p
card get_played_card(player p, int card_index){
    listecarte* temp=p->table_cards;
    while(temp!=NULL){
        if(temp->index==card_index){
            return temp->carte;
        }
        temp=temp->next;
    }
    //à ce stade la carte n'est pas trouvée    
    return NULL;
}

// Fonction qui retire une carte c des cartes jouées par le player p
void remove_played_card(player p, card c){
    listecarte* prev=NULL;
    listecarte* curr=p->table_cards;
    while (curr != NULL) {
        if (curr->carte == c) {
            listecarte* temp = curr; 
            if (prev == NULL) {
                p->table_cards = curr->next;
            } else {
                prev->next = curr->next;
            }
            curr = curr->next; 
            free(temp);
        } else {
            prev = curr;
            curr = curr->next;
        }
    }
}
// Fonction qui retourne le pari d'un joueur
int get_slate(player p){
    return p->pari;
}

// Fonction qui permet de fixer le pari d'un joueur
void set_slate(player p, int pari){
    //si le pari est différent de 0 ou 1: erreur
    if(pari!=0 && pari!=1){
        return;
    }
    p->pari=pari;
}
//