// config.h
#pragma once

/**
 * Constantes du jeu
 */
enum {
    JOUEURS_MIN = 2,       ///< Minimum 2 joueurs
    ANIMAUX_MIN = 2,       ///< Minimum 2 animaux
    ORDRES_MIN = 3,        ///< Minimum 3 ordres
    TAILLE_MAX_LIGNE = 256,///< Taille max ligne fichier
    TAILLE_MAX_NOM = 50,   ///< Taille max nom
    JOUEUR_MAX = 10        ///< Maximum 10 joueurs
};

/**
 * Un animal du jeu
 */
typedef struct {
    char nom[TAILLE_MAX_NOM];  ///< Nom de l'animal
} Animal;

/**
 * Liste des animaux
 */
typedef struct {
    Animal animaux[10];  ///< Tableau des animaux
    int nombre;          ///< Nombre d'animaux
} ListeAnimaux;

/**
 * Liste des ordres autorisés
 */
typedef struct {
    char ordres[5][3];  ///< Tableau des ordres (max 5)
    int nombre;         ///< Nombre d'ordres
} ListeOrdres;

/**
 * Vérifie les joueurs en ligne de commande
 * @param argc Nombre d'arguments
 * @param argv Tableau des arguments
 */
void verifier_joueurs(int argc, char *argv[]);

/**
 * Lit le fichier de configuration
 * @param nom_fichier Nom du fichier
 * @param animaux Liste des animaux (sortie)
 * @param ordres Liste des ordres (sortie)
 * @return 0 si OK, 1 si erreur
 */
int lire_configuration(const char *nom_fichier, ListeAnimaux *animaux, ListeOrdres *ordres);

/**
 * Valide la configuration
 * @param animaux Liste des animaux
 * @param ordres Liste des ordres
 * @return 0 si valide, 1 si invalide
 */
int valider_configuration(const ListeAnimaux *animaux, const ListeOrdres *ordres);

/**
 * Affiche les ordres disponibles
 * @param ordres Liste des ordres
 */
void afficher_ordres_disponibles(const ListeOrdres *ordres);

/**
 * Quitte le programme avec message d'erreur
 * @param message Message à afficher
 */
void quitter_avec_erreur(const char *message);