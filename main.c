#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h> // la bibliothèque linux pour faire des pauses "sleep"

#include "menu.h"
#include "structure.h"
#include "plateau.h"
#include "logique.h"
#include "score.h"

// mini fonction pratique pour vider le clavier et éviter que les scanf partent en cacahuete
void videScanf() {
    char c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// notre fonction principale qui gère tout le déroulement d'une partie
int lancerPartie(int memeEquipe, int *p_nbJoueurs, Joueur mesHeros[]) {
    time_t debut = time(NULL); // On lance le chrono pour les stats de fin
    int s;
    int nbJoueurs = *p_nbJoueurs; // Copie locale pour ne pas avoir à modifier la suite de ton code

    // etape 1 et 2: menu et choix des joueurs (UNIQUEMENT SI NOUVELLE EQUIPE)
    if (memeEquipe == 0) {
        afficherHistorique();

        do {
            printf("Combien d'aventuriers entrent dans le donjon ? (2 a 4) : ");
            s = scanf("%d", &nbJoueurs);
            videScanf();
            if(s != 1 || nbJoueurs < 2 || nbJoueurs > 4) {
                printf("Erreur : il faut taper un chiffre entre 2 et 4.\n");
                nbJoueurs = 0;
            }
        } while (nbJoueurs < 2 || nbJoueurs > 4);

        *p_nbJoueurs = nbJoueurs; // On met à jour le pointeur pour le main()

        for(int i = 0; i < nbJoueurs; i++){
            printf("\nJoueur %d, quel est ton pseudo ? : ", i+1);
            scanf("%s", mesHeros[i].pseudo);
            videScanf();
        }
    }

    // REINITIALISATION (Même équipe ou pas, on doit vider l'inventaire et tout replacer) 
    int lignesDepart[4]   = {-1, TAILLE_PLATEAU, 2, 2};
    int colonnesDepart[4] = {2, 2, -1, TAILLE_PLATEAU};

    for(int i = 0; i < nbJoueurs; i++){
        mesHeros[i].armeAntiqueTrouvee = 0;
        mesHeros[i].tresorTrouve       = 0;
        mesHeros[i].peutTeleporter     = 0;
        mesHeros[i].ligne              = lignesDepart[i];
        mesHeros[i].colonne            = colonnesDepart[i];
    }
    printf("\n--- L'equipe est prete ! Le jeu commence ! ---\n");

    // explication des quêtes de chacun
    char *nomsArmes[4]       = {"Epee de feu [🗡️]", "Baton de controle [⚡]", "Grimoire [📖]", "Dague de sommeil [🔪]"};
    char *nomsClasses[4]     = {"Guerrier", "Ranger", "Magicien", "Voleur"};
    char *armesRecherchees[4]= {"epee_feu", "baton_controle", "grimoire", "dague_sommeil"};

    printf("\n🛡️ RAPPEL DES MISSIONS :\n");
    for(int i = 0; i < nbJoueurs; i++) {
        printf("- %s (%s) cherche %s\n", mesHeros[i].pseudo, nomsClasses[i], nomsArmes[i]);
    }
    printf("Objectif de victoire : Trouver son arme antique + au moins un Tresor [💰] !\n\n");

    // etape 3 : preparation du plateau
    Case laGrille[TAILLE_PLATEAU][TAILLE_PLATEAU];
    initialisation(laGrille);
    afficherMenuAccueil();

    int jeuTermine = 0;
    int tourActuel = 0; // on commence par le joueur 1 (indice 0)

    // etape 4 : la boucle du jeu (elle tourne tant que personne n'a gagné)
    while (jeuTermine == 0) {
        int finDeTour = 0; // par défaut, le tour du joueur continue

        printf("\n====================================\n");
        printf(" C'est au tour de %s !\n", mesHeros[tourActuel].pseudo);
        printf("====================================\n");

        // le joueur choisit avec quelle arme il veut avancer
        mesHeros[tourActuel].armeActive = choisirArme();
        if (mesHeros[tourActuel].armeActive == 0) {
            printf("🏳️ %s a abandonne !\n", mesHeros[tourActuel].pseudo);
            sauvegarderScores(mesHeros, nbJoueurs, mesHeros[tourActuel].pseudo, 1);
            return 3;
        }
        printf("%s s'equipe de l'arme n°%d...\n", mesHeros[tourActuel].pseudo, mesHeros[tourActuel].armeActive);

        afficherPlateau(laGrille, mesHeros[tourActuel], mesHeros, nbJoueurs);

        int direction = 0;
        int vientDeSeTeleporter = 0;

        // cas particulier (le portail magique)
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
            mesHeros[tourActuel].peutTeleporter = 0; // il a utilisé son portail
            vientDeSeTeleporter = 1;
        }

        // deplacement normal (s'il ne s'est pas teleporte)
        if (vientDeSeTeleporter == 0) {
            int mouvementValide = 0;
            do {
                // si le joueur est encore en dehors du plateau, on le force à entrer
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
                    // le joueur est sur le plateau, il choisit sa direction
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
                        // pour sauvegarder
                        printf("🏳️ %s a abandonne ! Les autres joueurs remportent la victoire.\n", mesHeros[tourActuel].pseudo);
                        sauvegarderScores(mesHeros, nbJoueurs, mesHeros[tourActuel].pseudo, 1);
                        printf("Partie sauvegardee. A bientot !\n");
                        return 3 ; // on quitte le jeu proprement
                    } else { 
                        direction = choix; 
                    }
                }

                // verif des murs (pour pas sortir du plateau)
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
                    printf("🚫 Choix inconnue. Choisis 0, 1, 2, 3 ou 4.\n"); 
                }
            } while (mouvementValide == 0);
        }

        if (vientDeSeTeleporter == 1) {
            printf("✨ %s apparait par magie sur sa nouvelle case !\n", mesHeros[tourActuel].pseudo);
        } else {
            printf("👣 %s avance d'une case...\n", mesHeros[tourActuel].pseudo);
        }
        
        // version linux de la pause
        usleep(3000000); // L'ordi fait une pause de 3 000 000 microsecondes (=3 secondes)

        // etape 5 : on decouvre la case 
        // verif que le joueur est bien DANS le plateau avant de révéler
        if (mesHeros[tourActuel].ligne >= 0 && mesHeros[tourActuel].ligne < TAILLE_PLATEAU &&
            mesHeros[tourActuel].colonne >= 0 && mesHeros[tourActuel].colonne < TAILLE_PLATEAU) {

            // On révèle la carte
            laGrille[mesHeros[tourActuel].ligne][mesHeros[tourActuel].colonne].estCachee = 0;
            afficherPlateau(laGrille, mesHeros[tourActuel], mesHeros, nbJoueurs);

            char *typeCase = laGrille[mesHeros[tourActuel].ligne][mesHeros[tourActuel].colonne].typeContenu;

            // 1er cas : c un monstre
            if (strcmp(typeCase, "basilic") == 0 || strcmp(typeCase, "zombie") == 0 ||
                strcmp(typeCase, "troll") == 0   || strcmp(typeCase, "harpie") == 0) {

                printf("😱 OH NON ! Un monstre se cache ici !\n");
                // on fait appel a notre fonction de combat
                int aGagne = resoudreCombat(typeCase, mesHeros[tourActuel].armeActive);

                if (aGagne == 1) {
                    printf("🎉 BRAVO ! Tu as repousse le %s ! (La carte reste en place)\n", typeCase);
                    // On ne vide plus la case, elle reste un monstre pour toujours
                    finDeTour = 0; // il a survécu, il continue de jouer
                } 
                else {
                    printf("AIE ! Ton arme est inefficace. Tu es mort...\n");
                    // retour a la case depart
                    mesHeros[tourActuel].ligne   = lignesDepart[tourActuel];
                    mesHeros[tourActuel].colonne = colonnesDepart[tourActuel];
                    mesHeros[tourActuel].armeAntiqueTrouvee = 0;
                    mesHeros[tourActuel].tresorTrouve = 0;
                    
                    printf(" Le brouillard magique recouvre le labyrinthe...\n");
                    // on cache toutes les case du plateau pour le jeu de memoire
                    for(int l = 0; l < TAILLE_PLATEAU; l++) {
                        for(int c = 0; c < TAILLE_PLATEAU; c++) {
                            laGrille[l][c].estCachee = 1;
                        }
                    }
                    finDeTour = 1; // il est mort -> fin de son tour -> au suivant
                }
            }
            // cas 2 : c un tresor
            else if(strcmp(typeCase, "tresor") == 0) {
                printf("💰 JACKPOT ! %s a trouve un coffre au tresor !\n", mesHeros[tourActuel].pseudo);
                mesHeros[tourActuel].tresorTrouve = 1;
                
                // on vérif s'il a aussi son arme (condition de victoire)
                if(mesHeros[tourActuel].armeAntiqueTrouvee == 1){
                    printf("🏆 VICTOIRE ! %s possede son arme ET un tresor !\n", mesHeros[tourActuel].pseudo);
                    jeuTermine = 1;
                } else { 
                    printf("Garde-le precieusement, mais il te manque encore ton arme antique !\n"); 
                }
                finDeTour = 0; // il a trouvé un objet, il continue de jouer
            }
            // 3e cas c une arme antique
            else if(strcmp(typeCase, "epee_feu") == 0 || strcmp(typeCase, "baton_controle") == 0 ||
                    strcmp(typeCase, "grimoire") == 0  || strcmp(typeCase, "dague_sommeil") == 0) {

                // est-ce que c'est SON arme ?
                if (strcmp(typeCase, armesRecherchees[tourActuel]) == 0) {
                    printf("✨ MAGNIFIQUE ! %s a trouve son arme legendaire !\n", mesHeros[tourActuel].pseudo);
                    mesHeros[tourActuel].armeAntiqueTrouvee = 1;
                    
                    // a-t-il déjà un trésor ?
                    if (mesHeros[tourActuel].tresorTrouve == 1) {
                        printf("🏆 VICTOIRE TOTALE ! %s a tout trouve, le donjon est vaincu !\n", mesHeros[tourActuel].pseudo);
                        jeuTermine = 1;
                    } else { 
                        printf("Super ! Maintenant, trouve un tresor pour gagner !\n"); 
                    }
                } else { 
                    printf("Dommage, c'est l'arme d'un autre aventurier. Tu la laisses sur place.\n"); 
                }
                finDeTour = 0; // quoi qu'il arrive, s'il est pas mort,il continue de jouer
            }
            // 4e cas : c un portail magique
            else if(strcmp(typeCase, "portail") == 0) {
                printf("🌀 WOUAH ! Un Portail Magique ! Tu pourras te teleporter au prochain deplacement !\n");
                mesHeros[tourActuel].peutTeleporter = 1;
                finDeTour = 0; // il continue de jouer
            }
            // 5e cas : c le totem de transmutation
            else if(strcmp(typeCase, "totem") == 0) {
                executerTotem(laGrille, mesHeros, tourActuel);
                finDeTour = 1; 
            }
            
            else {
                printf("Ouf, la voie est libre. Il n'y a plus rien ici.\n");
                finDeTour = 0; // il continue de jouer
            }
        } else {
            finDeTour = 0; // le joueur est au bord, son tour continue pour qu'il entre
        }

        // --- NOUVELLE VÉRIFICATION : LE JOUEUR EST-IL BLOQUÉ ? ---
        if (finDeTour == 0 && jeuTermine == 0) {
            if (estBloque(laGrille, mesHeros[tourActuel].ligne, mesHeros[tourActuel].colonne) == 1) {
                printf("\n😵 Oh non ! Il n'y a plus aucune case cachee autour de %s !\n", mesHeros[tourActuel].pseudo);
                printf("Tu es bloque ! Le brouillard magique te renvoie au point de depart...\n");
                
                // Retour à la case départ (comme pour la mort)
                mesHeros[tourActuel].ligne   = lignesDepart[tourActuel];
                mesHeros[tourActuel].colonne = colonnesDepart[tourActuel];
                
                // On vide l'inventaire
                mesHeros[tourActuel].armeAntiqueTrouvee = 0;
                mesHeros[tourActuel].tresorTrouve = 0;
                
                // On cache toutes les cases du plateau
                for(int l = 0; l < TAILLE_PLATEAU; l++) {
                    for(int c = 0; c < TAILLE_PLATEAU; c++) {
                        laGrille[l][c].estCachee = 1;
                    }
                }
                finDeTour = 1; // Fin de son tour, on va passer au joueur suivant
            }
        }
        // ---------------------------------------------------------

        // changement de joueur (on passe au joueur suivant que si la variable finDeTour est passée à 1 (donc s'il est mort ou bloqué))
        if (jeuTermine == 0 && finDeTour == 1) {
            tourActuel = (tourActuel + 1) % nbJoueurs;
        }
    } // fin du while (le jeu boucle ici tant qu'il n'y a pas de gagnant)

    // 6e etape : fin partie et stats
    printf("\n--- TOUTES LES CARTES SONT REVELEES ! ---\n");
    // on dévoile tout le plateau pour que les perdants voient où étaient leurs objets
    for(int l = 0; l < TAILLE_PLATEAU; l++) {
        for(int c = 0; c < TAILLE_PLATEAU; c++) {
            laGrille[l][c].estCachee = 0;
        }
    }

    afficherPlateau(laGrille, mesHeros[0], mesHeros, nbJoueurs);

    printf("\n🏆 Bravo a %s pour sa victoire ecrasante ! --- FIN DE LA PARTIE ---\n", mesHeros[tourActuel].pseudo);

    // calcul du temps passé à jouer
    time_t fin = time(NULL);
    double duree = difftime(fin, debut);
    int minutes  = (int)duree / 60;
    int secondes = (int)duree % 60;
    printf("\n⏱️ Temps de la manche : %d min %d sec.\n", minutes, secondes);

    // on sauvegarde le gagnant dans notre fichier score.txt
    sauvegarderScores(mesHeros, nbJoueurs, mesHeros[tourActuel].pseudo, 0);

    // etape 7 : menu de fin
    int choixRejouer = 0;
    int checkRejouer;
    do {
        printf("\n--- QUE VOULEZ-VOUS FAIRE MAINTENANT ? ---\n");
        printf("1. Rejouer avec la meme equipe \n");
        printf("2. Retour au menu principal \n");
        printf("3. Quitter le jeu et aller dormir\n");
        printf("Votre choix : ");
        
        checkRejouer = scanf("%d", &choixRejouer);
        videScanf();
        
        if(checkRejouer != 1 || choixRejouer < 1 || choixRejouer > 3) {
            printf("🚫 Choix invalide, on se concentre : entre 1, 2 ou 3.\n");
            choixRejouer = 0;
        }
    } while(choixRejouer == 0);
    return choixRejouer;
}

// le vrai point de départ de notre programme
int main() {
    int choix = 2; // "retour au menu principal" pour le tout 1er lancement
    int nbJoueurs = 0;
    Joueur mesHeros[4];
    do {
        // si on rejoue une partie, memeEquipe = 1, sinon 0
        int memeEquipe = (choix == 1) ? 1 : 0; 
        
        choix = lancerPartie(memeEquipe, &nbJoueurs, mesHeros); 
    } while (choix == 1 || choix == 2); 

    printf("\nMerci d'avoir joue !!!\n");
    return 0;
}
