// position.c

#include <string.h>

#include "position.h"
#include "ordres.h"


CarteObjectif position_vers_carte(const Position *pos) {
    CarteObjectif carte;
    carte.bleu.nombre = pos->Bleu.nombre;
    for (int i = 0; i < pos->Bleu.nombre; i++) {
        carte.bleu.animaux[i] = pos->Bleu.animaux[i];
    }
    carte.rouge.nombre = pos->Rouge.nombre;
    for (int i = 0; i < pos->Rouge.nombre; i++) {
        carte.rouge.animaux[i] = pos->Rouge.animaux[i];
    }

    return carte;
}

void carte_vers_position(Position *pos, const CarteObjectif *carte) {
    pos->Bleu.nombre = carte->bleu.nombre;
    for (int i = 0; i < carte->bleu.nombre; i++) {
        pos->Bleu.animaux[i] = carte->bleu.animaux[i];
    }
    pos->Rouge.nombre = carte->rouge.nombre;
    for (int i = 0; i < carte->rouge.nombre; i++) {
        pos->Rouge.animaux[i] = carte->rouge.animaux[i];
    }
}


void appliquer_ordre(Position *pos, const char *ordre) {
    CarteObjectif carte = position_vers_carte(pos);

    if (strcmp(ordre, "KI") == 0) {
        ordre_KI(&carte);
    }
    else if (strcmp(ordre, "LO") == 0) {
        ordre_LO(&carte);
    }
    else if (strcmp(ordre, "SO") == 0) {
        ordre_SO(&carte);
    }
    else if (strcmp(ordre, "NI") == 0) {
        ordre_NI(&carte);
    }
    else if (strcmp(ordre, "MA") == 0) {
        ordre_MA(&carte);
    }

    carte_vers_position(pos, &carte);
}


bool ordre_autorise(const char *ordre, ListeOrdres autorises) {
    for (int i = 0; i < autorises.nombre; i++) {
        if (strcmp(ordre, autorises.ordres[i]) == 0) {
            return true;
        }
    }
    return false;
}


bool positions_egales(const Position *p1, const Position *p2) {
    if (p1->Bleu.nombre != p2->Bleu.nombre) return false;
    if (p1->Rouge.nombre != p2->Rouge.nombre) return false;

    for (int i = 0; i < p1->Bleu.nombre; i++) {
        if (strcmp(p1->Bleu.animaux[i].nom, p2->Bleu.animaux[i].nom) != 0) {
            return false;
        }
    }

    for (int i = 0; i < p1->Rouge.nombre; i++) {
        if (strcmp(p1->Rouge.animaux[i].nom, p2->Rouge.animaux[i].nom) != 0) {
            return false;
        }
    }

    return true;
}


int sequence_valide(Position depart, Position objectif, const char *seq, ListeOrdres autorises) {
    Position current = depart;
    int len = strlen(seq);

    if (len % 2 != 0) {
        return 0;
    }

    for (int i = 0; i < len; i += 2) {
        char ordre[3];
        ordre[0] = seq[i];
        ordre[1] = seq[i + 1];
        ordre[2] = '\0';

        int autorise = 0;
        for (int j = 0; j < autorises.nombre; j++) {
            if (strcmp(ordre, autorises.ordres[j]) == 0) {
                autorise = 1;
                break;
            }
        }

        if (!autorise) {
            return 0;
        }

        appliquer_ordre(&current, ordre);
    }

    if (current.Bleu.nombre != objectif.Bleu.nombre) return 0;
    if (current.Rouge.nombre != objectif.Rouge.nombre) return 0;

    for (int i = 0; i < current.Bleu.nombre; i++) {
        if (strcmp(current.Bleu.animaux[i].nom, objectif.Bleu.animaux[i].nom) != 0) {
            return 0;
        }
    }

    for (int i = 0; i < current.Rouge.nombre; i++) {
        if (strcmp(current.Rouge.animaux[i].nom, objectif.Rouge.animaux[i].nom) != 0) {
            return 0;
        }
    }

    return 1;
}

