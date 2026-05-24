# Projet Informatique 2 - CY-MEMO-RPG

## Présentation
Ce projet a été réalisé dans le cadre de l'UE d'Informatique 2 (préING1). Il s'agit d'un jeu de rôle et de mémoire (Memory-RPG) multijoueur (2 à 4 joueurs) développé en langage C.

**Équipe (Trinôme) :**
- Ranya
- Safa
- Sarah

## Principe du jeu
Les joueurs explorent un labyrinthe de 5x5 dont les cases sont initialement cachées. Pour remporter la partie, un aventurier doit trouver en premier :
1. Son arme antique (Épée de feu, Bâton de contrôle, Grimoire ou Dague de sommeil).
2. Un coffre au trésor.

**Attention au brouillard :** Le donjon est rempli de monstres. Si un joueur tombe sur un monstre avec une arme inefficace, il meurt et retourne à sa case de départ. Le labyrinthe est alors entièrement recouvert par le brouillard (les cartes sont à nouveau cachées), obligeant les joueurs à faire appel à leur mémoire !

## Fonctionnalités implémentées
Conformément au cahier des charges, notre projet intègre :
- **Architecture modulaire :** Le code est découpé en plusieurs fichiers `.c` et `.h` (menu, plateau, logique, score).
- **Sécurité :** Gestion des collisions avec les murs et vérification des saisies utilisateur.
- **Persistance :** Système de sauvegarde et d'historique des parties stocké dans un fichier `score.txt`.
- **Mesure du temps :** Affichage de la durée exacte de chaque manche en fin de partie.
- **Rejouabilité :** Possibilité de relancer une manche avec les mêmes joueurs sans redemander les pseudos.
- **Blocage :** Gestion automatique de la fin de tour si un joueur se retrouve cerné par des cases déjà découvertes.

## Compilation
Un `Makefile` est fourni pour simplifier la compilation du projet.
Ouvrez un terminal dans ce dossier et exécutez la commande correspondante à votre système :

- **Sous Linux / Mac (ou GitHub Codespaces) :** tapez `make`
- **Sous Windows :** tapez `mingw32-make`

*(Note : Si vous ne disposez pas de l'outil make, vous pouvez compiler manuellement avec la commande `gcc -Wall *.c -o jeu`)*

## Exécution
Une fois compilé, lancez le jeu en tapant :

- **Sous Linux / Mac :** `./jeu`
- **Sous Windows :** `.\jeu.exe`
