// joueurs.h
#pragma once
#include "config.h"

/**
 * Un joueur
 */
typedef struct {
    char nom[TAILLE_MAX_NOM];  ///< Nom du joueur
    int score;                 ///< Score actuel
    int peut_jouer;            ///< 1=peut jouer, 0=éliminé
} Joueur;

/**
 * Lit les joueurs depuis ligne de commande
 * @param argc Nombre d'arguments
 * @param argv Tableau des arguments
 * @param joueurs Tableau des joueurs (sortie)
 * @return Nombre de joueurs
 */
int lire_joueurs(int argc, char *argv[], Joueur joueurs[]);

/**
 * Vérifie si les joueurs sont valides
 * @param joueurs Tableau des joueurs
 * @param nb Nombre de joueurs
 * @return 1 si valides, 0 sinon
 */
int joueurs_valides(Joueur joueurs[], int nb);

/**
 * Affiche erreur et quitte
 * @param message Message d'erreur
 */
void afficher_erreur_joueurs(const char *message);

/**
 * Quitte le programme avec message
 * @param message Message à afficher
 */
void quitter_programme(const char *message);

/**
 * Affiche les infos des joueurs (pour test)
 * @param joueurs Tableau des joueurs
 * @param nb Nombre de joueurs
 */
void tester_et_afficher_joueurs(Joueur joueurs[], int nb);

/**
 * Renvoie le nombre de joueurs encore actifs
 * @param joueurs La liste de tout les joueurs
 * @param nb_joueurs Le nombre de joueurs dans la partie
 * @return Le nombre de joueurs encore actifs
 */
int compter_joueurs_actifs(Joueur joueurs[], int nb_joueurs);

/**
 * Trouve l'indice d'un joueur avec son nom
 * @param joueurs La liste des joueurs
 * @param nb_joueurs le nombre de joueurs
 * @param nom Le nom
 * @return l'indice du joueur (-1 si non trouvé)
 */
int trouver_joueur_par_nom(Joueur joueurs[], int nb_joueurs, const char *nom);

/**
 * Affiche les scores finaux
 * @param joueurs La liste des joueurs
 * @param nb_joueurs le nombre de joueurs
 */
void afficher_scores_finaux(Joueur joueurs[], int nb_joueurs);

/**
 * Reinitialise les joueurs apres la fin d'un tour
 * @param joueurs La liste des joueurs
 * @param nb_joueurs le nombre de joueurs
 */
void reinitialiser_joueurs_pour_nouveau_tour(Joueur joueurs[], int nb_joueurs);