#ifndef STRUCTURE_H
#define STRUCTURE_H 
 
// --- CONSTANTES DU JEU (exigence du cahier des charges) ---
#define TAILLE_PLATEAU 5       // Taille du labyrinthe (5x5)
#define NB_CASES 25            // Nombre total de cases (5x5)
#define NB_JOUEURS_MAX 4       // Nombre maximum de joueurs
#define NB_JOUEURS_MIN 2       // Nombre minimum de joueurs
#define TAILLE_PSEUDO 50       // Taille max d'un pseudo
#define TAILLE_CONTENU 30      // Taille max du nom d'un contenu
#define TAILLE_SYMBOLE 10      // Taille max d'un symbole emoji
#define TAILLE_CLASSE 20       // Taille max d'un nom de classe
#define NB_ARMES 4             // Nombre d'armes disponibles
#define NB_HISTORIQUE_MAX 100  // Nombre max de joueurs en historique
 
typedef struct{
    char pseudo[TAILLE_PSEUDO]; 
    char classe[TAILLE_CLASSE];   // 'guerrier','magicien'..
    char symbole[TAILLE_SYMBOLE]; // emoji du personnage 
    int armeActive; 
    int ligne; 
    int colonne;  
    int armeAntiqueTrouvee; // 0 = non trouvée, 1 = trouvée
    int tresorTrouve;       // 0 = pas de trésor, 1 = trésor trouvé
    int peutTeleporter;     // 0 = normal, 1 = peut sauter n'importe où
}Joueur;
 
typedef struct{
    char typeContenu[TAILLE_CONTENU]; // 'zombie', 'coffre'...
    char symbole[TAILLE_SYMBOLE];     // l'emoji de la carte retournée
    int estCachee;                    // caché : 1, visible : 0
}Case; 
 
#endif
 