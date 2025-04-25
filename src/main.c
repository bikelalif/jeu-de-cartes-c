#include <stdlib.h>
#include <stdlib.h>
#include <time.h>

#include "../include/board.h"
#include "../include/card.h"
#include "../include/interface.h"
#include "../include/player.h"

int rand_up_to(int max) {
    int r;
    do
      r = rand();
    while (r >= RAND_MAX - (RAND_MAX % (max + 1)));
    return r % (max + 1);
}

int main() {
// Creation de la graine pour les valeurs aléatoire (TP6).   
    srand(time(NULL)); 
// Mise en place du jeu.

    // Création d'une liste qui stocke les joueurs.
    player players[4];

    // Allocation de l'espace mémoire nécessaire pour chacun des joueurs.
    for (int i = 0; i < 4; i++) {
        players[i] = create_player();
    }

    // Allocation de l'espace mémoire pour le plateau du jeu.
    board game_board = create_board();

    // Création d'une liste qui stocke les jetons des joueurs.
    int jetons[4] = {20,20,20,20};

    // Création d'un tableau de taille 20 carte qui contient l'espace nécessaire pour celle-ci.
    card cards[20];

    for (int i = 0; i < 20; i++) {
        cards[i] = create_card();
        // Définition de la valeurs de la carte.
        set_value(cards[i], (i % 5) + 1 );
    }

    // Ajout des équipes au plateau de jeu.
    add_team(game_board); // l'id de cette team est 0.
    add_team(game_board); // l'id de cette team est 1.

    // Ajout des joueurs à leurs équipes.
    for (int i = 0; i < 4; i++) {
        add_player_to_team (game_board, i % 2, players[i]);
    }

// Mélange des cartes.

    // Le nombre de mélange qu'on souhaite faire dans le paquêt de cartes.
    int nombre_de_permutations = 50;

    // On permute aléatoirement les cartes dans le paquêt.
    for (int i = 0; i < nombre_de_permutations; i++) {

        // On choisit les indices des deux cartes aléatoirement.
        int index_card_1 = rand_up_to(19);
        int index_card_2 = rand_up_to(19);

        // On intervertie la position des deux cartes dans le paquêt de cartes.
        card tmp = cards[index_card_1];
        cards[index_card_1] = cards[index_card_2];
        cards[index_card_2] = tmp;
    }

    // Distribution des cartes.
    for (int i = 0; i < 20; i++) {
        add_card_to_hand(players[i%4], cards[i]);
    }

// Début des tours.

    // Initialision de la varaible pour le nombre de tours.
    int nombre_de_tours = 3;

    // Initialision de la varaible pour le nombre la liste des paris.
    int gambles[4];

    // Initialisation de la variable qui enregistrer les hauteurs des cartes des deux équipes lors de ce tours.
    int hauteurs[2] = {0,0};

    // Affichage du plateau
    set_score_of_team(game_board, 0, 40);
    set_score_of_team(game_board, 1, 40);
    display_board(game_board, jetons);

    display_message("\nNote : - Vous pouvez quitter à tout moment la partie en tapant -1\n       - La position d'une carte correspond à son indice dans une liste qui est donc votre main (de plus après avoir entrer l'emplacement d'une carte celle-ci est automatiquement retirée de votre main ainsi, sélectionner deux fois le même emplacement correspondra à deux cartes différentes)\n");

    for (int tour = 0; tour < nombre_de_tours; tour++) {

        if (tour == 0)
        {
            display_message("\n*************** TOUR 1 ***************");
        }
        if (tour == 1)
        {
            display_message("\n*************** TOUR 2 ***************");
        }
        if (tour == 2)
        {
            display_message("\n*************** DERNIER TOUR ! ***************");
        }

        display_message("\nChers joueurs, préparez-vous à entrer vos paris !\n");

        for (int i = 0; i < 4; i++) {
            // On demande au joueur le nombre de jetons qu'il veux miser.
            gambles[i] = ask_gamble(players[i], jetons);
            
            // On regarde si on doit quitter le jeu
            if (gambles[i] == -1)
            {
                display_message("\n************* Fin du jeu **************\n");
                exit(0);  // Quitte avec succès
            }
            

            // On l'écrit sur son ardoise.
            set_slate(players[i], gambles[i]);
        }
        // On affiche l'étât actuel du jeu.
        //display_board(game_board);

        display_message("\nChers joueurs, préparez-vous à re-entrer vos paris mais ATTENTION à l'abris des regards...\n");

        for (int i = 0; i < 4; i++) {
            // On demande au joueur le nombre de jetons qu'il veux miser.
            gambles[i] = ask_gamble(players[i], jetons);

            // On regarde si on doit quitter le jeu
            if (gambles[i] == -1)
            {
                display_message("\n************* Fin du jeu **************\n");
                exit(0);  // Quitte avec succès
            }
            
            // On l'écrit sur son ardoise.
            set_slate(players[i], gambles[i]);
        }

        // On crée une liste pour répertorier les cartes jouée par chaque joueur lors du tour
        card j1[2];
        card j2[2];
        card j3[2];
        card j4[2];
        card* carte_jouee[4]={j1,j2,j3,j4};

        display_message("\nChers joueurs, préparez-vous à entrer vos cartes !\n");

        for (int i = 0; i < 4; i++) {
            // Pour chaque joueur on demande combien de cartes ils veulent jouer.
            int nombre_de_cartes_a_jouer = ask_number_of_played_cards(players[i]);

            // On regarde si on doit quitter le jeu
            if (nombre_de_cartes_a_jouer == -1)
            {
                display_message("\n************* Fin du jeu **************\n");
                exit(0);  // Quitte avec succès
            }
            

            for (int j = 0; j < nombre_de_cartes_a_jouer; j++) {
                // On demande quel carte le joueur souhaite jouer.
                card carte_a_jouer = ask_card(players[i]);

                // On regarde si on doit quitter le jeu
                if (carte_a_jouer == NULL)
                {
                    display_message("\n************* Fin du jeu **************\n");
                    exit(0);  // Quitte avec succès
                }

                // On ajoute la carte à l'historique du joueur.
                carte_jouee[i][j] = carte_a_jouer;
                // On ajoute la hateur de la carte à la somme des hauteurs de l'équipe du joueur.
                hauteurs[i%2] = hauteurs[i%2] + get_value(carte_a_jouer);

                // On retire de la main du joueur la carte qu'il a decidé de jouer.
                remove_card_from_hand(players[i], carte_a_jouer);

                // On joue la carte en question aux cartes jouer par le joueur.
                play_card(players[i], carte_a_jouer);

                // On ajoute cette carte au plateau.
                add_out_of_game_card(game_board, carte_a_jouer);
            }
        }
        
// Changement des scores.

        for (int i = 0; i < 4; i++)
        {
            if (hauteurs[i%2] > hauteurs[(i+1)%2]) {
                jetons[i] = jetons[i] + 2*gambles[i];
                int current_score = get_score_of_team(game_board, i%2);
                set_score_of_team(game_board, i%2, current_score + 2*gambles[i]);
            }
            else {
                jetons[i] = jetons[i] - gambles[i];
                int current_score = get_score_of_team(game_board, i%2);
                set_score_of_team(game_board, i%2, current_score - gambles[i]);
            }
        }
        

// On affiche l'étât du jeu à la fin du tour.
        display_board(game_board, jetons);

// On rétir du plateau les cartes jouées.
        int nombre_de_cartes_jouees = get_number_of_out_of_game_cards(game_board);

        for (int i = 0; i < nombre_de_cartes_jouees; i++) {
            card carte_jouee = get_out_of_game_card(game_board, 0);

            // On retire la carte jouée du plateau à la fin de la manche
            remove_out_of_game_card(game_board, carte_jouee);
            
        }
        
// On retire de l'historique du joueurs les cartes jouée
        for (int i = 0; i < 4; i++)
        {
            int nombre_de_cartes = get_number_of_played_cards(players[i]);
            for (int j = 0; j < nombre_de_cartes; j++)
            {
                remove_played_card(players[i],carte_jouee[i][j]);
            }
        }
    }
    // Fin du jeu.
    display_end_game(game_board);


// Libération des allocations mémoire.

    for (int i = 0; i < 20; i++) {
        // Libération de la mémoire allouée à chacune des cartes du paquêt.
        free_card(cards[i]);
    }

    // Libération de la mémoire alloué au plateau du jeu.
    free_board(game_board);

    for (int i = 0; i < 4; i++) {
        // Libération de la mémoire alloué aux joueurs.
        free_player(players[i]);
    }

    return 0;
}