#include <stdio.h>
#include <string.h>  // pour strcpy, strcmp
#include <stdlib.h>  // pour srand(), rand(), system()
#include <time.h>    // pour time()
#ifdef _WIN32
#include <windows.h> // SetConsoleOutputCP — que sur windows
#endif
#include "structure.h"
#include "plateau.h"
 
// def propre du nombre de cases en fonction de la taille du plateau
#define NB_CASES (TAILLE_PLATEAU * TAILLE_PLATEAU)

// initialisation : melange et place les objets sur la grille

void initialisation(Case grille[TAILLE_PLATEAU][TAILLE_PLATEAU]) {
 
    // Liste des contenus à répartir aléatoirement (Adapté pour 5x5 = 25 cases)
    char *objets[NB_CASES] = { // on laisse 25 ici car le tableau a 25 éléments
    "basilic", "zombie", "troll", "harpie",
    "basilic", "zombie", "troll", "harpie",
    "basilic", "zombie", "troll", "harpie",
    "basilic", "zombie", "troll", "harpie",
    "tresor", "tresor",
    "epee_feu", "baton_controle", "grimoire", "dague_sommeil",
    "portail", "totem", "totem"
    };
 
    // mélange de Fisher-Yates pour garantir un ordre aléatoire parfait
    srand(time(NULL));
    for (int i = NB_CASES - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char *temp  = objets[i];
        objets[i]   = objets[j];
        objets[j]   = temp;
    }
 
    // Remplissage de la grille avec les objets mélanger
    int k = 0;
    for (int l = 0; l < TAILLE_PLATEAU; l++) {
        for (int c = 0; c < TAILLE_PLATEAU; c++) {
            strcpy(grille[l][c].typeContenu, objets[k]);
            grille[l][c].estCachee = 1; // tout est caché au départ (brouillard)
            k++;
        }
    }
}
 
// afficherPlateau : affiche la grille et la position du joueur
void afficherPlateau(Case grille[TAILLE_PLATEAU][TAILLE_PLATEAU], Joueur jActuel, Joueur heros[], int nbJoueurs) {
    #ifdef _WIN32
        system("cls");
        SetConsoleOutputCP(65001); 
    #else
        system("clear");
    #endif
 
    printf("\n========================================\n");
    printf("       TOUR DE : %s\n", jActuel.pseudo);
    printf("========================================\n\n");
 
    // Bordure haute du plateau (on a retiré les chiffres 0 1 2 3 4)
    printf("  +------+------+------+------+------+\n");
 
    for (int l = 0; l < TAILLE_PLATEAU; l++) {
        // Bordure gauche (parfaitement alignée avec le '+' du dessus)
        printf("  |"); 
 
        for (int c = 0; c < TAILLE_PLATEAU; c++) {
            // Le joueur est sur la case
            if (jActuel.ligne == l && jActuel.colonne == c) {
                // On met DEUX espaces à la fin car une lettre est plus fine qu'un emoji !
                printf(" \033[1;32m[%c]\033[0m  |", jActuel.pseudo[0]);
            }
            // Les cases révélées
            else if (grille[l][c].estCachee == 0) {
                if      (strcmp(grille[l][c].typeContenu, "tresor")         == 0) printf(" [💰] |");
                else if (strcmp(grille[l][c].typeContenu, "zombie")         == 0) printf(" [🧟] |");
                else if (strcmp(grille[l][c].typeContenu, "basilic")        == 0) printf(" [🐍] |");
                else if (strcmp(grille[l][c].typeContenu, "troll")          == 0) printf(" [👹] |");
                else if (strcmp(grille[l][c].typeContenu, "harpie")         == 0) printf(" [🦅] |");
                else if (strcmp(grille[l][c].typeContenu, "epee_feu")       == 0) printf(" [🗡️] |");
                else if (strcmp(grille[l][c].typeContenu, "baton_controle") == 0) printf(" [🦯] |");
                else if (strcmp(grille[l][c].typeContenu, "grimoire")       == 0) printf(" [📖] |");
                else if (strcmp(grille[l][c].typeContenu, "dague_sommeil")  == 0) printf(" [🔪] |");
                else if (strcmp(grille[l][c].typeContenu, "portail")        == 0) printf(" [🌀] |");
                else if (strcmp(grille[l][c].typeContenu, "totem")          == 0) printf(" [🗿] |");
                else if (strcmp(grille[l][c].typeContenu, "estvide")        == 0) printf(" [  ] |"); // On met 2 espaces pour simuler la largeur d'un emoji
            }
            // Brouillard de guerre
            else {
                printf(" \033[90m[🎴]\033[0m |");
            }
        }
        // Bordure 
        printf("\n  +------+------+------+------+------+\n");

    }
    printf("\n  --- AVENTURIERS ---\n");
    for (int i = 0; i < nbJoueurs; i++) {
        printf("  👤 %-10s | Arme: %s | Tresor: %s\n",
            heros[i].pseudo,
            heros[i].armeAntiqueTrouvee ? "\033[32m✅\033[0m" : "\033[31m❌\033[0m",
            heros[i].tresorTrouve       ? "\033[32m✅\033[0m" : "\033[31m❌\033[0m");
    }
    printf("  --------------------\n\n");
}

