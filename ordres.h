//ordres.h
#pragma once

#include "carte_obj.h"

/**
* Ordre KI L’animal se trouvant en haut de la pile du podium bleu saute pour rejoindre
le sommet de la pile du podium rouge
 * @param[in,out] carte La carte a modifier
 */
void ordre_KI(CarteObjectif* carte);

/**
* Ordre LO L’animal se trouvant en haut de la pile du podium rouge saute pour rejoindre
le sommet de la pile du podium bleu
 * @param[in,out] carte La carte a modifier
 */
void ordre_LO(CarteObjectif* carte);

/**
* Ordre SO Lesdeux animaux se trouvant au sommet des piles des deux podiums ´echangent
leur place
 * @param[in,out] carte La carte a modifier
 */
void ordre_SO(CarteObjectif* carte);

/**
* Ordre NI L’animal se trouvant en bas de la pile du podium bleu monte et se place en haut
de la pile de ce mˆeme podium
 * @param[in,out] carte La carte a modifier
 */
void ordre_NI(CarteObjectif* carte);

/**
* Ordre MA L’animal se trouvant en bas de la pile du podium rouge monte et se place en haut
de la pile de ce mˆeme podium
 * @param[in,out] carte La carte a modifier
 */
void ordre_MA(CarteObjectif* carte);
