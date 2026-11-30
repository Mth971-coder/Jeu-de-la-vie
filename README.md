https://drive.google.com/drive/folders/1YFEvrCR1voU7nWt6mky0uRptQELnXPhH?usp=sharing



Conway Survival

Une variante en tour par tour et à deux joueurs du jeu de la vie de Conway. Chaque joueur possède une moitié de la grille. À chaque tour, il agit sur la grille (ajouter, retirer ou déplacer une cellule), puis la grille évolue d'une génération selon les règles de Conway. Gagne celui qui a le plus de cellules vivantes dans son territoire à la fin de la partie.

Compiler et lancer
bash
gcc -Wall -Wextra -pedantic -std=c99 program.c -o conway
./conway
Règles de Conway (inchangées)

Le voisinage d'une cellule est constitué de ses 8 voisines. À chaque génération, toutes les cellules sont mises à jour simultanément :

Naissance : une cellule morte avec exactement 3 voisines vivantes devient vivante.
Survie : une cellule vivante avec 2 ou 3 voisines vivantes reste vivante.
Mort : dans tous les autres cas, une cellule vivante meurt (isolement ou surpopulation).

Aucune règle spéciale ne modifie cette évolution : seules les actions des joueurs influencent la grille en dehors des règles de Conway.

La grille :

Taille : 20 colonnes × 15 lignes.
Non torique : les bords ne sont pas reliés. Les cellules hors de la grille sont considérées comme mortes.
La grille est coupée en deux territoires de 10 colonnes :
Joueur 1 : colonnes 1 à 10 ;
Joueur 2 : colonnes 11 à 20.
Une barre | sépare les deux territoires à l'affichage.

Pourquoi non torique ? Avec des bords reliés, les territoires ne seraient plus distincts (le bord droit de J2 toucherait le bord gauche de J1). Les bords « murés » rendent la notion de territoire claire et protègent naturellement les coins.

Configuration de départ

Le territoire du joueur 1 contient trois motifs classiques : un bloc (stable), un clignotant (oscillateur) et un planeur (vaisseau). Cette configuration est copiée en miroir dans le territoire du joueur 2 pour que le départ soit équitable.

Déroulement d'une partie :

Chaque joueur joue 15 tours (30 tours au total). Le joueur 1 commence, puis les joueurs alternent.
À son tour, un joueur choisit une seule action :
Choix	Action	Condition
1	Ajouter une cellule vivante	la case doit être morte
2	Retirer une cellule vivante	la case doit être vivante
3	Déplacer une cellule	la source est vivante, la destination est vide et à 1 case maximum (diagonales comprises)
4	Passer	toujours possible
0	Quitter	arrête la partie
Toute la grille est accessible : on peut agir aussi bien dans son territoire que dans celui de l'adversaire.
Les colonnes et les lignes sont saisies de 1 à 20 et de 1 à 15.
Une action invalide n'est pas pénalisée : le programme redemande, le joueur ne perd pas son tour.
Une fois l'action appliquée, la grille avance d'une génération de Conway.
Fin de partie et score

Après les 30 tours, on compte les cellules vivantes dans chaque territoire. Le joueur qui en a le plus gagne. En cas d'égalité, le match est nul.

Ce qui rend le jeu intéressant :

Construire ou saboter : une seule action par tour. Ajouter une cellule chez soi rapporte des points, mais retirer ou déplacer une cellule chez l'adversaire peut casser un motif entier.
Anticiper Conway : l'action est suivie d'une génération. Il faut prévoir comment les motifs vont évoluer, car une cellule bien placée peut faire naître plusieurs cellules, ou en tuer.
Frontière : les motifs en mouvement (planeurs) traversent la frontière et changent de propriétaire.
Équité : départ symétrique et même nombre d'actions pour chaque joueur. Le joueur 2 joue le dernier tour, juste avant la dernière génération.
Choix techniques
Mise à jour simultanée sans second tableau : chaque case stocke l'état courant dans les unités et l'état suivant dans les dizaines (BASE = 10). On calcule d'abord tous les états suivants, puis on les applique tous.
Séparation logique / entrées-sorties : la logique de jeu (next_generation, score, get_winner, can_move, apply_action, ...) n'affiche rien et ne lit rien. Les fonctions display_* et read_* gèrent uniquement les entrées-sorties.
Saisie robuste : lecture ligne par ligne avec getchar (sans scanf), saisie invalide ou trop longue redemandée, fin de saisie (Ctrl+D) gérée proprement.
Aucune constante en dur : paramètres de la grille, règles de Conway, codes d'action, caractères d'affichage et configuration de départ sont définis en début de fichier.
Contraintes du cours : un seul fichier, pas de struct, pas de pointeur, pas de bibliothèque externe.
