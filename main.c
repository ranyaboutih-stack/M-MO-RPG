#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif
#include "menu.h"
#include "structure.h"
#include "plateau.h"
#include "logique.h"
#include "score.h"
 
// Vide le buffer clavier après chaque scanf pour éviter les boucles infinies
void videScanf() {
    char c;
    while ((c = getchar()) != '\n' && c != EOF);
}
 
// Lance une partie complète et retourne le nom du gagnant
void lancerPartie() {
    time_t debut = time(NULL);
 
    #ifdef _WIN32
    SetConsoleOutputCP(65001); // Force l'UTF-8 en tout premier pour les emojis
    #endif
 
    afficherHistorique();
 
    int nbJoueurs;
    int s;
 
    // --- ETAPE 1 : CHOIX DU NOMBRE DE JOUEURS ---
    do {
        printf("Combien d'aventuriers entrent dans le donjon ? (%d a %d) : ", NB_JOUEURS_MIN, NB_JOUEURS_MAX);
        s = scanf("%d", &nbJoueurs);
        videScanf();
        if(s != 1 || nbJoueurs < NB_JOUEURS_MIN || nbJoueurs > NB_JOUEURS_MAX) {
            printf("Erreur : entrez un chiffre entre %d et %d.\n", NB_JOUEURS_MIN, NB_JOUEURS_MAX);
            nbJoueurs = 0;
        }
    } while (nbJoueurs < NB_JOUEURS_MIN || nbJoueurs > NB_JOUEURS_MAX);
 
    // --- ETAPE 2 : CREATION DE L'EQUIPE ---
    Joueur mesHeros[NB_JOUEURS_MAX];
 
    // Positions de départ symétriques autour du plateau 5x5
    int lignesDepart[NB_JOUEURS_MAX]   = {-1, TAILLE_PLATEAU, 2, 2};
    int colonnesDepart[NB_JOUEURS_MAX] = {2, 2, -1, TAILLE_PLATEAU};
 
    for(int i = 0; i < nbJoueurs; i++){
        printf("\nJoueur %d, quel est ton pseudo ? : ", i+1);
        scanf("%s", mesHeros[i].pseudo);
        videScanf();
 
        mesHeros[i].armeAntiqueTrouvee = 0;
        mesHeros[i].tresorTrouve       = 0;
        mesHeros[i].peutTeleporter     = 0;
        mesHeros[i].ligne              = lignesDepart[i];
        mesHeros[i].colonne            = colonnesDepart[i];
    }
 
    printf("\n--- L'equipe est prete ! Le jeu commence ! ---\n");
    printf("\n🛡️ RAPPEL DES MISSIONS :\n");
 
    char *nomsArmes[NB_JOUEURS_MAX]    = {"Epee de feu [🗡️]", "Baton de controle [🪄]", "Grimoire [📖]", "Dague de sommeil [🔪]"};
    char *nomsClasses[NB_JOUEURS_MAX]  = {"Guerrier", "Ranger", "Magicien", "Voleur"};
    char *armesRecherchees[NB_JOUEURS_MAX] = {"epee_feu", "baton_controle", "grimoire", "dague_sommeil"};
 
    for(int i = 0; i < nbJoueurs; i++) {
        printf("- %s (%s) cherche %s\n", mesHeros[i].pseudo, nomsClasses[i], nomsArmes[i]);
    }
    printf("N'oubliez pas de trouver au moins un Tresor [💰] !\n\n");
 
    // --- ETAPE 3 : INITIALISATION DE LA GRILLE ---
    Case laGrille[TAILLE_PLATEAU][TAILLE_PLATEAU];
    initialisation(laGrille);
    afficherMenuAccueil();
 
    int jeuTermine = 0;
    int tourActuel = 0;
 
    // --- ETAPE 4 : BOUCLE PRINCIPALE DU JEU ---
    while (jeuTermine == 0){
        int finDeTour = 0;
 
        printf("\n====================================\n");
        printf(" C'est au tour de %s !\n", mesHeros[tourActuel].pseudo);
        printf("====================================\n");
 
        mesHeros[tourActuel].armeActive = choisirArme();
        printf("%s s'equipe de l'arme n°%d...\n", mesHeros[tourActuel].pseudo, mesHeros[tourActuel].armeActive);
 
        afficherPlateau(laGrille, mesHeros[tourActuel]);
 
        int direction = 0;
        int vientDeSeTeleporter = 0;
 
        // CAS SPECIAL : Teleportation via portail
        if (mesHeros[tourActuel].peutTeleporter == 1) {
            int l_temp, c_temp;
            int s_l, s_c;
            printf("\n🌀 OU VEUX-TU TE TELEPORTER ? (Cases cachees uniquement)\n");
            do {
                printf("Ligne (0-%d) : ", TAILLE_PLATEAU - 1);
                s_l = scanf("%d", &l_temp); videScanf();
                printf("Colonne (0-%d) : ", TAILLE_PLATEAU - 1);
                s_c = scanf("%d", &c_temp); videScanf();
                if (s_l != 1 || s_c != 1 || l_temp < 0 || l_temp >= TAILLE_PLATEAU || c_temp < 0 || c_temp >= TAILLE_PLATEAU) {
                    printf("🚫 Erreur : entrez des chiffres entre 0 et %d !\n", TAILLE_PLATEAU - 1);
                    l_temp = -1;
                } else if (laGrille[l_temp][c_temp].estCachee == 0) {
                    printf("🚫 Cette case est deja revelee, choisis-en une cachee !\n");
                }
            } while (s_l != 1 || s_c != 1 || l_temp < 0 || l_temp >= TAILLE_PLATEAU || c_temp < 0 || c_temp >= TAILLE_PLATEAU || laGrille[l_temp][c_temp].estCachee == 0);
 
            mesHeros[tourActuel].ligne = l_temp;
            mesHeros[tourActuel].colonne = c_temp;
            mesHeros[tourActuel].peutTeleporter = 0;
            vientDeSeTeleporter = 1;
        }
 
        // CAS NORMAL : Deplacement a pied
        if (vientDeSeTeleporter == 0) {
            int mouvementValide = 0;
            do {
                if (mesHeros[tourActuel].ligne == -1) {
                    printf("\n%s est au Nord. Entree automatique vers le Bas.\n", mesHeros[tourActuel].pseudo);
                    direction = 2;
                } else if (mesHeros[tourActuel].ligne == TAILLE_PLATEAU) {
                    printf("\n%s est au Sud. Entree automatique vers le Haut.\n", mesHeros[tourActuel].pseudo);
                    direction = 1;
                } else if (mesHeros[tourActuel].colonne == -1) {
                    printf("\n%s est a l'Ouest. Entree automatique vers la Droite.\n", mesHeros[tourActuel].pseudo);
                    direction = 4;
                } else if (mesHeros[tourActuel].colonne == TAILLE_PLATEAU) {
                    printf("\n%s est a l'Est. Entree automatique vers la Gauche.\n", mesHeros[tourActuel].pseudo);
                    direction = 3;
                } else {
                    printf("\n--- OU VEUX-TU ALLER ? ---\n");
                    printf("1: Haut ^ | 2: Bas v | 3: Gauche < | 4: Droite >\n");
                    printf("0: Sauvegarder et quitter\n");
                    printf("Ton choix : ");
                    int choix;
                    int check = scanf("%d", &choix);
                    videScanf();
                    if (check != 1)     { direction = -1; }
                    else if (choix == 0){ 
                        printf("Sauvegarde en cours...\n");
                        sauvegarderScores(mesHeros, nbJoueurs, "Aucun");
                        printf("Partie sauvegardee. A bientot !\n");
                        return;
                    } else { direction = choix; }
                }
 
                if(direction == 1){ // Haut
                    if(mesHeros[tourActuel].ligne > 0 || mesHeros[tourActuel].ligne == TAILLE_PLATEAU) {
                        mesHeros[tourActuel].ligne--; mouvementValide = 1;
                    } else { printf("🛑 Impossible ! Il y a un mur au Nord.\n"); }
                } else if(direction == 2){ // Bas
                    if(mesHeros[tourActuel].ligne < TAILLE_PLATEAU - 1 || mesHeros[tourActuel].ligne == -1) {
                        mesHeros[tourActuel].ligne++; mouvementValide = 1;
                    } else { printf("🛑 Impossible ! Il y a un mur au Sud.\n"); }
                } else if(direction == 3){ // Gauche
                    if(mesHeros[tourActuel].colonne > 0 || mesHeros[tourActuel].colonne == TAILLE_PLATEAU) {
                        mesHeros[tourActuel].colonne--; mouvementValide = 1;
                    } else { printf("🛑 Impossible ! Il y a un mur a l'Ouest.\n"); }
                } else if(direction == 4){ // Droite
                    if(mesHeros[tourActuel].colonne < TAILLE_PLATEAU - 1 || mesHeros[tourActuel].colonne == -1) {
                        mesHeros[tourActuel].colonne++; mouvementValide = 1;
                    } else { printf("🛑 Impossible ! Il y a un mur a l'Est.\n"); }
                } else { printf("🚫 Direction inconnue. Choisis 1, 2, 3 ou 4.\n"); }
            } while (mouvementValide == 0);
        }
 
        if (vientDeSeTeleporter == 1) {
            printf("✨ %s apparait magiquement sur la nouvelle case !\n", mesHeros[tourActuel].pseudo);
        } else {
            printf("👣 %s avance d'une case...\n", mesHeros[tourActuel].pseudo);
        }
 
        // --- ETAPE 5 : RESOLUTION DES ACTIONS SUR LA CASE ---
        if (mesHeros[tourActuel].ligne >= 0 && mesHeros[tourActuel].ligne < TAILLE_PLATEAU &&
            mesHeros[tourActuel].colonne >= 0 && mesHeros[tourActuel].colonne < TAILLE_PLATEAU) {
 
            laGrille[mesHeros[tourActuel].ligne][mesHeros[tourActuel].colonne].estCachee = 0;
            afficherPlateau(laGrille, mesHeros[tourActuel]);
 
            char *typeCase = laGrille[mesHeros[tourActuel].ligne][mesHeros[tourActuel].colonne].typeContenu;
 
            // ACTION A : MONSTRE
            if (strcmp(typeCase, "basilic") == 0 || strcmp(typeCase, "zombie") == 0 ||
                strcmp(typeCase, "troll") == 0   || strcmp(typeCase, "harpie") == 0) {
 
                printf("😱 OH NON ! Un monstre se cache ici !\n");
                int aGagne = resoudreCombat(typeCase, mesHeros[tourActuel].armeActive);
 
                if(aGagne == 1){
                    printf("⚔️ BRAVO ! Tu as vaincu le %s !\n", typeCase);
                    strcpy(laGrille[mesHeros[tourActuel].ligne][mesHeros[tourActuel].colonne].typeContenu, "estvide");
                } else {
                    printf("☠️ AIE ! Ton arme est inefficace. Tu es mort...\n");
                    mesHeros[tourActuel].ligne   = lignesDepart[tourActuel];
                    mesHeros[tourActuel].colonne = colonnesDepart[tourActuel];
                    printf("🌫️ Le brouillard recouvre le labyrinthe...\n");
                    for(int l = 0; l < TAILLE_PLATEAU; l++)
                        for(int c = 0; c < TAILLE_PLATEAU; c++)
                            laGrille[l][c].estCachee = 1;
                }
                finDeTour = 1;
            }
            // ACTION B : TRESOR
            else if(strcmp(typeCase, "tresor") == 0) {
                printf("💰 INCROYABLE ! %s a trouve le coffre au tresor !\n", mesHeros[tourActuel].pseudo);
                mesHeros[tourActuel].tresorTrouve = 1;
                if(mesHeros[tourActuel].armeAntiqueTrouvee == 1){
                    printf("🏆 VICTOIRE ! %s possede son arme ET un tresor !\n", mesHeros[tourActuel].pseudo);
                    jeuTermine = 1;
                } else { printf("Il te manque encore ton arme antique !\n"); }
                finDeTour = 1;
            }
            // ACTION C : ARME ANTIQUE
            else if(strcmp(typeCase, "epee_feu") == 0 || strcmp(typeCase, "baton_controle") == 0 ||
                    strcmp(typeCase, "grimoire") == 0  || strcmp(typeCase, "dague_sommeil") == 0) {
 
                if (strcmp(typeCase, armesRecherchees[tourActuel]) == 0) {
                    printf("✨ MAGNIFIQUE ! %s a trouve son arme antique !\n", mesHeros[tourActuel].pseudo);
                    mesHeros[tourActuel].armeAntiqueTrouvee = 1;
                    if (mesHeros[tourActuel].tresorTrouve == 1) {
                        printf("🏆 VICTOIRE TOTALE ! %s a tout trouve !\n", mesHeros[tourActuel].pseudo);
                        jeuTermine = 1;
                    } else { printf("Il te manque encore un tresor !\n"); }
                } else { printf("Dommage, c'est l'arme d'un autre aventurier...\n"); }
                finDeTour = 1;
            }
            // ACTION D : PORTAIL
            else if(strcmp(typeCase, "portail") == 0) {
                printf("🌀 PORTAIL MAGIQUE ! Tu peux te teleporter au prochain tour !\n");
                mesHeros[tourActuel].peutTeleporter = 1;
                finDeTour = 1;
            }
            // ACTION E : TOTEM
            else if(strcmp(typeCase, "totem") == 0) {
                executerTotem(laGrille, mesHeros, tourActuel);
                finDeTour = 1;
            }
            // ACTION F : CASE VIDE
            else {
                printf("Ouf, la voie est libre.\n");
                finDeTour = 1;
            }
        } else {
            finDeTour = 0; // Joueur encore dehors, son tour continue
        }
 
        // --- CHANGEMENT DE JOUEUR ---
        if (jeuTermine == 0 && finDeTour == 1) {
            tourActuel = (tourActuel + 1) % nbJoueurs;
        }
    }
 
    // --- ETAPE 6 : FIN DE PARTIE ---
    printf("\n--- TOUTES LES CARTES SONT REVELEES ! ---\n");
    for(int l = 0; l < TAILLE_PLATEAU; l++)
        for(int c = 0; c < TAILLE_PLATEAU; c++)
            laGrille[l][c].estCachee = 0;
 
    afficherPlateau(laGrille, mesHeros[0]);
    printf("\n🏆 Bravo a %s ! --- FIN DE LA PARTIE ---\n", mesHeros[tourActuel].pseudo);
 
    time_t fin = time(NULL);
    double duree = difftime(fin, debut);
    int minutes  = (int)duree / 60;
    int secondes = (int)duree % 60;
    printf("\n⏱️ Temps de la manche : %d min %d sec.\n", minutes, secondes);
 
    sauvegarderScores(mesHeros, nbJoueurs, mesHeros[tourActuel].pseudo);
 
    // --- ETAPE 7 : OPTION REJOUER ---
    int choixRejouer = 0;
    int checkRejouer;
    do {
        printf("\n--- QUE VOULEZ-VOUS FAIRE ? ---\n");
        printf("1. Rejouer avec les memes joueurs\n");
        printf("2. Retour au menu principal (nouvelle partie)\n");
        printf("3. Quitter le jeu\n");
        printf("Votre choix : ");
        checkRejouer = scanf("%d", &choixRejouer);
        videScanf();
        if(checkRejouer != 1 || choixRejouer < 1 || choixRejouer > 3) {
            printf("🚫 Choix invalide, entrez 1, 2 ou 3.\n");
            choixRejouer = 0;
        }
    } while(choixRejouer < 1 || choixRejouer > 3);
 
    if(choixRejouer == 1) {
        lancerPartie(); // Rejouer avec les memes joueurs (recursif)
    } else if(choixRejouer == 2) {
        lancerPartie(); // Nouvelle partie depuis le menu
    }
    // choixRejouer == 3 : on sort naturellement
}
 
int main(){
    #ifdef _WIN32
    SetConsoleOutputCP(65001); // Force l'UTF-8 en tout premier
    #endif
 
    afficherMenuAccueil();
    lancerPartie();
 
    printf("\nMerci d'avoir joue a CY-MEMO-RPG ! A bientot !\n");
    return 0;
}