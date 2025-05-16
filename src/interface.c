#include <stdio.h>
#include <stdlib.h>

#include "../include/interface.h"
#include "../include/board.h"
#include "../include/player.h"
#include "../include/card.h"

struct board{
    player** teams;     
    int num_teams;
    int* team_sizes;     
    int* team_scores;
    card* out_of_game_cards;
    int num_out_of_game_cards;
};

struct card {
    int id;
    int value;
};

// Implémentation de liste chaînée pour les cartes
typedef struct listecarte {
    card carte;
    int index;
    struct listecarte* next;
} listecarte;

// Structure du joueur
struct player {
    int id;
    listecarte* hand_cards;  // Liste chaînée des cartes en main
    listecarte* table_cards; // Liste chaînée des cartes posées sur la table
    int pari; // 0 pour win, 1 pour loose et -1 si l'ardoise est vide
};

void display_card(card c) {
    if (!c) {
        printf("Carte invalide (NULL)\n");
        return;
    }

    char* symbole_couleur;
    switch (get_color(c)) {
        case COULEUR_ROUGE:
            symbole_couleur = "♥️";
            break;
        case COULEUR_NOIRE:
            symbole_couleur = "♠️";
            break;
        case COULEUR_INCONNUE:
        default:
            symbole_couleur = "?";
            break;
    }

    printf("╔════════╗\n");
    printf("║ %d    %s ║\n", get_value(c), symbole_couleur);
    printf("║        ║\n");
    printf("║        ║\n");
    printf("║ %s    %d ║\n", symbole_couleur, get_value(c));
    printf("╚════════╝\n");
}


int ask_gamble(player p, int jetons[4]) {
    if (jetons[p->id] == 0) return 0;
    int pari;
    printf("Joueur n°%d, entrez le nombre de jetons que vous voulez parié : ", p->id);
    scanf("%d", &pari);
    while (pari == 0 || pari > jetons[p->id - 1] || pari < -1)
    {
        printf("Joueur n°%d, vous devez parier un nombre de jetons compris entre 0 et votre nombre de jetons inclus : ", p->id);
        scanf("%d", &pari);
    }
    return pari;
}


int ask_number_of_played_cards(player p) {
    int nombre_cartes;
    printf("Joueur n°%d, combien de cartes souhaitez-vous poser ? : ", p->id);
    scanf("%d", &nombre_cartes);
    while ((nombre_cartes != 1 && nombre_cartes != 2 && nombre_cartes != -1 ))
    {
        printf("Joueur n°%d, vous ne pouvez poser que 1 ou 2 cartes sur la table. Combien souhaitez-vous en poser ? : ", p->id);
        scanf("%d", &nombre_cartes);
    }
    
    return nombre_cartes;
}


card ask_card(player p) {
    int index;
    printf("Joueur %d, entre la position de la carte que tu veux jouer : ", p->id);
    scanf("%d", &index);
    if(index != -1){
        card carte_choisie = get_card_in_hand(p,index);
        return carte_choisie;
    }
    return NULL;
}

void display_message(char *message) {
    printf("%s\n", message);
}


void display_end_game (board b){
    printf("####################################\n");
    printf("#                                  #\n");

    if (b->team_scores[0] > b->team_scores[1]) {
        printf("#         ÉQUIPE 1 GAGNE !         #\n");
    } else if (b->team_scores[1] > b->team_scores[0]) {
        printf("#         ÉQUIPE 2 GAGNE !         #\n");
    } else {
        printf("#         ÉGALITÉ PARFAITE !       #\n");
    }

    printf("#                                  #\n");
    printf("#     Score Équipe 1 :  %2d pts     #\n", b->team_scores[0]);
    printf("#     Score Équipe 2 :  %2d pts     #\n", b->team_scores[1]);
    printf("#                                  #\n");

    if (b->team_scores[0] == b->team_scores[1]) {
        printf("#         Victoire partagée !      #\n");
    } else {
        printf("#          Félicitations !         #\n");
    }

    printf("#                                  #\n");
    printf("####################################\n");
}

// Tableau global de toutes les cartes (à remplacer par tes vraies cartes)
char* all_cards[24][6] = {
    {
        "╔═════════╗",
        "║ 1     ♠️ ║",
        "║         ║",
        "║         ║",
        "║ ♠️     1 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 2     ♠️ ║",
        "║         ║",
        "║         ║",
        "║ ♠️     2 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 3     ♠️ ║",
        "║         ║",
        "║         ║",
        "║ ♠️     3 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 4     ♠️ ║",
        "║         ║",
        "║         ║",
        "║ ♠️     4 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 5     ♠️ ║",
        "║         ║",
        "║         ║",
        "║ ♠️     5 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 1     ♦️ ║",
        "║         ║",
        "║         ║",
        "║ ♦️     1 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 2     ♦️ ║",
        "║         ║",
        "║         ║",
        "║ ♦️     2 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 3     ♦️ ║",
        "║         ║",
        "║         ║",
        "║ ♦️     3 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 4     ♦️ ║",
        "║         ║",
        "║         ║",
        "║ ♦️     4 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 5     ♦️ ║",
        "║         ║",
        "║         ║",
        "║ ♦️     5 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 1     ♥️ ║",
        "║         ║",
        "║         ║",
        "║ ♥️     1 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 2     ♥️ ║",
        "║         ║",
        "║         ║",
        "║ ♥️     2 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 3     ♥️ ║",
        "║         ║",
        "║         ║",
        "║ ♥️     3 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 4     ♥️ ║",
        "║         ║",
        "║         ║",
        "║ ♥️     4 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 5     ♠️ ║",
        "║         ║",
        "║         ║",
        "║ ♠️     5 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 1     ♣️ ║",
        "║         ║",
        "║         ║",
        "║ ♣️     1 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 2     ♣️ ║",
        "║         ║",
        "║         ║",
        "║ ♣️     2 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 3     ♣️ ║",
        "║         ║",
        "║         ║",
        "║ ♣️     3 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 4     ♣️ ║",
        "║         ║",
        "║         ║",
        "║ ♣️     4 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ 5     ♣️ ║",
        "║         ║",
        "║         ║",
        "║ ♣️     5 ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ ✡︎     ✡︎ ║",
        "║         ║",
        "║         ║",
        "║ ✡︎     ✡︎ ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ ✡︎     ✡︎ ║",
        "║         ║",
        "║         ║",
        "║ ✡︎     ✡︎ ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ ✡︎     ✡︎ ║",
        "║         ║",
        "║         ║",
        "║ ✡︎     ✡︎ ║",
        "╚═════════╝"
    },
    {
        "╔═════════╗",
        "║ ✡︎     ✡︎ ║",
        "║         ║",
        "║         ║",
        "║ ✡︎     ✡︎ ║",
        "╚═════════╝"
    }
};



// Fonction d'affichage pour une équipe (2 joueurs)
void afficherEquipe1(player p1, player p2, board b, int jetons[4]) {
    printf("\n┌──────────────────────┬───────────────────────────────────────────────────────\n");
    printf("│ Équipe 1 : %d Jetons │\n",get_score_of_team(b,0));
    printf("└──────────────────────┘\n\n");
    
    int nombre_de_carte_dans_la_main = get_size_of_hand(p1);

    printf("joueur 1 :");

    for(int i = 0; i<nombre_de_carte_dans_la_main; i++) printf("          ");

    printf("                    joueur 3 : \n");

    printf("Jetons : %d",jetons[0]);

    for(int i = 0; i<nombre_de_carte_dans_la_main; i++) printf("          ");

    printf("                   Jetons : %d \n",jetons[2]);

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < get_size_of_hand(p1); j++) {
            card carte = get_card_in_hand(p1, j);
            int id = get_card_id(carte);
            printf("%s  ", all_cards[id-1][i]);
        }

        printf("                   ");  // espace entre les deux joueurs

        for (int j = 0; j < get_size_of_hand(p2); j++) {
            card carte = get_card_in_hand(p2, j);
            int id = get_card_id(carte);
            printf("%s  ", all_cards[id-1][i]);
        }
        printf("\n");
    }
    printf("\n");
}

// Fonction d'affichage pour une équipe (2 joueurs)
void afficherEquipe2(player p1, player p2, board b, int jetons[4]) {
    printf("\n\n");

    int nombre_de_carte_dans_la_main = get_size_of_hand(p1);

    printf("joueur 2 :");

    for(int i = 0; i<nombre_de_carte_dans_la_main; i++) printf("          ");

    printf("                    joueur 4 : \n");

    printf("Jetons : %d",jetons[1]);

    for(int i = 0; i<nombre_de_carte_dans_la_main; i++) printf("          ");

    printf("                   Jetons : %d \n",jetons[3]);

    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < get_size_of_hand(p1); j++) {
            card carte = get_card_in_hand(p1, j);
            int id = get_card_id(carte);
            printf("%s  ", all_cards[id-1][i]);
        }

        printf("                   ");  // espace entre les deux joueurs

        for (int j = 0; j < get_size_of_hand(p2); j++) {
            card carte = get_card_in_hand(p2, j);
            int id = get_card_id(carte);
            printf("%s  ", all_cards[id-1][i]);
        }
        printf("\n");
    }

    printf("\n┌──────────────────────┐\n");
    printf("│ Équipe 2 : %d Jetons │\n",get_score_of_team(b,1));
    printf("└──────────────────────┴───────────────────────────────────────────────────\n\n");
}

// Fonction pour afficher les cartes du centre (3 cartes au-dessus des joueurs)
void afficherCartesCentre(int* centre, int len) {
    printf("\n");
    for (int i = 0; i < 6; i++) {
        printf("                  %s", all_cards[centre[0] - 1][i]);
        for (int j = 1; j < len; j++)
        {
            printf("  %s", all_cards[centre[j] - 1][i]);
        };
        printf("\n");
    }
}

void display_board(board b, int jetons[4]) {

    player joueur1 = b->teams[0][0];
    player joueur3 = b->teams[0][1];

    player joueur2 = b->teams[1][0];
    player joueur4 = b->teams[1][1];

    // Cartes au centre de l'équipe 1
    int centre1[4] = {-1};

    // Cartes au centre de l'équipe 1
    int centre2[4] = {-1};

    int* center[2] = {centre1, centre2};

    for (int i = 0; i < 2; i++)
    {
        int incr = 0;
        for (int j = 0; j < 2; j++)
        {   
            int nombre_de_carte_jouee = get_number_of_played_cards(b->teams[i][j]);
            for (int k = 0; k < nombre_de_carte_jouee; k++)
            {
                card carte = get_played_card(b->teams[i][j],k);
                center[i][incr] = carte->id;
                incr += 1 ;
            };
            
        };
        
    };

    // Affichage de la première équipe
    afficherEquipe1(joueur1, joueur3, b, jetons);

    if (centre1[0] != -1) {
        // Affichage des cartes au centre
        afficherCartesCentre(center[0], get_number_of_played_cards(joueur1)+get_number_of_played_cards(joueur3));

        afficherCartesCentre(center[1], get_number_of_played_cards(joueur2)+get_number_of_played_cards(joueur4));
    }

    // Affichage de la deuxième équipe
    afficherEquipe2(joueur2, joueur4, b, jetons);
}

int interface_ask_target_card_id(player p) {
    if (p == NULL) {
        fprintf(stderr, "Erreur (interface_ask_target_card_id): Joueur NULL.\n");
        return -1; // Valeur d'erreur, -1 est aussi utilisé pour annuler
    }

    int card_id_input = 0; // Initialisation
    int scanf_result;

    // Utilisation de p->id (nécessite la définition de struct player ici ou une fonction get_player_id)
    // En se basant sur la définition locale de struct player que vous avez fournie :
    printf("Entrez l'ID de la carte à cibler : ");
    
    scanf_result = scanf("%d", &card_id_input);

    // Vider le buffer d'entrée pour éviter des problèmes avec les scanf suivants
    int c_flush;
    while ((c_flush = getchar()) != '\n' && c_flush != EOF);

    if (scanf_result != 1) {
        printf("Saisie invalide. Veuillez entrer un nombre entier pour l'ID.\n");
        return -2;
    }

    if (card_id_input <= 0) { // Les ID de carte sont supposés être strictement positifs
        printf("ID de carte invalide (doit être un nombre positif, ou -1 pour annuler).\n");
        return -3;
    }

    return card_id_input;
}
