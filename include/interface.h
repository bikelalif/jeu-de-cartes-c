#ifndef __INTERFACE_H
#define __INTERFACE_H

#include "board.h"
#include "player.h"
#include "card.h"
#include "constantes.h" // Pour gérer les couleurs si besoin

/**
 * @brief Displays all information about the game board.
 * This function will print details about the game board, including teams, 
 * scores, players' hands, bets, and any other relevant game data.
 * @param b A valid board object representing the current game state.
 */
void display_board(board b, int jetons[4]);

/**
 * @brief Asks the player for their bet.
 * This function prompts the player to input their bet. The bet is encoded 
 * as an integer and returned by the function.
 * @param p A valid player object representing the player making the bet.
 * @return An integer representing the player's bet.
 */
int ask_gamble(player p, int jetons[4]);

/**
 * @brief Asks the player how many cards they wish to play.
 * This function prompts the player to input how many cards they wish to 
 * play in the current round. The number is returned as an integer.
 * @param p A valid player object representing the player.
 * @return The number of cards the player wishes to play.
 */
int ask_number_of_played_cards(player p);

/**
 * @brief Asks the player which card they wish to play.
 * This function prompts the player to choose a card from their hand. The 
 * chosen card is then returned.
 * @param p A valid player object representing the player.
 * @return The card selected by the player to be played.
 */
card ask_card(player p);

/**
 * @brief Displays an end-of-game message with relevant information.
 * This function will display a message indicating that the game has ended, 
 * including any relevant details such as scores, winners, and final remarks.
 * @param b A valid board object representing the final game state.
 */
void display_end_game(board b);

/**
 * @brief Displays a custom message.
 * This function prints a message to the console. The message is passed as 
 * a string argument to be displayed.
 * @param message A string containing the message to be displayed.
 */
void display_message(char* message);

/**
 * @brief Demande au joueur l'ID de la carte qu'il souhaite cibler pour un effet.
 * Utilisé par exemple pour l'effet de la carte Thuy Vo.
 * Le message d'invite sera générique.
 * @param p Le joueur qui fait le choix.
 * @return L'ID de la carte entrée par le joueur, ou une valeur négative/spécifique en cas d'annulation ou d'erreur de saisie.
 */
int interface_ask_target_card_id(player p);

/**
 * @brief Affiche les informations d'une carte (valeur, type spécial) avec sa couleur.
 * Cette fonction gère l'affichage couleur de la carte selon son champ color.
 * @param c La carte à afficher.
 */
void display_card(card c);

#endif
