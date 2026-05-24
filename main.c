
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h> // Indispensable pour afficher les émojis sur les consoles Windows
#endif
#include "menu.h"
#include "structure.h"
#include "plateau.h"
#include "logique.h"
#include "score.h"

// Petite fonction pratique pour vider le clavier et éviter que les scanf partent en vrille
void videScanf() {
    char c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Fonction principale qui gère tout le déroulement d'une partie
void lancerPartie() {
    time_t debut = time(NULL); // On lance le chrono pour les stats de fin

    #ifdef _WIN32
    SetConsoleOutputCP(65001); // On force Windows à comprendre l'UTF-8 (pour nos beaux émojis)
    #endif

    afficherHistorique();

    int nbJoueurs;
    int s;

    // --- ETAPE 1 : MENU ET CHOIX DES JOUEURS ---
    do {
        printf("Combien d'aventuriers entrent dans le donjon ? (2 a 4) : ");
        s = scanf("%d", &nbJoueurs);
        videScanf();
        if(s != 1 || nbJoueurs < 2 || nbJoueurs > 4) {
            printf("Erreur : il faut taper un chiffre entre 2 et 4.\n");
            nbJoueurs = 0;
        }
    } while (nbJoueurs < 2 || nbJoueurs > 4);

    // --- ETAPE 2 : CREATION DE L'EQUIPE ---
    Joueur mesHeros[4]; // Tableau qui va contenir nos joueurs

    // Positions de départ (les 4 bords du plateau)
    int lignesDepart[4]   = {-1, TAILLE_PLATEAU, 2, 2};
    int colonnesDepart[4] = {2, 2, -1, TAILLE_PLATEAU};

    for(int i = 0; i < nbJoueurs; i++){
        printf("\nJoueur %d, quel est ton pseudo ? : ", i+1);
        scanf("%s", mesHeros[i].pseudo);
        videScanf();

        // On initialise l'inventaire du joueur à zéro
        mesHeros[i].armeAntiqueTrouvee = 0;
        mesHeros[i].tresorTrouve       = 0;
        mesHeros[i].peutTeleporter     = 0;
        mesHeros[i].ligne              = lignesDepart[i];
        mesHeros[i].colonne            = colonnesDepart[i];
    }

    printf("\n--- L'equipe est prete ! Le jeu commence ! ---\n");
    
    // Explication des quêtes de chacun
    char *nomsArmes[4]       = {"Epee de feu [🗡️]", "Baton de controle [⚡]", "Grimoire [📖]", "Dague de sommeil [🔪]"};
    char *nomsClasses[4]     = {"Guerrier", "Ranger", "Magicien", "Voleur"};
    char *armesRecherchees[4]= {"epee_feu", "baton_controle", "grimoire", "dague_sommeil"};

    printf("\n🛡️ RAPPEL DES MISSIONS :\n");
    for(int i = 0; i < nbJoueurs; i++) {
        printf("- %s (%s) cherche %s\n", mesHeros[i].pseudo, nomsClasses[i], nomsArmes[i]);
    }
    printf("Objectif de victoire : Trouver son arme antique + au moins un Tresor [💰] !\n\n");

    // --- ETAPE 3 : PREPARATION DU PLATEAU ---
    Case laGrille[TAILLE_PLATEAU][TAILLE_PLATEAU];
    initialisation(laGrille);
    afficherMenuAccueil();

    int jeuTermine = 0;
    int tourActuel = 0; // On commence par le Joueur 1 (indice 0)

    // --- ETAPE 4 : LA BOUCLE DU JEU ---
    // Cette boucle tourne tant que personne n'a gagné
    while (jeuTermine == 0) {
        int finDeTour = 0; // Par défaut, le tour du joueur continue !

        printf("\n====================================\n");
        printf(" C'est au tour de %s !\n", mesHeros[tourActuel].pseudo);
        printf("====================================\n");

        // Le joueur choisit avec quelle arme il avance
        mesHeros[tourActuel].armeActive = choisirArme();
        printf("%s s'equipe de l'arme n°%d...\n", mesHeros[tourActuel].pseudo, mesHeros[tourActuel].armeActive);

        afficherPlateau(laGrille, mesHeros[tourActuel]);

        int direction = 0;
        int vientDeSeTeleporter = 0;

        // --- CAS PARTICULIER : LE PORTAIL MAGIQUE ---
        if (mesHeros[tourActuel].peutTeleporter == 1) {
            int l_temp, c_temp;
            int s_l, s_c;
            printf("\n🌀 OU VEUX-TU TE TELEPORTER ? (Choisis une case encore cachee)\n");
            do {
                printf("Ligne (0-%d) : ", TAILLE_PLATEAU - 1);
                s_l = scanf("%d", &l_temp); videScanf();
                printf("Colonne (0-%d) : ", TAILLE_PLATEAU - 1);
                s_c = scanf("%d", &c_temp); videScanf();
                
                if (s_l != 1 || s_c != 1 || l_temp < 0 || l_temp >= TAILLE_PLATEAU || c_temp < 0 || c_temp >= TAILLE_PLATEAU) {
                    printf("🚫 Erreur : entre des coordonnees valides !\n");
                    l_temp = -1; // Pour forcer à recommencer
                } else if (laGrille[l_temp][c_temp].estCachee == 0) {
                    printf("🚫 Trop facile ! Cette case est deja revelee, choisis-en une cachee.\n");
                }
            } while (s_l != 1 || s_c != 1 || l_temp < 0 || l_temp >= TAILLE_PLATEAU || c_temp < 0 || c_temp >= TAILLE_PLATEAU || laGrille[l_temp][c_temp].estCachee == 0);

            mesHeros[tourActuel].ligne = l_temp;
            mesHeros[tourActuel].colonne = c_temp;
            mesHeros[tourActuel].peutTeleporter = 0; // Il a utilisé son portail
            vientDeSeTeleporter = 1;
        }

        // --- DEPLACEMENT NORMAL (S'il ne s'est pas téléporté) ---
        if (vientDeSeTeleporter == 0) {
            int mouvementValide = 0;
            do {
                // Si le joueur est encore en dehors du plateau, on le force à entrer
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
                    // Le joueur est sur le plateau, il choisit sa direction
                    printf("\n--- OU VEUX-TU ALLER ? ---\n");
                    printf("1: Haut ^ | 2: Bas v | 3: Gauche < | 4: Droite >\n");
                    printf("0: Sauvegarder et quitter\n");
                    printf("Ton choix : ");
                    
                    int choix;
                    int check = scanf("%d", &choix);
                    videScanf();
                    
                    if (check != 1) { 
                        direction = -1; 
                    } else if (choix == 0) { 
                        // Option de sauvegarde
                        printf("Sauvegarde en cours...\n");
                        sauvegarderScores(mesHeros, nbJoueurs, "Aucun");
                        printf("Partie sauvegardee. A bientot !\n");
                        return; // On quitte le jeu proprement
                    } else { 
                        direction = choix; 
                    }
                }

                // Vérification des murs (pour ne pas sortir du plateau)
                if(direction == 1){ // Haut
                    if(mesHeros[tourActuel].ligne > 0 || mesHeros[tourActuel].ligne == TAILLE_PLATEAU) {
                        mesHeros[tourActuel].ligne--; mouvementValide = 1;
                    } else { printf("🛑 Aie ! Tu te cognes contre le mur Nord.\n"); }
                } else if(direction == 2){ // Bas
                    if(mesHeros[tourActuel].ligne < TAILLE_PLATEAU - 1 || mesHeros[tourActuel].ligne == -1) {
                        mesHeros[tourActuel].ligne++; mouvementValide = 1;
                    } else { printf("🛑 Aie ! Tu te cognes contre le mur Sud.\n"); }
                } else if(direction == 3){ // Gauche
                    if(mesHeros[tourActuel].colonne > 0 || mesHeros[tourActuel].colonne == TAILLE_PLATEAU) {
                        mesHeros[tourActuel].colonne--; mouvementValide = 1;
                    } else { printf("🛑 Aie ! Tu te cognes contre le mur Ouest.\n"); }
                } else if(direction == 4){ // Droite
                    if(mesHeros[tourActuel].colonne < TAILLE_PLATEAU - 1 || mesHeros[tourActuel].colonne == -1) {
                        mesHeros[tourActuel].colonne++; mouvementValide = 1;
                    } else { printf("🛑 Aie ! Tu te cognes contre le mur Est.\n"); }
                } else { 
                    printf("🚫 Direction inconnue. Choisis 1, 2, 3 ou 4.\n"); 
                }
            } while (mouvementValide == 0);
        }

        if (vientDeSeTeleporter == 1) {
            printf("✨ %s apparait par magie sur sa nouvelle case !\n", mesHeros[tourActuel].pseudo);
        } else {
            printf("👣 %s avance d'une case...\n", mesHeros[tourActuel].pseudo);
        }
        Sleep(2000); // L'ordinateur fait une pause de 2000 millisecondes (2 secondes)

        // --- ETAPE 5 : ON DECOUVRE LA CASE ---
        // On vérifie que le joueur est bien DANS le plateau avant de révéler
        if (mesHeros[tourActuel].ligne >= 0 && mesHeros[tourActuel].ligne < TAILLE_PLATEAU &&
            mesHeros[tourActuel].colonne >= 0 && mesHeros[tourActuel].colonne < TAILLE_PLATEAU) {

            // On révèle la carte
            laGrille[mesHeros[tourActuel].ligne][mesHeros[tourActuel].colonne].estCachee = 0;
            afficherPlateau(laGrille, mesHeros[tourActuel]);

            char *typeCase = laGrille[mesHeros[tourActuel].ligne][mesHeros[tourActuel].colonne].typeContenu;

            // ⚔️ CAS 1 : C'EST UN MONSTRE
            if (strcmp(typeCase, "basilic") == 0 || strcmp(typeCase, "zombie") == 0 ||
                strcmp(typeCase, "troll") == 0   || strcmp(typeCase, "harpie") == 0) {

                printf("😱 OH NON ! Un monstre se cache ici !\n");
                // On fait appel à notre super fonction de combat
                int aGagne = resoudreCombat(typeCase, mesHeros[tourActuel].armeActive);

                if (aGagne == 1) {
                    printf("🎉 BRAVO ! Tu as repousse le %s ! (La carte reste en place)\n", typeCase);
                    // ON NE VIDE PLUS LA CASE ! Elle reste un monstre pour toujours.
                    finDeTour = 0; // Il a survécu, IL CONTINUE DE JOUER !
                } else {
                    printf("AIE ! Ton arme est inefficace. Tu es mort...\n");
                    // Punition : retour à la case départ
                    mesHeros[tourActuel].ligne   = lignesDepart[tourActuel];
                    mesHeros[tourActuel].colonne = colonnesDepart[tourActuel];
                    
                    printf(" Le brouillard magique recouvre le labyrinthe...\n");
                    // On cache toutes les cases du plateau pour le jeu de mémoire
                    for(int l = 0; l < TAILLE_PLATEAU; l++) {
                        for(int c = 0; c < TAILLE_PLATEAU; c++) {
                            laGrille[l][c].estCachee = 1;
                        }
                    }
                    finDeTour = 1; // IL EST MORT -> FIN DE SON TOUR, AU SUIVANT !
                }
            }
            // 💰 CAS 2 : C'EST UN TRESOR
            else if(strcmp(typeCase, "tresor") == 0) {
                printf("💰 JACKPOT ! %s a trouve un coffre au tresor !\n", mesHeros[tourActuel].pseudo);
                mesHeros[tourActuel].tresorTrouve = 1;
                
                // On vérifie s'il a aussi son arme (Condition de victoire)
                if(mesHeros[tourActuel].armeAntiqueTrouvee == 1){
                    printf("🏆 VICTOIRE ! %s possede son arme ET un tresor !\n", mesHeros[tourActuel].pseudo);
                    jeuTermine = 1;
                } else { 
                    printf("Garde-le precieusement, mais il te manque encore ton arme antique !\n"); 
                }
                finDeTour = 0; // Il a trouvé un objet, IL CONTINUE DE JOUER !
            }
            // 🗡️ CAS 3 : C'EST UNE ARME ANTIQUE
            else if(strcmp(typeCase, "epee_feu") == 0 || strcmp(typeCase, "baton_controle") == 0 ||
                    strcmp(typeCase, "grimoire") == 0  || strcmp(typeCase, "dague_sommeil") == 0) {

                // Est-ce que c'est SON arme ?
                if (strcmp(typeCase, armesRecherchees[tourActuel]) == 0) {
                    printf("✨ MAGNIFIQUE ! %s a trouve son arme legendaire !\n", mesHeros[tourActuel].pseudo);
                    mesHeros[tourActuel].armeAntiqueTrouvee = 1;
                    
                    // A-t-il déjà un trésor ?
                    if (mesHeros[tourActuel].tresorTrouve == 1) {
                        printf("🏆 VICTOIRE TOTALE ! %s a tout trouve, le donjon est vaincu !\n", mesHeros[tourActuel].pseudo);
                        jeuTermine = 1;
                    } else { 
                        printf("Super ! Maintenant, trouve un tresor pour gagner !\n"); 
                    }
                } else { 
                    printf("Dommage, c'est l'arme d'un autre aventurier. Tu la laisses sur place.\n"); 
                }
                finDeTour = 0; // Quoi qu'il arrive, s'il n'est pas mort, IL CONTINUE DE JOUER !
            }
            // 🌀 CAS 4 : C'EST UN PORTAIL MAGIQUE
            else if(strcmp(typeCase, "portail") == 0) {
                printf("🌀 WOUAH ! Un Portail Magique ! Tu pourras te teleporter au prochain deplacement !\n");
                mesHeros[tourActuel].peutTeleporter = 1;
                finDeTour = 0; // IL CONTINUE DE JOUER !
            }
            // 🗿 CAS 5 : C'EST LE TOTEM DE TRANSMUTATION
            else if(strcmp(typeCase, "totem") == 0) {
                executerTotem(laGrille, mesHeros, tourActuel);
                finDeTour = 1; 
            }
            
            else {
                printf("Ouf, la voie est libre. Il n'y a plus rien ici.\n");
                finDeTour = 0; // IL CONTINUE DE JOUER !
            }
        } else {
            finDeTour = 0; // Le joueur est au bord, son tour continue pour qu'il entre
        }

        // --- CHANGEMENT DE JOUEUR ---
        // On ne passe au joueur suivant QUE si la variable finDeTour est passée à 1 (c'est-à-dire : s'il est mort)
        if (jeuTermine == 0 && finDeTour == 1) {
            tourActuel = (tourActuel + 1) % nbJoueurs;
        }
    } // Fin du While (Le jeu boucle ici tant qu'il n'y a pas de gagnant)

    // --- ETAPE 6 : FIN DE PARTIE ET STATISTIQUES ---
    printf("\n--- TOUTES LES CARTES SONT REVELEES ! ---\n");
    // On dévoile tout le plateau pour que les perdants voient où étaient leurs objets
    for(int l = 0; l < TAILLE_PLATEAU; l++) {
        for(int c = 0; c < TAILLE_PLATEAU; c++) {
            laGrille[l][c].estCachee = 0;
        }
    }

    afficherPlateau(laGrille, mesHeros[0]);
    printf("\n🏆 Bravo a %s pour sa victoire ecrasante ! --- FIN DE LA PARTIE ---\n", mesHeros[tourActuel].pseudo);

    // Calcul du temps passé à jouer
    time_t fin = time(NULL);
    double duree = difftime(fin, debut);
    int minutes  = (int)duree / 60;
    int secondes = (int)duree % 60;
    printf("\n⏱️ Temps de la manche : %d min %d sec.\n", minutes, secondes);

    // On sauvegarde le gagnant dans notre fichier score.txt
    sauvegarderScores(mesHeros, nbJoueurs, mesHeros[tourActuel].pseudo);

    // --- ETAPE 7 : LE MENU DE FIN ---
    int choixRejouer = 0;
    int checkRejouer;
    do {
        printf("\n--- QUE VOULEZ-VOUS FAIRE MAINTENANT ? ---\n");
        printf("1. Rejouer la revanche avec la meme equipe\n");
        printf("2. Retour au menu principal (nouvelle partie)\n");
        printf("3. Quitter le jeu et aller dormir\n");
        printf("Votre choix : ");
        
        checkRejouer = scanf("%d", &choixRejouer);
        videScanf();
        
        if(checkRejouer != 1 || choixRejouer < 1 || choixRejouer > 3) {
            printf("🚫 Choix invalide, on se concentre : entre 1, 2 ou 3.\n");
            choixRejouer = 0;
        }
    } while(choixRejouer < 1 || choixRejouer > 3);

    if(choixRejouer == 1) {
        lancerPartie(); // La fonction s'appelle elle-même : Recursivité !
    } else if(choixRejouer == 2) {
        lancerPartie();
    }
    // Si choix == 3, la fonction s'arrête et on retourne au main()
}

// Le vrai point de départ de notre programme
int main(){
    #ifdef _WIN32
    SetConsoleOutputCP(65001); // On sécurise l'affichage UTF-8 une dernière fois
    #endif

    afficherMenuAccueil();
    lancerPartie();

    printf("\nMerci d'avoir joue a CY-MEMO-RPG ! A la revoyure !\n");
    return 0; // Tout s'est bien passé
}