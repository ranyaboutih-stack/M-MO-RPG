#ifndef LOGIQUE_H
#define LOGIQUE_H

#include "structure.h"

// déclaration de nos fonctions qui rangent le main
int resoudreCombat(char monstre[], int arme);
// On remplace le [5][5] par [TAILLE_PLATEAU][TAILLE_PLATEAU] ici aussi 
void executerTotem(Case grille[TAILLE_PLATEAU][TAILLE_PLATEAU], Joueur heros[], int tourActuel);
// Si il n'y a plus de case cache autour de nous = mort
int estBloque(Case grille[TAILLE_PLATEAU][TAILLE_PLATEAU], int ligne, int colonne);

#endif
