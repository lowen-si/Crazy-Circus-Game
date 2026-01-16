// joueurs.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "joueurs.h"

#pragma warning (disable : 4996)


void quitter_programme(const char *message) {
    printf("%s\n", message);
    exit(1);
}


void afficher_erreur_joueurs(const char *message) {
    quitter_programme(message);
}


int lire_joueurs(int argc, char *argv[], Joueur joueurs[]) {
    int nb_joueurs = argc - 1;
    for (int i = 0; i < nb_joueurs; i++) {
        strncpy(joueurs[i].nom, argv[i + 1], TAILLE_MAX_NOM - 1);
        joueurs[i].nom[TAILLE_MAX_NOM - 1] = '\0';
        joueurs[i].score = 0;
        joueurs[i].peut_jouer = 1;
    }

    return nb_joueurs;
}

int joueurs_valides(Joueur joueurs[], int nb) {
    for (int i = 0; i < nb; i++) {
        for (int j = i + 1; j < nb; j++) {
            if (strcmp(joueurs[i].nom, joueurs[j].nom) == 0) {
                afficher_erreur_joueurs("Les noms des joueurs doivent être différents");
                return 0;
            }
        }
    }
    for (int i = 0; i < nb; i++) {
        if (joueurs[i].nom[0] == '\0') {
            afficher_erreur_joueurs("Un joueur n'a pas de nom");
            return 0;
        }

    }

    return 1;
}


void tester_et_afficher_joueurs(Joueur joueurs[], int nb) {
    printf("\nTEST DES JOUEURS (%d joueurs) :\n", nb);

    for (int i = 0; i < nb; i++) {
        printf("[J%d] %s - Score: %d - %s\n",
               i + 1,
               joueurs[i].nom,
               joueurs[i].score,
               joueurs[i].peut_jouer ? "Actif" : "Inactif");
    }

    printf("\nVerification des doublons : ");
    int ok = 1;
    for (int i = 0; i < nb && ok; i++) {
        for (int j = i + 1; j < nb; j++) {
            if (strcmp(joueurs[i].nom, joueurs[j].nom) == 0) {
                printf("ERREUR : '%s' en double !\n", joueurs[i].nom);
                ok = 0;
                break;
            }
        }
    }
    if (ok) printf("OK (aucun doublon)\n");
}


int compter_joueurs_actifs(Joueur joueurs[], int nb_joueurs) {
    int actifs = 0;
    for (int i = 0; i < nb_joueurs; i++) {
        if (joueurs[i].peut_jouer) {
            actifs++;
        }
    }
    return actifs;
}

int trouver_joueur_par_nom(Joueur joueurs[], int nb_joueurs, const char *nom) {
    for (int i = 0; i < nb_joueurs; i++) {
        if (strcmp(joueurs[i].nom, nom) == 0) {
            return i;
        }
    }
    return -1;
}

void afficher_scores_finaux(Joueur joueurs[], int nb_joueurs) {
    for (int i = 0; i < nb_joueurs - 1; i++) {
        for (int j = i + 1; j < nb_joueurs; j++) {
            if (joueurs[j].score > joueurs[i].score ||
                (joueurs[j].score == joueurs[i].score &&
                 strcmp(joueurs[j].nom, joueurs[i].nom) < 0)) {
                Joueur temp = joueurs[i];
                joueurs[i] = joueurs[j];
                joueurs[j] = temp;
                 }
        }
    }

    printf("\n");
    for (int i = 0; i < nb_joueurs; i++) {
        printf("%s %d\n", joueurs[i].nom, joueurs[i].score);
    }
}

void reinitialiser_joueurs_pour_nouveau_tour(Joueur joueurs[], int nb_joueurs) {
    for (int i = 0; i < nb_joueurs; i++) {
        joueurs[i].peut_jouer = 1;
    }
}