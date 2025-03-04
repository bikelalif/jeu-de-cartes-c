        #include "../include/player.h"
        #include <stdio.h>
        #include <stdlib.h> // Ajout nécessaire pour malloc et free
        #include "../include/card.h"

        // Implémentation de liste chaînée pour les cartes
        typedef struct listecarte {
            card carte;
            int index;
            struct listecarte* next;
        } listecarte;

        // Fonction pour libérer une liste de cartes
        void free_card_list(listecarte* head) {
            while (head != NULL) {
                listecarte* temp = head;
                head = head->next;
                free_card(temp->carte);
                free(temp);
            }
        }

        // Structure du joueur
        struct player {
            int id;
            listecarte* hand_cards;  // Liste chaînée des cartes en main
            listecarte* table_cards; // Liste chaînée des cartes posées sur la table
            int pari; // 0 pour win, 1 pour loose et -1 si l'ardoise est vide
        };

        // Liste des joueurs
        typedef struct listejoueur {
            player joueur;
            struct listejoueur* next;
        } listejoueur;

        // Initialisation de la liste des joueurs
        listejoueur* liste_joueurs = NULL;

        // Compteur d'ID unique
        static int next_player_id = 1;

        // Fonction pour créer un joueur
        player create_player() {
            player new = malloc(sizeof(struct player));
            if (!new) {
                fprintf(stderr, "Erreur d'allocation de mémoire pour un nouveau joueur.\n");
                exit(-1);
            }
            new->id = next_player_id++;
            new->hand_cards = NULL;
            new->table_cards = NULL;
            new->pari = -1;

            // Ajouter à la liste des joueurs
            listejoueur* node = malloc(sizeof(listejoueur));
            node->joueur = new;
            node->next = liste_joueurs;
            liste_joueurs = node;

            return (player)new;
        }

        // Fonction pour libérer la mémoire d'un joueur
        void free_player(player p) {
            if (!p) return; //si p est vide

            // Libérer les cartes avant le joueur
            free_card_list(p->hand_cards);
            free_card_list(p->table_cards);
            
            // Supprimer le joueur de la liste chaînée
            listejoueur* curr = liste_joueurs;
            listejoueur* prev = NULL;
            while (curr != NULL) {
                if (curr->joueur == p) {
                    if (prev == NULL) {
                        liste_joueurs = curr->next;
                    } else {
                        prev->next = curr->next;
                    }
                    free(curr); // Libérer le nœud de la liste des joueurs
                    break;
                }
                prev = curr;
                curr = curr->next;
            }
            
            // Libérer la mémoire du joueur
            free(p);
        }

        // Fonction qui renvoie l'ID d'un joueur
        int get_player_id(player p) {
            return p->id;
        }

        // Fonction qui renvoie le joueur associé à un ID donné
        player get_player_by_id(int id) {
            listejoueur* temp = liste_joueurs;
            while (temp != NULL) {
                if(temp->joueur->id==id){
                    return (player) temp->joueur;
                }
                temp = temp->next;
            }
            return NULL; // Aucun joueur trouvé
        }

        // Fonction pour ajouter une carte à la main d'un joueur
        void add_card_to_hand(player p, card c) {
            // Création d'un nouveau noeud pour la carte
            listecarte* node = malloc(sizeof(listecarte));
            if (!node) {
                fprintf(stderr, "Erreur d'allocation mémoire pour une carte.\n");
                exit(-1);
            }
            
            // Initialisation de l'index
            int index = 0;
            listecarte* temp = p->hand_cards;

            if (!temp) {
                // Si la main est vide
                node->index = 0;
            } else {
                while (temp->next) {
                    temp = temp->next;
                    index++;
                }
                node->index = index + 1;
            }

            // Assignation de la carte et mise à jour des liens
            node->carte = c;
            node->next = p->hand_cards;
            p->hand_cards = node;  // La nouvelle carte devient la première dans la liste
        }

        // Fonction qui permet d'obtenir la taille de la main d'un joueur
        int get_size_of_hand(player p){
            listecarte* temp = p->hand_cards;
            int taille = 0;
            while (temp != NULL) {
                taille += 1;
                temp = temp->next;
            }
            return taille;
        }

        // Fonction qui permet d'obtenir la carte d'index card_index
        card get_card_in_hand(player p, int card_index){
            listecarte* temp = p->hand_cards;
            while (temp != NULL) {
                if (temp->index == card_index) {
                    return temp->carte;
                }
                temp = temp->next;
            }
            return NULL; // Retourne NULL si la carte n'existe pas
        }

        void remove_card_from_hand(player p, card c) {
            listecarte* prev = NULL;
            listecarte* curr = p->hand_cards;
            
            while (curr != NULL) {
                if (curr->carte == c) {
                    if (prev == NULL) {
                        p->hand_cards = curr->next; // La carte est au début de la liste
                    } else {
                        prev->next = curr->next; // Liens de la carte précédente
                    }
                    free(curr->carte); // Libération de la carte
                    free(curr); // Libération du nœud
                    break;
                }
            
                prev = curr;
                curr = curr->next;
            }
            
            // Réindexation des cartes restantes
            int index = 0;
            listecarte* temp = p->hand_cards;
            while (temp != NULL) {
                temp->index = index++;
                temp = temp->next;
            }
        }

        // Fonction qui permet à un joueur de jouer une carte, elle effectue aucune vérification et ne met pas à jour la main du joueur
        void play_card(player p, card c) {
            listecarte* node = malloc(sizeof(listecarte));
            if (!node) {
                fprintf(stderr, "Erreur d'allocation mémoire pour une carte.\n");
                exit(-1);
            }
            
            // Initialisation de l'index
            int index = 0;
            listecarte* temp = p->table_cards;
            
            while (temp != NULL) {
                temp = temp->next;
                index++;
            }
            
            node->carte = c;
            node->index = index;
            node->next = p->table_cards; // La nouvelle carte devient la première
            p->table_cards = node;  // Mise à jour de la table
        }

        // Fonction qui retourne le nombre de cartes jouées par un joueur (posées sur la table)
        int get_number_of_played_cards(player p){
            int compte = 0;
            listecarte* temp = p->table_cards;
            while (temp != NULL) {
                compte++;
                temp = temp->next;
            }
            return compte;
        }

        // Fonction qui permet d'obtenir la carte jouée par le joueur d'index card_index
        card get_played_card(player p, int card_index){
            listecarte* temp = p->table_cards;
            while (temp != NULL) {
                if (temp->index == card_index) {
                    return temp->carte;
                }
                temp = temp->next;
            }
            return NULL; // Retourne NULL si la carte n'existe pas
        }

        void remove_played_card(player p, card c){
            listecarte* prev = NULL;
            listecarte* curr = p->table_cards;
            while (curr != NULL) {
                if (curr->carte == c) {
                    if (prev == NULL) {
                        p->table_cards = curr->next; // Mise à jour du pointeur du début de la liste
                    } else {
                        prev->next = curr->next; // Liens de la carte précédente
                    }
                    free(curr->carte); // Libération de la mémoire de la carte
                    free(curr); // Libération du nœud
                    break;
                }
                prev = curr;
                curr = curr->next;
            }
            
            // Réindexation des cartes
            int index = 0;
            listecarte* temp = p->table_cards;
            while (temp != NULL) {
                temp->index = index++;
                temp = temp->next;
            }
        }

        // Fonction qui renvoie le pari effectué par le joueur, renvoie 0 pour win et 1 pour loose
        int get_player_bet(player p){
            return p ? p->pari : -1;
        }

        // Fonction pour modifier le pari d'un joueur
        void set_player_bet(player p, int bet) {
            if (p) {
                p->pari = bet;
            }
        }
