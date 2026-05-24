#include <stdio.h>
#include <string.h>
#include "score.h"
#include "structure.h"

typedef struct {
    char pseudo[50];
    int parties;
    int victoires;
} Historique;

// Affiche les scores au début du jeu
void afficherHistorique() {
    FILE *f = fopen("score.txt", "r");
    if (f == NULL) return; 

    printf("\n--- HISTORIQUE DES AVENTURIERS ---\n");
    char nom[50];
    int p, v;
    while (fscanf(f, "%s %d %d", nom, &p, &v) == 3) {
        printf("Joueur: %-10s | Parties: %d | Victoires: %d\n", nom, p, v);
    }
    printf("------------------------------------\n");
    fclose(f);
}

// Sauvegarde à la fin
void sauvegarderScores(Joueur heros[], int nbJoueurs, char pseudoGagnant[], int aAbandonne) {
    Historique tousLesScores[100];
    int nbInscrits = 0;

    FILE *fichier = fopen("score.txt", "r");
    if(fichier != NULL) {
        while (fscanf(fichier, "%s %d %d", tousLesScores[nbInscrits].pseudo, &tousLesScores[nbInscrits].parties, &tousLesScores[nbInscrits].victoires) == 3) {
            nbInscrits++;
        }
        fclose(fichier);
    }

    for(int i = 0 ; i < nbJoueurs ; i++) {
        int joueurConnu = 0;
        for(int j = 0 ; j < nbInscrits ; j++) {
            if (strcmp(heros[i].pseudo, tousLesScores[j].pseudo) == 0) {
                tousLesScores[j].parties += 1;
                
                // --- NOUVELLE LOGIQUE DE VICTOIRE ---
                if (aAbandonne == 1) {
                    // Si abandon, tous les autres gagnent
                    if (strcmp(heros[i].pseudo, pseudoGagnant) != 0) tousLesScores[j].victoires += 1;
                } else {
                    // Si victoire normale, seul le gagnant gagne
                    if (strcmp(heros[i].pseudo, pseudoGagnant) == 0) tousLesScores[j].victoires += 1;
                }
                
                joueurConnu = 1;
                break;
            }
        }
        if(joueurConnu == 0 && nbInscrits < 100) {
            strcpy(tousLesScores[nbInscrits].pseudo, heros[i].pseudo);
            tousLesScores[nbInscrits].parties = 1;
            
            // --- NOUVELLE LOGIQUE POUR LES NOUVEAUX JOUEURS ---
            int v = 0;
            if (aAbandonne == 1 && strcmp(heros[i].pseudo, pseudoGagnant) != 0) v = 1;
            else if (aAbandonne == 0 && strcmp(heros[i].pseudo, pseudoGagnant) == 0) v = 1;
            
            tousLesScores[nbInscrits].victoires = v;
            nbInscrits++;
        }
    }

    fichier = fopen("score.txt", "w");
    if(fichier != NULL) {
        for(int i = 0; i < nbInscrits; i++) {
            fprintf(fichier, "%s %d %d\n", tousLesScores[i].pseudo, tousLesScores[i].parties, tousLesScores[i].victoires);
        }
        fclose(fichier);
    }
}