#ifndef __BOARD_H
#define __BOARD_H

#include "player.h"
#include "card.h"

typedef struct board board;

/*@requires nothing
   assigns nothing
   ensures returns an empty board.
   */
board create_board();

/*@requires nothing
   assigns b
   ensures free the board b.
   */
void free_board(board b);

/*@requires nothing
   assigns b
   ensures add a team in b.
   */
void add_team(board *b);

/*@requires nothing
   assigns b
   ensures free the board b.
   */
void free_board(board *b);

/*@requires nothing
   assigns nothing
   ensures returns the number of teams.
   */
int get_number_of_teams(board b);

/*@requires nothing
   assigns b
   ensures adds the player p in the team team_id.
   */
void add_player_to_team(board *b, int team_id, player p);

/*@requires nothing
   assigns b
   ensures adds the player p in the team team_id.
   */
void add_player_to_team(board *b, int team_id, player p);

/*@requires nothing
   assigns b
   ensures adds the player p in the team team_id.
   */
void add_player_to_team(board *b, int team_id, player p);

/*@requires nothing
   assigns nothing
   ensures returns the number of players in the team team_id.
   */
int get_number_of_players_in_team(board b, int team_id);

/*@requires nothing
   assigns nothing
   ensures returns the player in the team team_id who the index of the player is index_player.
   */
player get_player(board b, int team_id, int index_player);

/*@requires nothing
   assigns nothing
   ensures returns the score of the team team_id.
   */
int get_score_of_team(board b, int team_id);

/*@requires nothing
   assigns b
   ensures sets the score of the team team_id.
   */
void set_score_of_team(board *b, int team_id, int score);

/*@requires nothing
   assigns b
   ensures add the card c to the set of cards set aside.
   */
void add_out_of_game_card(board *b, card c);

/*@requires nothing
   assigns nothing
   ensures returns the number of cards in the set of cards set aside.
   */
int get_number_of_out_of_game_cards(board b, int team_id);

/*@requires nothing
   assigns nothing
   ensures returns the card set aside at the index card_index.
   */
card get_out_of_game_card(board b, int card_index);

/*@requires nothing
   assigns b
   ensures removes the card from the set of cards set aside.
   */
void remove_out_of_game_card(board *b, card c);
#endif
