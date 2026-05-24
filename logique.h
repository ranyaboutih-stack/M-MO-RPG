#ifndef LOGIQUE_H
#define LOGIQUE_H

#include "structure.h"

// Déclaration de nos fonctions qui rangent le main
int resoudreCombat(char monstre[], int arme);
// On remplace le [5][5] par [TAILLE_PLATEAU][TAILLE_PLATEAU] ici aussi !
void executerTotem(Case grille[TAILLE_PLATEAU][TAILLE_PLATEAU], Joueur heros[], int tourActuel);

#endif