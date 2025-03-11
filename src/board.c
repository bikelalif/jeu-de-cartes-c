#include "../include/board.h"
#include "../include/card.h"
#include "../include/player.h"
#include <stdlib.h>
#include <stdio.h>

struct board{
    player** teams;     
    int num_teams;
    int* team_sizes;     
    int* team_scores;
    card* out_of_game_cards;
    int num_out_of_game_cards;
};

board create_board(){
    board b =  malloc(sizeof(struct board));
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
    free(b->team_scores);
    free(b->out_of_game_cards);
    free(b);
}

void add_team(board b){
    int num_teams = b->num_teams + 1;
    int id = num_teams - 1;
    //augmente le nombre d'équipe de 1
    b->num_teams = num_teams;
    //ajoute une équipe vide à la liste d'équipe
    b->teams = realloc(b->teams, num_teams * sizeof(player*));
    b->teams[id] = NULL;
    //ajoute le score de 0 à l'équipe correspondante 
    b->team_scores = realloc(b->team_scores, num_teams * sizeof(int));
    b->team_scores[id] = 0;
    //Fixe à 0 la taille de l'équipe
    b->team_sizes = realloc(b->team_sizes, num_teams * sizeof(int));
    b->team_sizes[id] = 0;
}

int get_number_of_teams(board b){
    return b->num_teams;
}

void add_player_to_team(board b, int team_id, player p){
    int size = b->team_sizes[team_id] + 1;
    b->team_sizes[team_id] = size;
    b->teams[team_id] = realloc(b->teams[team_id], size * sizeof(player));
    b->teams[team_id][size - 1] = p;
}

int get_number_of_players_in_team(board b, int team_id){
    return b->team_sizes[team_id];
}

player get_player(board b, int team_id, int player_index){
    return b->teams[team_id][player_index];
}

int get_score_of_team(board b, int team_id){
    return b->team_scores[team_id];
}

void set_score_of_team(board b, int team_id, int score){
    b->team_scores[team_id] = score;
}

void add_out_of_game_card(board b, card c){
    int size = b->num_out_of_game_cards + 1;
    b->num_out_of_game_cards = size;
    b->out_of_game_cards = realloc(b->out_of_game_cards, size * sizeof(card));
    b->out_of_game_cards[size-1] = c;
}

int get_number_of_out_of_game_cards(board b){
    return b->num_out_of_game_cards;
}

card get_out_of_game_card(board b, int card_index){
    return b->out_of_game_cards[card_index];
}


void remove_out_of_game_card(board b, card c) {
    int new_size = b->num_out_of_game_cards - 1;
    card* new_list = malloc(new_size * sizeof(card));

    int i, j = 0;
    for (i = 0; i < b->num_out_of_game_cards; i++) {
        if (b->out_of_game_cards[i] != c) {
            new_list[j++] = b->out_of_game_cards[i];
        }
    }

    free(b->out_of_game_cards);
    b->out_of_game_cards = new_list;
    b->num_out_of_game_cards = new_size;
}
