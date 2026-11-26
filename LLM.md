Utilisation des LLM

Modèle et outil : 
Modèle : Claude Sonnet 5.5 (Anthropic)
Interface : application de chat claude.ai, sans agent ni skill particulier pour le code (le modèle a compilé et testé le programme dans un environnement d'exécution intégré).
Documents de contexte fournis
projet.pdf : le sujet du projet (consignes, contraintes de code, barème)
program.c : notre version du jeu avant relecture
Prompts clés
Revue et correction du code

« corrige ou ajoute ce qu'il manque dans le code pour que ça soit parfait »

Contexte : projet.pdf + program.c. Résultat : suppression des constantes en dur (caractères, décalages d'affichage, configuration de départ), factorisation de la saisie des coordonnées (read_action), création de get_winner, display_scores, display_result, can_move, distance, séparation plus nette entre logique et entrées/sorties. Le modèle a vérifié que le code compile sans warning (-Wall -Wextra -pedantic) et l'a testé avec une partie scriptée, une saisie invalide et une fin de saisie.
Préparation des logigrammes

« maintenant genere moi le logigramme demandé à insérer dans flow c »

Résultat : extraction des fonctions de logique de jeu (flowc_functions.c) à coller une par une dans Flow-C. Les logigrammes eux-mêmes sont produits avec Flow-C.
Documentation

« redige le readme et le llm stp »

Résultat : ce fichier et README.md.
Vérification du code généré

Le sujet impose de relire le code généré (pas de struct, pas de pointeur, pas de bibliothèque externe, pas de plusieurs fichiers). Vérifications faites sur program.c :

aucune struct, aucun pointeur (*, &, malloc), un seul fichier ;
seule bibliothèque incluse : <stdio.h> ;
constantes déclarées en début de fichier avec #define ou const.

