#include <stdio.h>
#include <string.h>
#include "logique.h"
#include "structure.h"

// fonction qui gère les règles du combat
// Renv 1 si le joueur gagne, 0 s'il perd
int resoudreCombat(char monstre[], int arme) {
    if (strcmp(monstre, "basilic") == 0 && arme == 1) return 1; // 1 = Bouclier
    if (strcmp(monstre, "zombie") == 0 && arme == 2) return 1;  // 2 = Torche
    if (strcmp(monstre, "troll") == 0 && arme == 3) return 1;   // 3 = Hache
    if (strcmp(monstre, "harpie") == 0 && arme == 4) return 1;  // 4 = Arc
    return 0; // Si aucune condition n'est remplie, c'est perdu
}

// fonction qui gère tout l'échange du totem
void executerTotem(Case grille[TAILLE_PLATEAU][TAILLE_PLATEAU], Joueur heros[], int tourActuel) {
    int l2, c2;
    int check_l, check_c;
    printf("\n🗿 TOTEM DE TRANSMUTATION ! Ton tour s'arrete ici.\n");

    // boucle de securite pour pas que ca crash
    do {
        printf("Choisis une case CACHEE avec laquelle echanger (Ligne 0-%d) : ", TAILLE_PLATEAU - 1);
        check_l = scanf("%d", &l2);
        //vide le buffer pour eviter les bugs si on tape des lettres
        while(getchar() != '\n');

        printf("Choisis une case CACHEE avec laquelle echanger (Colonne 0-%d) : ", TAILLE_PLATEAU - 1);
        check_c = scanf("%d", &c2);
        while(getchar() != '\n');
        
        if(check_l != 1 || check_c != 1 || l2 < 0 || l2 >= TAILLE_PLATEAU || c2 < 0 || c2 >= TAILLE_PLATEAU) {
            printf("🚫 Erreur : Les coordonnees doivent etre des chiffres entre 0 et %d !\n", TAILLE_PLATEAU - 1);
            l2 = -1; // force la boucle à recommencer
        } else if (grille[l2][c2].estCachee == 0) {
            printf("🚫 Erreur : Tu ne peux pas choisir une case deja revelee !\n");
        }
    } while (l2 < 0 || l2 >= TAILLE_PLATEAU || c2 < 0 || c2 >= TAILLE_PLATEAU || grille[l2][c2].estCachee == 0);

    // l'echange des cases
    Case temp = grille[heros[tourActuel].ligne][heros[tourActuel].colonne];
    grille[heros[tourActuel].ligne][heros[tourActuel].colonne] = grille[l2][c2];
    grille[l2][c2] = temp;

    printf("✨ Les cartes ont ete echangees dans l'ombre...\n");
    
    // on vide l'inventaire pck le parcours est annuler
    heros[tourActuel].armeAntiqueTrouvee = 0;
    heros[tourActuel].tresorTrouve = 0;

    // retour a la base obligatoire (les 4 bords)
    if(tourActuel == 0) { 
        heros[tourActuel].ligne = -1; 
        heros[tourActuel].colonne = TAILLE_PLATEAU / 2; 
    }
    else if(tourActuel == 1) { 
        heros[tourActuel].ligne = TAILLE_PLATEAU; 
        heros[tourActuel].colonne = TAILLE_PLATEAU / 2; 
    }
    else if(tourActuel == 2) { 
        heros[tourActuel].ligne = TAILLE_PLATEAU / 2; 
        heros[tourActuel].colonne = -1; 
    }
    else { 
        heros[tourActuel].ligne = TAILLE_PLATEAU / 2; 
        heros[tourActuel].colonne = TAILLE_PLATEAU; 
    }

    // tt le plateau est rechaché
    for(int l = 0; l < TAILLE_PLATEAU; l++) {
        for(int c = 0; c < TAILLE_PLATEAU; c++) {
            grille[l][c].estCachee = 1;
        }
    }
}
// Renvoie 1 si le joueur est bloqué (plus aucune case cachée accessible) sinon 0
int estBloque(Case grille[TAILLE_PLATEAU][TAILLE_PLATEAU], int ligne, int colonne) {
    // si le joueur n'est pas encore sur le plateau il n'est pas bloqué car impossible
    if (ligne < 0 || ligne >= TAILLE_PLATEAU || colonne < 0 || colonne >= TAILLE_PLATEAU) {
        return 0;
    }

    // on vérifie les 4 directions, s'il y a au moins UNE CASE cachée = il n'est pas bloqué.
    if (ligne > 0 && grille[ligne - 1][colonne].estCachee == 1) return 0; // Haut
    if (ligne < TAILLE_PLATEAU - 1 && grille[ligne + 1][colonne].estCachee == 1) return 0; // Bas
    if (colonne > 0 && grille[ligne][colonne - 1].estCachee == 1) return 0; // Gauche
    if (colonne < TAILLE_PLATEAU - 1 && grille[ligne][colonne + 1].estCachee == 1) return 0; // Droite

    // Si on arrive ici, c'est qu'aucune case n'est cachée
    return 1;
}
