#ifndef _PLAYER_H
#define _PLAYER_H

// Inclusion du fichier card.h.
#include "card.h"

// Définition du type abstrait player.
typedef struct player* player;

/**
 * @param nothing.
 * @details allocates memory for a new player.
 * @return a player initialized without cards in hand, without played cards and with an empty slate.
 */
player create_player(); 

/** 
 * @param a layer previously created with create_player;
 * @details frees all memory allocated for the player;
 * @return the player is no longer usable after this call.
 */
void free_player(player); 

/** 
 * @param a valid player;
 * @details nothing;
 * @return the identifier associated with the player.
 */
int get_player_id(player); 

/** 
 * @param a valid integer identifier;
 * @details nothing;
 * @return the player associated with the given identifier.
 */
player get_player_by_id(int);

/** 
 * @param a valid player and a valid card;
 * @details adds the card to the player's hand;
 * @return the card is inserted at the end of the hand.
 */
void add_card_to_hand(player, card); 

/** 
 * @param a valid player;
 * @details nothing;
 * @return the number of cards currently in the player's hand.
 */
int get_size_of_hand(player); 

/** 
 * @param a valid player and a valid card_index within the hand size;
 * @details nothing;
 * @return the card located at the specified card_index in the player's hand.
 */
card get_card_in_hand(player, int card_index); 

/** 
 * @param a valid player and a valid card;
 * @details removes the specified card from the player's hand;
 * @return the cards in hand are reindexed to maintain contiguous indices.
 */
void remove_card_from_hand(player, card); 

/** 
 * @param a valid player and a valid card;
 * @details adds the card to the player's played cards on the table;
 * @return the card is inserted at the played cards.
 */
void play_card(player, card); 

/** 
 * @param a valid player;
 * @details nothing;
 * @return the number of cards currently played on the table by the player.
 */
int get_number_of_played_cards(player); 

/** 
 * @param a valid player and a valid card_index within the played cards size;
 * @details nothing;
 * @return the card located at the specified card_index in the player's played cards.
 */
card get_played_card(player, int card_index); 

/** 
 * @param a valid player and a card that exists in the player's played cards;
 * @details removes the specified card from the player's played cards;
 * @return the played cards are reindexed to maintain contiguous indices.
 */
void remove_played_card(player, card);

/** 
 * @param a valid player;
 * @details nothing;
 * @return the current bet written on the player's slate as an integer.
 */
int get_slate(player);  

/** 
 * @param a valid player and a valid integer bet;
 * @details updates the player's slate with the given bet;
 * @return the previous bet is replaced by the new one.
 */
void set_slate(player, int); 

#endif
