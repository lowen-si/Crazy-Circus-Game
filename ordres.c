//ordres.c

#include "ordres.h"

void ordre_KI(CarteObjectif* carte) {
    if (carte->bleu.nombre == 0) return;
    Animal haut_bleu = carte->bleu.animaux[carte->bleu.nombre - 1];
    carte->bleu.nombre--;
    carte->rouge.animaux[carte->rouge.nombre] = haut_bleu;
    carte->rouge.nombre++;
}

void ordre_LO(CarteObjectif* carte) {
    if (carte->rouge.nombre == 0) return;
    Animal haut_rouge = carte->rouge.animaux[carte->rouge.nombre - 1];
    carte->rouge.nombre--;
    carte->bleu.animaux[carte->bleu.nombre] = haut_rouge;
    carte->bleu.nombre++;
}


void ordre_SO(CarteObjectif* carte) {
    if (carte->bleu.nombre == 0 || carte->rouge.nombre == 0) return;
    Animal tmp = carte->bleu.animaux[carte->bleu.nombre - 1];
    carte->bleu.animaux[carte->bleu.nombre - 1] = carte->rouge.animaux[carte->rouge.nombre - 1];
    carte->rouge.animaux[carte->rouge.nombre - 1] = tmp;
}

void ordre_NI(CarteObjectif* carte) {
    if (carte->bleu.nombre == 0) return;
    Animal bas_bleu = carte->bleu.animaux[0];
    for (int i = 0; i < carte->bleu.nombre - 1; i++) {
        carte->bleu.animaux[i] = carte->bleu.animaux[i+1];
    }
    carte->bleu.animaux[carte->bleu.nombre - 1] = bas_bleu;
}

void ordre_MA(CarteObjectif* carte) {
    if (carte->rouge.nombre == 0) return;
    Animal bas_rouge = carte->rouge.animaux[0];
    for (int i = 0; i < carte->rouge.nombre - 1; i++) {
        carte->rouge.animaux[i] = carte->rouge.animaux[i+1];
    }
    carte->rouge.animaux[carte->rouge.nombre - 1] = bas_rouge;
}