#include <stdio.h> 
#include <stdlib.h>
#include <time.h>

// Assurez-vous que les chemins d'inclusion sont corrects
#include "../include/board.h"
#include "../include/card.h"
#include "../include/interface.h" 
#include "../include/player.h" 

// Fonction utilitaire pour générer un nombre aléatoire jusqu'à max (inclus)
int rand_up_to(int max) {
    // Votre fonction rand_up_to
    if (max < 0) return 0; 
    int r;
    int range = max + 1;
    int limit = RAND_MAX - (RAND_MAX % range);
    do {
        r = rand();
    } while (r >= limit);
    return r % range;
}

int main() {
    // Creation de la graine pour les valeurs aléatoire (TP6).   
    srand(time(NULL)); 
    
    // --- Mise en place du jeu ---
    printf("Initialisation du jeu...\n");
    player players[4];
    for (int i = 0; i < 4; i++) {
        players[i] = create_player();
         if (players[i] == NULL) { 
            fprintf(stderr, "Erreur: Impossible de créer le joueur %d\n", i+1);
            return 1; 
        }
    }
    board game_board = create_board();
     if (game_board == NULL) { 
        fprintf(stderr, "Erreur: Impossible de créer le plateau de jeu\n");
        for (int i = 0; i < 4; i++) if(players[i]) free_player(players[i]); 
        return 1;
    }
    int jetons[4] = {20, 20, 20, 20}; 
    card cards[20]; 
    card special_cards[4]; 

    printf("Création des cartes normales...\n");
    for (int i = 0; i < 20; i++) {
        cards[i] = create_card(CARTE_NORMALE); 
         if (cards[i] == NULL) { 
             fprintf(stderr, "Erreur: Impossible de créer la carte normale %d\n", i+1);
             return 1; // Simplifié
        }
        set_value(cards[i], (i % 5) + 1);
    }
    add_team(game_board); 
    add_team(game_board); 
    for (int i = 0; i < 4; i++) {
        add_player_to_team(game_board, i % 2, players[i]);
    }

    // --- Mélange des cartes normales ---
    int nombre_de_permutations = 50;
    printf("Mélange des cartes normales...\n");
    for (int i = 0; i < nombre_de_permutations; i++) {
        int index_card_1 = rand_up_to(19);
        int index_card_2 = rand_up_to(19);
        card tmp = cards[index_card_1];
        cards[index_card_1] = cards[index_card_2];
        cards[index_card_2] = tmp;
    }

    // --- Distribution des 5 cartes normales ---
    printf("Distribution des cartes normales...\n");
    for (int i = 0; i < 20; i++) {
        add_card_to_hand(players[i % 4], cards[i]);
    }
    
    // --- Distribution des cartes spéciales ---
    printf("Distribution des cartes spéciales...\n");
    // TODO: Implémenter une distribution aléatoire. Pour l'instant, Thuy Vo pour tous.
    for (int i = 0; i < 4; i++) {
        special_cards[i] = create_card(THUY_VO); 
        if (special_cards[i] != NULL) {
            add_card_to_hand(players[i], special_cards[i]);
            printf("Joueur %d reçoit la carte spéciale: %s (ID: %d)\n", i+1, 
                   get_special_card_name(special_cards[i]), get_card_id(special_cards[i]));
        } else {
            fprintf(stderr, "Erreur: Impossible de créer la carte spéciale pour le joueur %d\n", i+1);
        }
    }

    // --- Début des tours ---
    int nombre_de_tours = 3;
    int gambles[4];
    int hauteurs[2]; 

    // Affichage du plateau initial
    printf("\n--- Affichage Initial du Plateau ---\n");
    display_board(game_board, jetons); // Utilise votre signature - Assurez-vous qu'elle est déclarée dans interface.h

    display_message("\nNote : - Vous pouvez quitter à tout moment la partie en tapant -1");
    display_message("       - La position d'une carte correspond à son indice dans votre main."); 

    for (int tour = 0; tour < nombre_de_tours; tour++) {
        
        if (tour == nombre_de_tours - 1) {
             display_message("\n*************** DERNIER TOUR ! ***************");
        } else {
             printf("\n*************** TOUR %d ***************\n", tour + 1);
        }

        hauteurs[0] = 0; 
        hauteurs[1] = 0;
        // Tableau pour suivre les cartes jouées CE tour
        card cards_played_this_turn[8]; 
        player player_who_played[8]; // Pour savoir qui a joué quelle carte spéciale
        int num_cards_played_this_turn = 0;

        // --- Phase de Paris (votre logique) ---
        display_message("\n--- Phase de Paris (Simulation) ---"); 
         for (int i = 0; i < 4; i++) {
            gambles[i] = ask_gamble(players[i], jetons); // Signature à vérifier
             if (gambles[i] == -1) { /* ... quitter ... */ exit(0); }
            set_slate(players[i], gambles[i]); 
        }
         display_message("\n--- Phase de Paris (2/2 - Simulation) ---");
         for (int i = 0; i < 4; i++) {
            gambles[i] = ask_gamble(players[i], jetons); // Signature à vérifier
             if (gambles[i] == -1) { /* ... quitter ... */ exit(0); }
            set_slate(players[i], gambles[i]); 
        }


        // ===========================================================
        // --- Phase de Jeu des Cartes - RESTRUCTUREE ---
        // ===========================================================
        display_message("\n--- Phase de Jeu des Cartes ---");
        num_cards_played_this_turn = 0; // Réinitialiser

        // Étape 1: Chaque joueur choisit et joue ses cartes
        printf("Chaque joueur choisit ses cartes...\n");
        for (int i = 0; i < 4; i++) { // Boucle sur les joueurs
            // Utilisation de get_player_id (supposée exister dans player.h/player.c)
            printf("\n-- Au tour du Joueur %d de choisir ses cartes --\n", get_player_id(players[i])); 
            int nombre_de_cartes_a_jouer = ask_number_of_played_cards(players[i]); 
            if (nombre_de_cartes_a_jouer == -1) { /* ... quitter ... */ exit(0); }
            
            for (int j = 0; j < nombre_de_cartes_a_jouer; j++) { // Boucle sur les cartes jouées par ce joueur
                card carte_a_jouer = ask_card(players[i]); 
                if (carte_a_jouer == NULL) { /* ... quitter ... */ exit(0); }

                printf("Joueur %d a choisi la carte ID %d (%s)\n", get_player_id(players[i]), get_card_id(carte_a_jouer), get_special_card_name(carte_a_jouer));

                // Ajouter la carte aux cartes jouées CE TOUR
                if (num_cards_played_this_turn < 8) {
                     cards_played_this_turn[num_cards_played_this_turn] = carte_a_jouer;
                     player_who_played[num_cards_played_this_turn] = players[i]; // Mémoriser qui a joué
                     num_cards_played_this_turn++;
                } else {
                    fprintf(stderr, "Erreur: Trop de cartes jouées ce tour!\n");
                }
                
                // Déplacer la carte de la main vers la "table" du joueur
                remove_card_from_hand(players[i], carte_a_jouer);
                play_card(players[i], carte_a_jouer); // Ajoute à player->table_cards
            } 
        } 

        // Étape 2: Appliquer les effets des cartes spéciales jouées ce tour
        //          (MAINTENANT, après que tout le monde a joué)
        printf("\n--- Application des Effets Spéciaux ---\n");
        // TODO: Gérer l'ordre d'activation si plusieurs cartes spéciales (le joueur avec moins de jetons d'abord)
        for (int k = 0; k < num_cards_played_this_turn; ++k) {
            card current_card = cards_played_this_turn[k];
            player current_player = player_who_played[k]; // Le joueur qui a joué cette carte

            // Vérifier si la carte a encore son effet (elle pourrait avoir été transformée par un effet précédent)
            if (is_special_card(current_card)) { 
                 TypeCarteSpeciale type = get_special_card_type(current_card);
                 
                 // On applique l'effet seulement si la carte est toujours de son type spécial
                 // (par exemple, si une autre Thuy Vo l'a ciblée avant, elle est devenue CARTE_NORMALE)
                 if (type != CARTE_NORMALE) {
                     printf("Effet potentiel de la carte ID %d (%s) jouée par Joueur %d\n", 
                            get_card_id(current_card), get_special_card_name(current_card), 
                            get_player_id(current_player)); 

                     // --- GESTION DE L'EFFET THUY VO ---
                     if (type == THUY_VO) {
                         display_message("Effet Thuy Vo détecté ! Choix de la cible...");
                         
                         card carte_cible = NULL;
                         int id_cible_demande = -1;
                         do {
                             // Demander à current_player (celui qui a joué Thuy Vo) de choisir
                             id_cible_demande = interface_ask_target_card_id(current_player); 

                             if (id_cible_demande == -1) { /* Annulation */ carte_cible = NULL; break; } 
                             else if (id_cible_demande < -1) { /* Erreur saisie */ carte_cible = NULL; } 
                             else if (id_cible_demande > 0) { 
                                 carte_cible = get_card_by_id(id_cible_demande); 
                                 if (carte_cible == NULL) { display_message("ID inexistant. Réessayez."); } 
                                 else {
                                     // Validation : la cible doit être parmi les cartes jouées CE tour
                                     int est_cible_valide = 0;
                                     for(int t=0; t < num_cards_played_this_turn; ++t) { // Vérifie dans la liste complète du tour
                                         if (get_card_id(cards_played_this_turn[t]) == get_card_id(carte_cible)) {
                                             est_cible_valide = 1;
                                             break;
                                         }
                                     }
                                     if (!est_cible_valide) {
                                         display_message("Cette carte n'est pas une cible valide (pas jouée ce tour?). Réessayez.");
                                         carte_cible = NULL; // Invalider pour reboucler
                                     }
                                     // Si valide, on sortira
                                 }
                             }
                         } while (carte_cible == NULL && id_cible_demande != -1); 

                         // Appliquer l'effet si une cible valide a été choisie
                         if (carte_cible != NULL) {
                             board_apply_thuy_vo_effect(game_board, carte_cible); 
                             // La carte dans cards_played_this_turn et sur la table du joueur propriétaire est maintenant modifiée
                         } else {
                              display_message("Effet Thuy Vo annulé ou cible invalide non choisie.");
                         }
                     }
                     // --- FIN GESTION THUY VO ---

                     // TODO: Ajouter else if pour les autres cartes spéciales ici
                 }
            }
        }

        // Étape 3: Calcul des sommes finales (APRÈS effets)
        hauteurs[0] = 0; 
        hauteurs[1] = 0;
        printf("\n--- Calcul des Sommes du Tour (Après Effets) ---\n");
        // On somme les cartes qui sont maintenant sur la "table" de chaque joueur (ajoutées par play_card)
        for(int p_idx=0; p_idx<4; ++p_idx) {
            int num_on_table = get_number_of_played_cards(players[p_idx]); 
             printf("Cartes sur table Joueur %d: ", get_player_id(players[p_idx])); 
            for(int c_idx=0; c_idx < num_on_table; ++c_idx) {
                card card_on_table = get_played_card(players[p_idx], c_idx);
                 if(card_on_table) {
                     // Vérifier si elle a été jouée ce tour (important si le nettoyage n'est pas parfait)
                     int played_this_turn = 0;
                     for(int k=0; k < num_cards_played_this_turn; ++k) {
                         if (get_card_id(cards_played_this_turn[k]) == get_card_id(card_on_table)) {
                             played_this_turn = 1;
                             break;
                         }
                     }
                     if(played_this_turn) {
                        printf("[ID:%d Val:%d] ", get_card_id(card_on_table), get_value(card_on_table));
                        hauteurs[p_idx % 2] += get_value(card_on_table);
                     }
                 }
            }
             printf("\n");
        }
        printf("Somme équipe 0: %d\n", hauteurs[0]);
        printf("Somme équipe 1: %d\n", hauteurs[1]);

        // Étape 4: Distribution des points/jetons (votre logique)
        printf("\n--- Distribution des Jetons ---\n");
        int score_equipe_0 = get_score_of_team(game_board, 0); 
        int score_equipe_1 = get_score_of_team(game_board, 1); 
        for (int i = 0; i < 4; i++) {
            int mise = get_slate(players[i]); 
            int equipe_joueur = i % 2;
            int equipe_adverse = (equipe_joueur + 1) % 2;
            int pari_VD = 1; // Placeholder
            int pari_reussi = 0;
            if (hauteurs[equipe_joueur] > hauteurs[equipe_adverse]) { if (pari_VD == 1) pari_reussi = 1; } 
            else if (hauteurs[equipe_joueur] < hauteurs[equipe_adverse]) { if (pari_VD == 0) pari_reussi = 1; } 

            if (pari_reussi) {
                printf("Joueur %d: Pari réussi! Gagne %d jetons.\n", get_player_id(players[i]), mise);
                jetons[i] += mise; 
                if(equipe_joueur == 0) score_equipe_0 += mise; else score_equipe_1 += mise;
            } else {
                 printf("Joueur %d: Pari perdu! Perd %d jetons.\n", get_player_id(players[i]), mise);
                 jetons[i] -= mise; 
                 if(equipe_joueur == 0) score_equipe_0 -= mise; else score_equipe_1 -= mise;
            }
        }
        set_score_of_team(game_board, 0, score_equipe_0);
        set_score_of_team(game_board, 1, score_equipe_1);

        // Étape 5: Nettoyage de fin de tour
        printf("\n--- Nettoyage Fin de Tour ---\n");
        // Mettre les cartes jouées (celles dans cards_played_this_turn) de côté
        // et les retirer de la table des joueurs (player->table_cards)
        for (int k = 0; k < num_cards_played_this_turn; ++k) {
             card played_card = cards_played_this_turn[k];
             player owner = player_who_played[k]; 
             if(played_card && owner) {
                add_out_of_game_card(game_board, played_card); 
                remove_played_card(owner, played_card); // Retire de la table du joueur
                printf("Carte ID %d (Joueur %d) mise de côté.\n", get_card_id(played_card), get_player_id(owner));
             } else if (played_card) {
                 fprintf(stderr,"Erreur: Impossible de trouver le propriétaire de la carte ID %d pour le nettoyage.\n", get_card_id(played_card));
                 add_out_of_game_card(game_board, played_card); // Mettre de côté quand même ?
             }
        }
        
        // Affichage de fin de tour
        printf("\n--- Affichage Fin du Tour %d ---\n", tour + 1);
        display_board(game_board, jetons); // Utilise votre signature

    } // Fin de la boucle des tours

    // --- Fin du jeu ---
    printf("\n============= FIN DE LA PARTIE =============\n");
    display_end_game(game_board); 

    // --- Libération des allocations mémoire ---
    printf("\n--- Libération de la mémoire ---\n");
    // La gestion mémoire reste un point crucial à vérifier attentivement
    // Libérer les cartes spéciales créées au début
    for(int i=0; i<4; ++i) if(special_cards[i]) free_card(special_cards[i]);
    // Libérer les cartes normales créées au début
    for(int i=0; i<20; ++i) if(cards[i]) free_card(cards[i]);
    // Libérer le plateau
    free_board(game_board);
    // Libérer les joueurs
    for (int i = 0; i < 4; i++) {
        free_player(players[i]);
    }
    // Si card.c gère une liste globale, il faut la vider

    printf("Libération mémoire (vérification manuelle nécessaire).\n");

    return 0;
}
