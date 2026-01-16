// position.h
#pragma once

#include "itemvecteur.h"
#include "bool.h"

/**
 * La position : Les deux podiums (rouge et bleu)
 */
typedef struct {
    ListeAnimaux Bleu;
    ListeAnimaux Rouge;
} Position;

/**
 * Applique un ordre à une position
 * @param[in,out] pos Position à modifier
 * @param[in] ordre Ordre à appliquer ("KI", "LO", "SO", "NI", "MA")
 */
void appliquer_ordre(Position *pos, const char *ordre);

/**
 * Vérifie si une séquence d'ordres mène de départ à objectif
 * @param depart Position de départ
 * @param objectif Position à atteindre
 * @param seq Séquence d'ordres (ex: "KIMALONI")
 * @param autorises Liste des ordres autorisés
 * @return 1 si la séquence est valide, 0 sinon
 */
int sequence_valide(Position depart, Position objectif, const char *seq, ListeOrdres autorises);

/**
 * Convertit une CarteObjectif en Position
 * @param pos La position
 * @param carte La carte objectif
 */
void carte_vers_position(Position *pos, const CarteObjectif *carte) ;

/**
 * Convertit une structure Position en une CarteObjectif.
 *
 * Cette fonction permet de transformer une position logique
 * (coordonnées, orientation, etc.) en une carte objectif exploitable
 * par le système afin d'appliquer les ordres de déplacement ou d’action.
 *
 * @param pos Pointeur vers la position à convertir
 * @return Une CarteObjectif correspondant à la position fournie
 */
CarteObjectif position_vers_carte(const Position *pos);

/**
 * Vérifie si un ordre donné fait partie de la liste des ordres autorisés.
 *
 * La fonction compare la chaîne représentant l'ordre avec les ordres
 * contenus dans la liste passée en paramètre.
 *
 * @param ordre Chaîne de caractères représentant l'ordre à vérifier
 * @param autorises Liste des ordres autorisés
 * @return true si l'ordre est autorisé, false sinon
 */
bool ordre_autorise(const char *ordre, ListeOrdres autorises);

/**
 * Compare deux positions pour déterminer si elles sont identiques.
 *
 * Deux positions sont considérées égales si tous leurs champs
 * (coordonnées, orientation, etc.) ont les mêmes valeurs.
 *
 * @param p1 Pointeur vers la première position
 * @param p2 Pointeur vers la seconde position
 * @return true si les deux positions sont égales, false sinon
 */
bool positions_egales(const Position *p1, const Position *p2);

