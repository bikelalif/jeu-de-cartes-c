#ifndef __CARD_H
#define __CARD_H

/**
 * @file card.h
 * @brief Gestion des cartes du jeu.
 *
 * @mainpage Documentation du projet
 *
 * Ce fichier contient les définitions et
 * les fonctions nécessaires à la gestion des cartes du jeu.
 */

typedef struct card card;

/**
 * @brief Crée une carte vide avec un identifiant unique.
 * 
 * Cette fonction alloue la mémoire nécessaire pour une carte.
 * La carte est initialement sans valeur.
 * 
 * @return Une nouvelle carte avec un identifiant unique.
 */
card create_card();

/**
 * @brief Libère la mémoire allouée pour une carte.
 * 
 * @param c Une carte valide à libérer.
 */
void free_card(card c);

/**
 * @brief Récupère l'identifiant unique d'une carte.
 * 
 * @param c La carte dont l'identifiant doit être retourné.
 * @return L'identifiant unique de la carte.
 */
int get_card_id(card c);

/**
 * @brief Récupère une carte à partir de son identifiant.
 * 
 * @param card_id L'identifiant de la carte.
 * @return La carte correspondant à l'identifiant donné.
 */
card get_card_by_id(int card_id);

/**
 * @brief Récupère la valeur associée à une carte.
 * 
 * @param c La carte dont la valeur doit être retournée.
 * @return La valeur de la carte.
 */
int get_value(card c);

/**
 * @brief Définit la valeur d'une carte.
 * 
 * @param c La carte dont la valeur doit être définie.
 * @param value La valeur à attribuer à la carte.
 */
void set_value(card c, int value);

#endif
