#include <stdio.h> 
#include "structure.h"
#include "menu.h" 

void afficherMenuAccueil() {
    // le code \033[35m met le texte en violet, et \033[0m remet la couleur par défaut
    printf("\033[35m ----------------------- BIENVENUE DANS CY-MEMO-RPG -------------------------\033[0m\n\n"); 
}

int choisirArme() { 
    int choix = 0;
    int retourScanf; 

    do {
        printf("\nQuelle arme choisis-tu pour avancer ?\n"); 
        printf("1. Bouclier\n2. Torche\n3. Hache\n4. Arc\n"); 
        printf("0. Abandonner et quitter\n");  
        printf("Ton choix (tape un chiffre de 0 a 4): "); 
        
        // on récup le retour de scanf pour savoir s'il a réussi à lire un chiffre
        retourScanf = scanf("%d", &choix); 

        // si l'utilisateur a tapé une lettre, retourScanf sera 0
        if (retourScanf != 1) {
            printf("🚫 ERREUR : Tu dois entrer un CHIFFRE !\n");
            // on vide le buffer pour enlever la mauvaise saisie (important)
            while(getchar() != '\n'); 
            choix = -1; //  force la boucle à continuer
        } 
        else if (choix < 0 || choix > 4) {
            printf("🚫 ERREUR : Le chiffre doit etre entre 0 et 4 !\n");
        }
    }while (choix < 0 || choix > 4);
    
    return choix; 
}

