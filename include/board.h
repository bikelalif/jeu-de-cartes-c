#ifndef __BOARD_H
#define __BOARD_H


#include "player.h"
#include "card.h"

typedef struct board* board;

/**
 * @brief Creates an empty board.
 * @return An empty board.
 */
board create_board();

/**
 * @brief Frees the board.
 * @param b The board to be freed.
 */
void free_board(board b);

/**
 * @brief Adds a team to the board.
 * @param b The board to which the team is added.
 */
void add_team(board b);

/**
 * @brief Gets the number of teams on the board.
 * @param b The board to check.
 * @return The number of teams.
 */
int get_number_of_teams(board b);

/**
 * @brief Adds a player to a team on the board.
 * @param b The board where the player will be added.
 * @param team_id The team ID to which the player will be added.
 * @param p The player to be added.
 */
void add_player_to_team(board b, int team_id, player p);

/**
 * @brief Gets the number of players in a team.
 * @param b The board to check.
 * @param team_id The team ID to check.
 * @return The number of players in the team.
 */
int get_number_of_players_in_team(board b, int team_id);

/**
 * @brief Gets a player from a team by index.
 * @param b The board to check.
 * @param team_id The team ID to check.
 * @param index_player The index of the player.
 * @return The player at the given index.
 */
player get_player(board b, int team_id, int index_player);

/**
 * @brief Gets the score of a team.
 * @param b The board to check.
 * @param team_id The team ID to check.
 * @return The score of the team.
 */
int get_score_of_team(board b, int team_id);

/**
 * @brief Sets the score of a team.
 * @param b The board to update.
 * @param team_id The team ID to update.
 * @param score The new score of the team.
 */
void set_score_of_team(board b, int team_id, int score);

/**
 * @brief Adds a card to the set of cards set aside.
 * @param b The board to update.
 * @param c The card to add.
 */
void add_out_of_game_card(board b, card c);

/**
 * @brief Gets the number of cards set aside.
 * @param b The board to check.
 * @return The number of cards set aside.
 */
int get_number_of_out_of_game_cards(board b);

/**
 * @brief Gets a card from the set aside by index.
 * @param b The board to check.
 * @param card_index The index of the card.
 * @return The card at the given index.
 */
card get_out_of_game_card(board b, int card_index);

/**
 * @brief Removes a card from the set of cards set aside.
 * @param b The board to update.
 * @param c The card to remove.
 */
void remove_out_of_game_card(board b, card c);

/**
 * @brief Applique l'effet de la carte spéciale "Thuy Vo".
 * L'effet est : "Choisissez une carte posée ce tour ci, cette carte devient un 1 rouge. 
 * S'il s'agit d'une carte spéciale, son pouvoir ne s'activera pas."
 * Cette fonction modifie la carte cible pour qu'elle devienne une carte normale de valeur 1.
 * * @param b Le plateau de jeu (peut être nécessaire pour des effets plus complexes, non utilisé ici).
 * @param target_card La carte sur la table qui est ciblée par l'effet de Thuy Vo.
 */
void board_apply_thuy_vo_effect(board b, card target_card);

//TODO: ajouter des effets
#endif
