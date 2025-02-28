#ifndef _PLAYER_H
#define _PLAYER_H

// Inclusion du fichier card.h.
#include "card.h"

// Définition du type abstrait player.
typedef void* player;

/*  @requires nothing;
    @assigns allocates memory for a new player;
    @ensures returns a player initialized without cards in hand, without played cards and with an empty slate */
player create_player(); 

/*  @requires a player previously created with create_player;
    @assigns frees all memory allocated for the player;
    @ensures the player is no longer usable after this call. */
void free_player(player); 

/*  @requires a valid player;
    @assigns nothing;
    @ensures returns the identifier associated with the player. */
int get_player_id(player); 

/*  @requires a valid integer identifier;
    @assigns nothing;
    @ensures returns the player associated with the given identifier. */
player get_player_by_id(int);

/*  @requires a valid player and a valid card;
    @assigns adds the card to the player's hand;
    @ensures the card is inserted at the end of the hand. */
void add_card_to_hand(player, card); 

/*  @requires a valid player;
    @assigns nothing;
    @ensures returns the number of cards currently in the player's hand. */
int get_size_of_hand(player); 

/*  @requires a valid player and a valid card_index within the hand size;
    @assigns nothing;
    @ensures returns the card located at the specified card_index in the player's hand. */
card get_card_in_hand(player, int card_index); 

/*  @requires a valid player and a valid card;
    @assigns removes the specified card from the player's hand;
    @ensures the cards in hand are reindexed to maintain contiguous indices. */
void remove_card_from_hand(player, card); 

/*  @requires a valid player and a valid card;
    @assigns adds the card to the player's played cards on the table;
    @ensures the card is inserted at the played cards . */
void play_card(player, card); 

/*  @requires a valid player;
    @assigns nothing;
    @ensures returns the number of cards currently played on the table by the player. */
int get_number_of_played_cards(player); 

/*  @requires a valid player and a valid card_index within the played cards size;
    @assigns nothing;
    @ensures returns the card located at the specified card_index in the player's played cards. */
card get_played_card(player, int card_index); 

/*  @requires a valid player and a card that exists in the player's played cards;
    @assigns removes the specified card from the player's played cards;
    @ensures the played cards are reindexed to maintain contiguous indices. */
void remove_played_card(player, card);

/*  @requires a valid player;
    @assigns nothing;
    @ensures returns the current bet written on the player's slate as an integer. */
int get_slate(player);  

/*  @requires a valid player and a valid integer bet;
    @assigns updates the player's slate with the given bet;
    @ensures the previous bet is replaced by the new one. */
void set_slate(player, int); 

#endif
