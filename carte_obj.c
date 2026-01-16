//carte_obj.c

#include <stdio.h>
#include <stdlib.h>

#include"carte_obj.h"

void copie_animaux(ListeAnimaux *dest, const ListeAnimaux *src) {
    dest->nombre = src->nombre;
    for (int i = 0; i < src->nombre; i++)
        dest->animaux[i] = src->animaux[i];
}


void generer_cartes_depuis_permutation(
    PaquetCartes* paquet,
    const ListeAnimaux* perm
) {
    int n = perm->nombre;

    for (int coupure = 0; coupure <= n; coupure++) {
        CarteObjectif carte;

        carte.bleu.nombre = coupure;
        carte.rouge.nombre = n - coupure;

        for (int i = 0; i < coupure; i++)
            carte.bleu.animaux[i] = perm->animaux[i];

        for (int i = 0; i < n - coupure; i++)
            carte.rouge.animaux[i] = perm->animaux[coupure + i];

        ajouter(paquet, carte);
    }
}

void generer_toutes_les_cartes(PaquetCartes* paquet, ListeAnimaux* animaux) {
    int n = animaux->nombre;
    if (n <= 0) {
        return;  
    }

    int* compteur = malloc(n * sizeof(int));
    if (compteur == NULL) {
        return;  
    }

    for (int i = 0; i < n; i++) {
        compteur[i] = 0;
    }

    generer_cartes_depuis_permutation(paquet, animaux);

    int i = 0;
    while (i < n) {
        if (compteur[i] < i) {
            if (i % 2 == 0) {
                Animal tmp = animaux->animaux[0];
                animaux->animaux[0] = animaux->animaux[i];
                animaux->animaux[i] = tmp;
            } else {
                Animal tmp = animaux->animaux[compteur[i]];
                animaux->animaux[compteur[i]] = animaux->animaux[i];
                animaux->animaux[i] = tmp;
            }

            generer_cartes_depuis_permutation(paquet, animaux);

            compteur[i]++;
            i = 0;
        } else {
            compteur[i] = 0;
            i++;
        }
    }
    free(compteur);
}



void afficher_carte_objectif(const CarteObjectif* carte) {
    int max = carte->bleu.nombre > carte->rouge.nombre
              ? carte->bleu.nombre
              : carte->rouge.nombre;

    for (int i = max - 1; i >= 0; i--) {
        if (i < carte->bleu.nombre)
            printf("%-10s", carte->bleu.animaux[i].nom);
        else
            printf("%-10s", "");

        if (i < carte->rouge.nombre)
            printf("%-10s", carte->rouge.animaux[i].nom);
        else
            printf("%-10s", "");

        printf("\n");
    }

    printf("----      ----\n");
    printf("BLEU      ROUGE\n\n");
}

void test_afficher_tout_le_paquet(const PaquetCartes* paquet) {
    for (int i = 0; i < paquet->nbElements; i++) {
        afficher_carte_objectif(&paquet->elements[i]);
    }
}

void melanger_paquet(PaquetCartes* paquet) {
    if (taille(paquet) <= 1)
        return;

    for (int i = taille(paquet) - 1; i > 0; i--) {
        int j = rand() % (i + 1);

        CarteObjectif tmp = obtenir(paquet,i);
        modifier(paquet,i,obtenir(paquet,j));
        modifier(paquet,j,tmp);
    }
}

void afficher_situation(const CarteObjectif* carte1, const CarteObjectif* carte2) {
    int max1 = carte1->bleu.nombre > carte1->rouge.nombre
              ? carte1->bleu.nombre
              : carte1->rouge.nombre;
    int max2 = carte2->bleu.nombre > carte2->rouge.nombre
              ? carte2->bleu.nombre
              : carte2->rouge.nombre;
    int max = max1 > max2 ? max1 : max2;

    for (int i = max - 1; i >= 0; i--) {
        if (i < carte1->bleu.nombre)
            printf("%-10s", carte1->bleu.animaux[i].nom);
        else
            printf("%-10s", "");

        if (i < carte1->rouge.nombre)
            printf("%-10s", carte1->rouge.animaux[i].nom);
        else
            printf("%-10s", "");
        if (i < carte2->bleu.nombre)
            printf("     %-10s", carte2->bleu.animaux[i].nom);
        else
            printf("     %-10s", "");

        if (i < carte2->rouge.nombre)
            printf("%-10s", carte2->rouge.animaux[i].nom);
        else
            printf("%-10s", "");

        printf("\n");
    }

    printf("----      ----      ==>  ----      ----\n");
    printf("BLEU      ROUGE          BLEU      ROUGE\n\n");
}