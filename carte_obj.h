//carte_obj.h
#pragma once

#include "vecteur.h"

/**
 * Paquet des cartes objectifs
 */
typedef Vecteur PaquetCartes;

/**
 * Génère toutes les cartes possibles avec les animaux donnés
 * @param paquet Le paquet
 * @param animaux La liste d'animaux du fichier crazy.cfg
 */
void generer_toutes_les_cartes(PaquetCartes* paquet, ListeAnimaux* animaux) ;

/**
 * Fonction qui affiche 1 carte objectif
 * @param carte La carte
 */
void afficher_carte_objectif(const CarteObjectif* carte) ;

/**
 * Fonction de test qui affiche tout le paquet
 * @param paquet Le paquet à tester
 */
void test_afficher_tout_le_paquet(const PaquetCartes* paquet);

/**
 * Mélange un paquet
 * @param paquet Le paquet
 */
void melanger_paquet(PaquetCartes* paquet);

/**
 * Affiche une situation (2 cartes)
 * @param carte1 Carte de la position de départ
 * @param carte2 Carte de la position d'arrivée
 */
void afficher_situation(const CarteObjectif* carte1, const CarteObjectif* carte2) ;