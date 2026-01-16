// main.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "joueurs.h"
#include "ordres.h"
#include "position.h"

#pragma warning(disable : 4996 6031 )


void test_ordres_basique() {
    printf("=== TEST DES ORDRES ===\n");

    CarteObjectif carte;

    carte.bleu.nombre = 2;
    strcpy(carte.bleu.animaux[0].nom, "OURS");
    strcpy(carte.bleu.animaux[1].nom, "LION");

    carte.rouge.nombre = 1;
    strcpy(carte.rouge.animaux[0].nom, "ELEPHANT");

    printf("Position initiale:\n");
    printf("Bleu (bas->haut): OURS LION\n");
    printf("Rouge (bas->haut): ELEPHANT\n\n");

    CarteObjectif copie = carte;
    ordre_KI(&copie);
    printf("Apres KI (LION B->R):\n");
    printf("Bleu devrait avoir: OURS -> %s\n", copie.bleu.animaux[0].nom);
    printf("Rouge devrait avoir: ELEPHANT LION -> %d animaux\n", copie.rouge.nombre);

    copie = carte;
    ordre_LO(&copie);
    printf("\nApres LO (ELEPHANT R->B):\n");
    printf("Rouge devrait etre vide: %d animaux\n", copie.rouge.nombre);
    printf("Bleu devrait avoir 3 animaux: %d animaux\n", copie.bleu.nombre);

    printf("\n");
}

void test_generation() {
    printf("=== TEST GENERATION CARTES ===\n");

    ListeAnimaux animaux;
    animaux.nombre = 3;
    strcpy(animaux.animaux[0].nom, "OURS");
    strcpy(animaux.animaux[1].nom, "ELEPHANT");
    strcpy(animaux.animaux[2].nom, "LION");

    PaquetCartes paquet;
    initVecteur(&paquet, 5);
    generer_toutes_les_cartes(&paquet, &animaux);

    printf("Nombre de cartes generees: %d (devrait etre 24)\n", taille(&paquet));

    printf("\n3 premieres cartes:\n");
    for (int i = 0; i < 3 && i < taille(&paquet); i++) {
        printf("Carte %d:\n", i);
        afficher_carte_objectif(&paquet.elements[i]);
    }

    detruireVecteur(&paquet);
    printf("\n");
}

void test_sequence() {
    printf("=== TEST SEQUENCE COMPLETE ===\n");

    ListeOrdres autorises;
    autorises.nombre = 5;
    strcpy(autorises.ordres[0], "KI");
    strcpy(autorises.ordres[1], "LO");
    strcpy(autorises.ordres[2], "SO");
    strcpy(autorises.ordres[3], "NI");
    strcpy(autorises.ordres[4], "MA");

    Position depart;
    depart.Bleu.nombre = 2;
    strcpy(depart.Bleu.animaux[0].nom, "OURS");
    strcpy(depart.Bleu.animaux[1].nom, "LION");

    depart.Rouge.nombre = 1;
    strcpy(depart.Rouge.animaux[0].nom, "ELEPHANT");

    Position objectif;
    objectif.Bleu.nombre = 2;
    strcpy(objectif.Bleu.animaux[0].nom, "LION");
    strcpy(objectif.Bleu.animaux[1].nom, "ELEPHANT");

    objectif.Rouge.nombre = 1;
    strcpy(objectif.Rouge.animaux[0].nom, "OURS");

    printf("Test sequence 'KIMALONI' (solution du sujet):\n");
    int resultat = sequence_valide(depart, objectif, "KIMALONI", autorises);
    printf("Resultat: %s\n\n", resultat ? "VALIDE" : "INVALIDE");
}

void test_affichage() {
    printf("=== TEST AFFICHAGE ===\n");

    CarteObjectif carte1, carte2;

    carte1.bleu.nombre = 2;
    strcpy(carte1.bleu.animaux[0].nom, "OURS");
    strcpy(carte1.bleu.animaux[1].nom, "LION");
    carte1.rouge.nombre = 1;
    strcpy(carte1.rouge.animaux[0].nom, "ELEPHANT");

    carte2.bleu.nombre = 2;
    strcpy(carte2.bleu.animaux[0].nom, "LION");
    strcpy(carte2.bleu.animaux[1].nom, "ELEPHANT");
    carte2.rouge.nombre = 1;
    strcpy(carte2.rouge.animaux[0].nom, "OURS");

    printf("Affichage d'une situation de jeu:\n");
    afficher_situation(&carte1, &carte2);
}

void test_fichier_config() {
    printf("=== TEST FICHIER CONFIG ===\n");

    ListeAnimaux animaux;
    ListeOrdres ordres;

    if (lire_configuration("crazy.cfg", &animaux, &ordres) == 0) {
        printf("Fichier lu avec succes!\n");
        printf("Animaux (%d): ", animaux.nombre);
        for (int i = 0; i < animaux.nombre; i++) {
            printf("%s ", animaux.animaux[i].nom);
        }
        printf("\n");

        printf("Ordres (%d): ", ordres.nombre);
        for (int i = 0; i < ordres.nombre; i++) {
            printf("%s ", ordres.ordres[i]);
        }
        printf("\n");

        if (valider_configuration(&animaux, &ordres) == 0) {
            printf("Configuration VALIDE\n");
        } else {
            printf("Configuration INVALIDE\n");
        }
    } else {
        printf("Erreur lecture fichier\n");
    }
    printf("\n");
}


int main(int argc, char *argv[]) {
    srand(time(NULL));

    verifier_joueurs(argc, argv);

    Joueur joueurs[JOUEUR_MAX];
    int nb_joueurs = lire_joueurs(argc, argv, joueurs);

    if (!joueurs_valides(joueurs, nb_joueurs)) {
        return 1;
    }

    ListeAnimaux animaux;
    ListeOrdres ordres;
    if (lire_configuration("crazy.cfg", &animaux, &ordres) != 0) {
        return 1;
    }

    if (valider_configuration(&animaux, &ordres) != 0) {
        return 1;
    }

    printf("\n");
    afficher_ordres_disponibles(&ordres);

    PaquetCartes paquet;
    initVecteur(&paquet, 4);
    generer_toutes_les_cartes(&paquet, &animaux);
    melanger_paquet(&paquet);

    if (taille(&paquet) == 0) {
        printf("Erreur: aucune carte genere\n");
        detruireVecteur(&paquet);
        return 1;
    }

    // Boucle principale du jeu
    int carte_index = 0;
    int manche = 0;

    while (carte_index + 1 < taille(&paquet)) {
        manche++;

        reinitialiser_joueurs_pour_nouveau_tour(joueurs, nb_joueurs);

        CarteObjectif carte_depart = obtenir(&paquet, carte_index);
        CarteObjectif carte_objectif = obtenir(&paquet, carte_index + 1);

        afficher_situation(&carte_depart, &carte_objectif);

        Position depart, objectif;
        carte_vers_position(&depart, &carte_depart);
        carte_vers_position(&objectif, &carte_objectif);

        int manche_terminee = 0;
        int joueur_gagnant_index = -1;

        // Boucle de la manche
        while (!manche_terminee) {
            fflush(stdout);

            char ligne[TAILLE_MAX_LIGNE];
            if (fgets(ligne, sizeof(ligne), stdin) == NULL) {
                break;
            }

            ligne[strcspn(ligne, "\n")] = 0;

            if (strlen(ligne) == 0) {
                continue;
            }

            char nom_joueur[TAILLE_MAX_NOM];
            char sequence[TAILLE_MAX_LIGNE];

            if (sscanf(ligne, "%s %s", nom_joueur, sequence) != 2) {
                printf("Format incorrect. Utilisez: 'NOM SEQUENCE'\n");
                continue;
            }


            int joueur_index = trouver_joueur_par_nom(joueurs, nb_joueurs, nom_joueur);

            if (joueur_index == -1) {
                printf("Joueur '%s' inconnu\n", nom_joueur);
                continue;
            }

            if (!joueurs[joueur_index].peut_jouer) {
                printf("%s ne peut pas jouer (deja elimine de cette manche)\n", nom_joueur);
                continue;
            }

            int sequence_correcte = sequence_valide(depart, objectif, sequence, ordres);

            if (sequence_correcte) {

                joueurs[joueur_index].score++;
                joueur_gagnant_index = joueur_index;
                printf("%s gagne un point\n\n", joueurs[joueur_index].nom);
                manche_terminee = 1;
            } else {

                printf("La sequence ne conduit pas a la situation attendue -- %s ne peut plus jouer durant ce tour\n",
                       joueurs[joueur_index].nom);
                joueurs[joueur_index].peut_jouer = 0;

                int joueurs_actifs = compter_joueurs_actifs(joueurs, nb_joueurs);

                if (joueurs_actifs == 1) {
                    // Trouver le dernier joueur actif
                    for (int i = 0; i < nb_joueurs; i++) {
                        if (joueurs[i].peut_jouer) {
                            joueurs[i].score++;
                            joueur_gagnant_index = i;
                            printf("%s gagne un point car lui seul peut encore jouer durant ce tour\n\n",
                                   joueurs[i].nom);
                            manche_terminee = 1;
                            break;
                        }
                    }
                } else if (joueurs_actifs == 0) {
                    printf("Tous les joueurs ont echoue. Pas de point attribue.\n");
                    manche_terminee = 1;
                }
            }
        }

        carte_index += 2;

        if (carte_index >= taille(&paquet) - 1) {
            printf("Plus de cartes disponibles. Fin de la partie.\n");
            break;
        }
    }

    afficher_scores_finaux(joueurs, nb_joueurs);

    detruireVecteur(&paquet);
    return 0;
}