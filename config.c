// config.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"
#include "bool.h"

#pragma warning (disable : 4996)


void quitter_avec_erreur(const char *message) {
    printf("%s\n", message);
    exit(1);
}


void verifier_joueurs(int argc, char *argv[]) {
    if (argc - 1 < JOUEURS_MIN) {
        quitter_avec_erreur("Pas assez de joueurs");
    }
    for (int i = 1; i < argc; i++) {
        for (int j = i + 1; j < argc; j++) {
            if (strcmp(argv[i], argv[j]) == 0) {
                quitter_avec_erreur("Les noms des joueurs doivent etre differents");
            }
        }
    }
}

int compter_mots(const char *ligne) {
    int compte = 0;
    int dans_mot = 0;

    for (int i = 0; ligne[i] != '\0'; i++) {
        if (ligne[i] != ' ' && ligne[i] != '\t') {
            if (!dans_mot) {
                compte++;
                dans_mot = 1;
            }
        } else {
            dans_mot = 0;
        }
    }

    return compte;
}


void extraire_mot(const char *ligne, int numero, char *resultat) {
    int mot_courant = 0;
    int debut = -1;
    int fin = -1;

    for (int i = 0; ligne[i] != '\0'; i++) {
        if (ligne[i] != ' ' && ligne[i] != '\t') {
            if (mot_courant == numero && debut == -1) {
                debut = i;
            }
        } else {
            if (debut != -1 && fin == -1) {
                fin = i - 1;
                break;
            }

            if (ligne[i] == ' ' || ligne[i] == '\t') {
                if (debut == -1) {
                    mot_courant++;
                }
            }
        }
    }

    // Si on arrive à la fin de la ligne
    if (debut != -1 && fin == -1) {
        fin = (int)strlen(ligne) - 1;
    }

    // Copier le mot
    if (debut != -1) {
        const int longueur = fin - debut + 1;
        strncpy(resultat, &ligne[debut], longueur);
        resultat[longueur] = '\0';
    } else {
        resultat[0] = '\0';
    }
}


int lire_configuration(const char *nom_fichier, ListeAnimaux *animaux, ListeOrdres *ordres) {
    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Impossible d'ouvrir le fichier %s\n", nom_fichier);
        return 1;
    }

    char ligne[TAILLE_MAX_LIGNE];

    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        fclose(fichier);
        quitter_avec_erreur("Erreur de lecture des animaux");
        return 1;
    }

    ligne[strcspn(ligne, "\n")] = '\0';

    animaux->nombre = 0;
    int nb_mots = compter_mots(ligne);

    for (int i = 0; i < nb_mots; i++) {
        char mot[TAILLE_MAX_NOM];
        extraire_mot(ligne, i, mot);

        if (strlen(mot) > 0) {
            strcpy(animaux->animaux[animaux->nombre].nom, mot);
            animaux->nombre++;
        }
    }

    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        fclose(fichier);
        quitter_avec_erreur("Erreur de lecture des ordres");
        return 1;
    }

    ligne[strcspn(ligne, "\n")] = '\0';

    ordres->nombre = 0;
    nb_mots = compter_mots(ligne);

    for (int i = 0; i < nb_mots; i++) {
        char mot[3];
        extraire_mot(ligne, i, mot);

        if (strlen(mot) == 2) {
            strcpy(ordres->ordres[ordres->nombre], mot);
            ordres->nombre++;
        }
    }

    fclose(fichier);
    return 0;
}

bool ordre_est_valide(const char *ordre) {
    const char *ordres_valides[] = {"KI", "LO", "SO", "NI", "MA"};

    for (int i = 0; i < 5; i++) {
        if (strcmp(ordre, ordres_valides[i]) == 0) {
            return true;
        }
    }
    return false;
}


bool animaux_sont_differents(const ListeAnimaux *animaux) {
    for (int i = 0; i < animaux->nombre; i++) {
        for (int j = i + 1; j < animaux->nombre; j++) {
            if (strcmp(animaux->animaux[i].nom, animaux->animaux[j].nom) == 0) {
                return false;
            }
        }
    }
    return true;
}


bool ordres_sont_differents(const ListeOrdres *ordres) {
    for (int i = 0; i < ordres->nombre; i++) {
        for (int j = i + 1; j < ordres->nombre; j++) {
            if (strcmp(ordres->ordres[i], ordres->ordres[j]) == 0) {
                return false;
            }
        }
    }
    return true;
}


bool tous_ordres_sont_valides(const ListeOrdres *ordres) {
    for (int i = 0; i < ordres->nombre; i++) {
        if (!ordre_est_valide(ordres->ordres[i])) {
            return false;
        }
    }
    return true;
}

int valider_configuration(const ListeAnimaux *animaux, const ListeOrdres *ordres) {

    if (animaux->nombre < ANIMAUX_MIN) {
        printf("Il faut au moins %d animaux\n", ANIMAUX_MIN);
        return 1;
    }

    if (!animaux_sont_differents(animaux)) {
        printf("Les animaux doivent avoir des noms differents\n");
        return 1;
    }

    if (ordres->nombre < ORDRES_MIN) {
        printf("Il faut au moins %d ordres\n", ORDRES_MIN);
        return 1;
    }

    if (!tous_ordres_sont_valides(ordres)) {
        printf("Certains ordres ne sont pas valides\n");
        return 1;
    }

    if (!ordres_sont_differents(ordres)) {
        printf("Les ordres doivent etre differents\n");
        return 1;
    }

    return 0;
}

void afficher_ordres_disponibles(const ListeOrdres *ordres) {
    for (int i = 0; i < ordres->nombre; i++) {
        // Afficher chaque ordre avec sa description
        if (strcmp(ordres->ordres[i], "KI") == 0) {
            printf("KI (B -> R)");
        } else if (strcmp(ordres->ordres[i], "LO") == 0) {
            printf("LO (B <- R)");
        } else if (strcmp(ordres->ordres[i], "SO") == 0) {
            printf("SO (B <-> R)");
        } else if (strcmp(ordres->ordres[i], "NI") == 0) {
            printf("NI (B ^)");
        } else if (strcmp(ordres->ordres[i], "MA") == 0) {
            printf("MA (R ^)");
        }

        // Ajouter " | " sauf pour le dernier
        if (i < ordres->nombre - 1) {
            printf(" | ");
        }
    }
    printf("\n\n");
}