#include "../include/board.h"
#include "../include/card.h"
#include "../include/player.h"
#include <stdlib.h>
#include <stdio.h>

struct board{
    player** teams;     // Tableau des équipes (chaque équipe est un tableau de joueurs)
    int num_teams;      // Nombre d'équipes
    int* team_sizes;    // Liste contenant la taille de chaque équipe
    int* team_scores;   // Liste contenant le score de chaque équipe
    card* out_of_game_cards; // Liste des cartes mises de côtés
    int num_out_of_game_cards; // Nombre de cartes mises de côtés
};

// Fonction de création d'un nouveau plateau de jeu
board create_board(){
    board b =  malloc(sizeof(struct board));
    // Si il y'a une erreur d'allocation mémoire on retourne NULL
    if (b == NULL){
        return NULL;
    }
    b->teams = NULL;
    b->num_teams = 0;
    b->team_sizes = NULL;
    b->team_scores = NULL;
    b->out_of_game_cards = NULL;
    b->num_out_of_game_cards = 0;
    return b;
}


void free_board(board b){
    if (b==NULL){
        return;
    }
    free(b->team_scores); // Libère la liste des scores
    free(b->out_of_game_cards); // Libère la liste des cartes mises de côtés
    free(b); // Libère le plateau
}


void add_team(board b){
    // Augmente le nombre d'équipe de 1
    int num_teams = b->num_teams + 1;
    int id = num_teams - 1;
    b->num_teams = num_teams; 
    
    // AJoute une nouvelle équipe vide
    b->teams = realloc(b->teams, num_teams * sizeof(player*));
    b->teams[id] = NULL;
    // Ajout du score initial de l'équipe à 0
    b->team_scores = realloc(b->team_scores, num_teams * sizeof(int));
    b->team_scores[id] = 0;
    
    // Initialisation de la taille de l'équipe à 0
    b->team_sizes = realloc(b->team_sizes, num_teams * sizeof(int));
    b->team_sizes[id] = 0;
}


int get_number_of_teams(board b){
    return b->num_teams; // Retourne le nombre total d'équipes sur le plateau
}


void add_player_to_team(board b, int team_id, player p){
    int size = b->team_sizes[team_id] + 1;
    b->team_sizes[team_id] = size; // Augmente la taille de l'équipe
    
    // Réallocation pour stocker un nouveau joueur vide dans l'équipe
    b->teams[team_id] = realloc(b->teams[team_id], size * sizeof(player));
    b->teams[team_id][size - 1] = p; // Ajoute le joueur p à l'équipe team_id
}


int get_number_of_players_in_team(board b, int team_id){
    return b->team_sizes[team_id]; // Retourne le nombre de joueurs dans l'équipe team_id
}


player get_player(board b, int team_id, int player_index){
    return b->teams[team_id][player_index]; // Retourne le joueur player_index de l'équipe team_id
}


int get_score_of_team(board b, int team_id){
    return b->team_scores[team_id]; // Retourne le score de l'équipe team_id
}


void set_score_of_team(board b, int team_id, int score){
    b->team_scores[team_id] = score; // Met à jour le score de l'équipe team_id
}


void add_out_of_game_card(board b, card c){
    int size = b->num_out_of_game_cards + 1;
    b->num_out_of_game_cards = size; // Augmente le nombre de cartes mises de côté
    
    // Réallocation pour inclure la nouvelle carte
    b->out_of_game_cards = realloc(b->out_of_game_cards, size * sizeof(card));
    b->out_of_game_cards[size-1] = c; // Ajoute la carte c à la pile des cartes mises de côté
}


int get_number_of_out_of_game_cards(board b){
    return b->num_out_of_game_cards; // Retourne le nombre de cartes mises de côté
}


card get_out_of_game_card(board b, int card_index){
    return b->out_of_game_cards[card_index]; // Retourne la carte card_index des cartes mises de côté
}


void remove_out_of_game_card(board b, card c) {
    int new_size = b->num_out_of_game_cards - 1;
    card* new_list = malloc(new_size * sizeof(card));

    int i, j = 0;
    for (i = 0; i < b->num_out_of_game_cards; i++) {
        if (b->out_of_game_cards[i] != c) {
            new_list[j++] = b->out_of_game_cards[i]; // Copie les cartes sauf celle à supprimer
        }
    }

    free(b->out_of_game_cards); // Libère l'ancienne liste
    b->out_of_game_cards = new_list; // Remplace par la nouvelle liste
    b->num_out_of_game_cards = new_size; // Met à jour la taille
}

void board_apply_thuy_vo_effect(board b, card target_card) {
    if (target_card == NULL) {
        return;
    }
    if (b == NULL) { 
        return;
    }

    printf("Application de l'effet Thuy Vo sur la carte ID %d...\n", get_card_id(target_card));

    set_value(target_card, 1);
    printf("Carte ID %d : valeur mise à 1.\n", get_card_id(target_card));

    if (get_special_card_type(target_card) != CARTE_NORMALE) { 
        printf("Carte ID %d était de type spécial %d. Elle devient une carte normale.\n", get_card_id(target_card), get_special_card_type(target_card));
        card_set_special_type(target_card, CARTE_NORMALE);
    } else {
        printf("Carte ID %d était déjà une carte normale.\n", get_card_id(target_card));
    }
    
    //  TODO
    // La partie "rouge" de l'effet ("devient un 1 rouge") sera gérée
    // lorsque les couleurs des cartes seront implémentées (Tâche E.2).
    //card_set_color(target_card, COULEUR_ROUGE);

    printf("Effet Thuy Vo appliqué avec succès à la carte ID %d.\n", get_card_id(target_card));
}