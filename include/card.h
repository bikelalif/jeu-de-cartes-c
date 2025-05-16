#ifndef __CARD_H
#define __CARD_H

/**
 * @brief Énumération des différents types de cartes spéciales.
 * Les noms correspondent à ceux donnés dans le sujet du projet.
 */
//TODO coder 
typedef enum {
    CARTE_NORMALE, // Pour les cartes non spéciales (valeur 1 à 5)
    THUY_VO,
    // DAVID_ROUSSEL,
    // ABASS_SAGNA,
    // RENAUD_RIOBOO,
    // KEVIN_GOILARD,
    // LAURENCE_BOURARD,
    // ANNE_LAURE_LIGOZAT,
    // VINCENT_FAGNON,
    // VALENTIN_HONORE,
    // FETIA_BANNOUR,
    // CHRISTOPHE_MOUILLERON,
    // DJIBRIL_AURELIEN_DEMBELE_CABOT,
    // LUCIENNE_PACAVE,
    // LAWANDA_GAYDU,
    // MATHILDE_MOUGEOT,
    // DIMITRI_WATEL,
    // CYRIL_BENEZET,
    // MARIE_SZAFRANSKI
    // Ajoutez d'autres types de cartes spéciales ici si nécessaire
} TypeCarteSpeciale;

typedef struct card* card;

/**
 * @brief Crée une carte avec un identifiant unique.
 * Le type de carte (normale ou spéciale) est déterminé par l'argument card_type.
 * Si card_type est CARTE_NORMALE, la valeur initiale est 0 (modifiable par set_value).
 * Si card_type est un type spécial, la valeur est 0 (non modifiable) et le type spécial est défini.
 * * @param card_type Le type de carte à créer (issu de l'enum TypeCarteSpeciale).
 * @return Une nouvelle carte avec un identifiant unique. NULL en cas d'erreur d'allocation.
 */
card create_card(TypeCarteSpeciale card_type);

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

/**
 * @brief Vérifie si une carte est une carte spéciale.
 * @param c La carte à vérifier.
 * @return 1 si la carte est spéciale, 0 sinon. Renvoie 0 si c est NULL.
 */
int is_special_card(card c);

/**
 * @brief Récupère le type de carte spéciale.
 * @param c La carte.
 * @return Le type de la carte spéciale (issu de l'enum TypeCarteSpeciale).
 * Retourne CARTE_NORMALE si la carte n'est pas spéciale ou si c est NULL.
 */
TypeCarteSpeciale get_special_card_type(card c);

/**
 * @brief Récupère le nom textuel d'une carte spéciale.
 * Utile pour l'affichage ou le débogage.
 * @param c La carte.
 * @return Une chaîne de caractères constante représentant le nom de la carte spéciale.
 * Retourne "Carte Normale" si la carte n'est pas spéciale.
 * Retourne "Inconnue" si la carte est NULL ou d'un type spécial non géré.
 */
const char* get_special_card_name(card c);

/**
 * @brief Définit ou modifie le type spécial d'une carte.
 * Ceci est utile pour des effets de cartes qui transforment une carte (par exemple, la rendant normale).
 * @param c La carte à modifier.
 * @param new_type Le nouveau TypeCarteSpeciale pour la carte.
 */
void card_set_special_type(card c, TypeCarteSpeciale new_type);
#endif
