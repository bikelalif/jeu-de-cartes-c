#ifndef __CARD_H
#define __CARD_H

typedef struct card card;

/**
 * @brief This function returns an empty card with a unique integer identifier.
 * This function allocates the necessary memory for a card.
 * The card is initially without value.
 * @return A new card with a unique identifier.
 * @ensure A card is created with a unique identifier.
 */
card create_card();

/**
 * @brief This function frees the allocated memory for a card.
 * @param c A valid card to be freed.
 * @ensure The memory allocated for card `c` is released.
 */
void free_card(card c);

/**
 * @brief This function returns the card's identifier (id).
 * @param c The card whose id is to be returned.
 * @return The identifier of the card.
 */
int get_card_id(card c);

/**
 * @brief This function returns the card associated with the given id.
 * @param card_id The id of the card.
 * @return The card associated with the given id.
 */
card get_card_by_id(int card_id);

/**
 * @brief This function returns the integer value associated with the given card.
 * @param c The card whose value is to be returned.
 * @return The value associated with the card.
 */
int get_value(card c);

/**
 * @brief This function sets the value of the given card.
 * @param c The card whose value is to be set.
 * @param value The value to set for the card.
 */
void set_value(card c, int value);

#endif
