#include <stdio.h> 
#include "structure.h"
#include "menu.h" 

void afficherMenuAccueil(){
    printf("\033[35m ----------------------- BIENVENUE DANS CY-MEMO-RPG -------------------------\033[0m\n\n") ; 
}

int choisirArme() { 
    int choix = 0;
    int retourScanf; 

    do {
        printf("\nQuelle arme choisis-tu pour avancer ?\n"); 
        printf("1. Bouclier\n2. Torche\n3. Hache\n4. Arc\n"); 
        printf("Ton choix (tape un chiffre de 1 a 4): "); 
        
        // On récupère le retour de scanf pour savoir s'il a réussi à lire un chiffre
        retourScanf = scanf("%d", &choix); 

        // Si l'utilisateur a tapé une lettre, retourScanf sera 0
        if (retourScanf != 1) {
            printf("🚫 ERREUR : Tu dois entrer un CHIFFRE !\n");
            // Important : on vide le buffer pour enlever la mauvaise saisie
            while(getchar() != '\n'); 
            choix = 0; // On force la boucle à continuer
        } 
        else if (choix < 1 || choix > 4) {
            printf("🚫 ERREUR : Le chiffre doit être entre 1 et 4 !\n");
        }
    } while (choix < 1 || choix > 4); 
    
    return choix; 
}

int choisirAction(){
    int choix = 0 ; 

    do {
        printf(" -------- C EST TON TOUR --------\n"); 
        printf("tu veux faire quoi ?\n");
        printf("1. me deplacer \n"); 
        printf("2. combattre \n"); 
        printf("3. quitter le jeu \n");
        printf("Ton choix (tape 1, 2 ou 3) :  ");

        scanf("%d", &choix); 

        if(choix < 1 || choix >3 ){
            printf("ERREURs 404 veuiller taper 1, 2 ou 3 ");

        }
    }while(choix <1 || choix>3) ; 

    return choix ; 
}

