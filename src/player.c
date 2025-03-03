#include "../include/player.h"
#include "stdio.h"
#include "../include/card.h"

//implémentation de liste chainées pour les cartes
typedef struct listecarte{
    card carte;
    listecarte* next;
} listecarte;

//structure du joueur;
typedef struct player_struct{
    int id;
    listecarte* hand_cards; //liste chainée qui contiens les cartes en main du joueur
    listecarte* table_cards;//liste chainée qui contient les cartes posées sur la table par le joueur
    char* pari;
};

//liste des joueurs
typedef struct listejoueur{
    player joueur;
    listejoueur* next;
} listejoueur;

//Initialisation de la liste de joueur
listejoueur* liste_joueurs= NULL;

//assimilation du player_struct* a player
typedef struct player_struct* player;

//Compteur d'id
static int next_player_id = 1;

//fonction qui permet de crée un joueur
player create_player(){
    player new =malloc(sizeof(struct player_struct));    
    new->id=next_player_id++;
    new->hand_cards=NULL;
    new->table_cards=NULL;
    new->pari="";

    listejoueur* node=malloc(sizeof(listejoueur));
    node->joueur=new;
    node->next=liste_joueurs;
    liste_joueurs=node;

    return new;
}


//Fonction qui libére la mémoire allouée pour un joueur
void free_player(player p){

    listejoueur* curr=liste_joueurs;
    listejoueur* prev=NULL;
    while(curr!=NULL){
        if(curr->joueur==p){
            if(prev==NULL){
                liste_joueurs=curr->next;
            }
            else{
                prev->next=curr->next;
            }
            free(curr);
            free(p);
        }

        return -1;
    }
    free(p);
}

//Fonction qui renvoie l'id d'un joueur
int get_player_id(player p){
    return p->id;
}

//Fonction qui renvoie le joueur associé à un id
player get_player_by_id(int id){
    listejoueur* temp= liste_joueurs;
    while(temp != NULL ){
        if (temp->joueur->id==id){
            return temp->joueur;
        }
        temp=temp->next;
    }
    // à ce stade l'id est associé a aucun joueur.
    exit(-1);
}