//
// Fonctions partagées par les tests (un seul binaire, main() dans
// test_determinism.cpp).
//

#ifndef TESTS_H_
#define TESTS_H_

#include "CEngine.h"
#include "CLevel.h"
#include "CSpacecraft.h"

// Envoie une touche au moteur : elle passe par controls.lua comme en jeu.
void sendKey(EKEY_CODE key, bool pressed);

// Vaisseau du niveau, ou 0 s'il n'a pas encore été ajouté (1er pas).
CSpacecraft *findSpacecraft(CLevel *level);

// Tests de l'amortissement de rotation. Renvoie le nombre d'échecs.
int testRotationDamping();

// Tests des commandes pendant la pause. Renvoie le nombre d'échecs.
int testPause();

#endif /* TESTS_H_ */
