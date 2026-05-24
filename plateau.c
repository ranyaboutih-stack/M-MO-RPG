#include <stdio.h>
#include <string.h>  // pour strcpy, strcmp
#include <stdlib.h>  // pour srand(), rand(), system()
#include <time.h>    // pour time()
#ifdef _WIN32
#include <windows.h> // SetConsoleOutputCP — uniquement sur Windows
#endif
#include "structure.h"
#include "plateau.h"
 
// Définition propre du nombre de cases en fonction de la taille du plateau
#define NB_CASES (TAILLE_PLATEAU * TAILLE_PLATEAU)

// ============================================================
// initialisation : mélange et place les objets sur la grille
// ============================================================
void initialisation(Case grille[TAILLE_PLATEAU][TAILLE_PLATEAU]) {
 
    // Liste des contenus à répartir aléatoirement (Adapté pour 5x5 = 25 cases)
    char *objets[25] = { // On laisse 25 ici car le tableau a 25 éléments "en dur"
    "basilic", "zombie", "troll", "harpie",
    "basilic", "zombie", "troll", "harpie",
    "basilic", "zombie", "troll", "harpie",
    "basilic", "zombie", "troll", "harpie",
    "tresor", "tresor",
    "epee_feu", "baton_controle", "grimoire", "dague_sommeil",
    "portail", "totem", "totem"
    };
 
    // Mélange de Fisher-Yates pour garantir un ordre aléatoire parfait
    srand(time(NULL));
    for (int i = NB_CASES - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char *temp  = objets[i];
        objets[i]   = objets[j];
        objets[j]   = temp;
    }
 
    // Remplissage de la grille avec les objets mélangés
    int k = 0;
    for (int l = 0; l < TAILLE_PLATEAU; l++) {
        for (int c = 0; c < TAILLE_PLATEAU; c++) {
            strcpy(grille[l][c].typeContenu, objets[k]);
            grille[l][c].estCachee = 1; // Tout est caché au départ (le brouillard)
            k++;
        }
    }
}
 
// ============================================================
// afficherPlateau : affiche la grille et la position du joueur
// ============================================================
void afficherPlateau(Case grille[TAILLE_PLATEAU][TAILLE_PLATEAU], Joueur jActuel) {
 
    // Nettoyage de l'écran (adapté Windows / Linux pour plus de propreté)
    #ifdef _WIN32
        system("cls");
        SetConsoleOutputCP(65001); // Force l'UTF-8 après le cls sur Windows
    #else
        system("clear");
    #endif
 
    // En-tête du tour
    printf("\n====================================\n");
    printf("   TOUR DE : %s\n", jActuel.pseudo);
    printf("====================================\n\n");
 
    // Numéros de colonnes pour aider les joueurs à se repérer
    printf("     ");
    for (int c = 0; c < TAILLE_PLATEAU; c++) printf("  %d  ", c);
    printf("\n     ");
    for (int c = 0; c < TAILLE_PLATEAU; c++) printf("-----");
    printf("\n");
 
    for (int l = 0; l < TAILLE_PLATEAU; l++) {
        printf("  %d |", l); // Numéro de ligne à gauche
 
        for (int c = 0; c < TAILLE_PLATEAU; c++) {
 
            // CAS 1 : Le joueur est sur cette case → lettre de son pseudo en vert gras
            if (jActuel.ligne == l && jActuel.colonne == c) {
                printf(" \033[1;32m[%c]\033[0m ", jActuel.pseudo[0]);
            }
            // CAS 2 : Case déjà révélée → on affiche son contenu (Émojis)
            else if (grille[l][c].estCachee == 0) {
 
                // Trésors
                if      (strcmp(grille[l][c].typeContenu, "tresor")        == 0) printf(" [💰] ");
 
                // Monstres
                else if (strcmp(grille[l][c].typeContenu, "zombie")        == 0) printf(" [🧟] ");
                else if (strcmp(grille[l][c].typeContenu, "basilic")       == 0) printf(" [🐍] ");
                else if (strcmp(grille[l][c].typeContenu, "troll")         == 0) printf(" [👹] ");
                else if (strcmp(grille[l][c].typeContenu, "harpie")        == 0) printf(" [🦅] ");
 
                // Armes antiques (Correction du Bâton pour coller au main.c)
                else if (strcmp(grille[l][c].typeContenu, "epee_feu")      == 0) printf(" [🗡️] ");
                else if (strcmp(grille[l][c].typeContenu, "baton_controle")== 0) printf(" [⚡] ");
                else if (strcmp(grille[l][c].typeContenu, "grimoire")      == 0) printf(" [📖] ");
                else if (strcmp(grille[l][c].typeContenu, "dague_sommeil") == 0) printf(" [🔪] ");
 
                // Objets magiques
                else if (strcmp(grille[l][c].typeContenu, "portail")       == 0) printf(" [🌀] ");
                else if (strcmp(grille[l][c].typeContenu, "totem")         == 0) printf(" [🗿] ");
 
                // Case vide (Pour le côté sécurité/défensif)
                else if (strcmp(grille[l][c].typeContenu, "estvide")       == 0) printf(" [   ] ");
            }
            // CAS 3 : Case encore cachée → brouillard en gris
            else {
                printf(" \033[90m[🎴]\033[0m ");
            }
        }
        printf("\n");
    }
    printf("\n");
}