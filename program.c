#include <stdio.h>

/* ---------- Parametres de la grille et de la partie ---------- */
#define WIDTH 20
#define HEIGHT 15
#define PLAYERS 2
#define FIRST_PLAYER 1
#define TERRITORY_WIDTH (WIDTH / PLAYERS)
#define TURNS_PER_PLAYER 15
#define TOTAL_TURNS (PLAYERS * TURNS_PER_PLAYER)

/* ---------- Regles de Conway ---------- */
#define DEAD 0
#define ALIVE 1
#define BASE 10
#define BIRTH 3
#define SURVIVAL_MIN 2
#define SURVIVAL_MAX 3
#define NEIGHBOR_DISTANCE 1

/* ---------- Actions des joueurs ---------- */
#define QUIT 0
#define ADD 1
#define REMOVE 2
#define MOVE 3
#define PASS 4
#define MOVE_DISTANCE 1
#define VALID 1
#define INVALID 0

/* ---------- Saisie et affichage ---------- */
#define INPUT_SIZE 100
#define LABEL_SIZE 25
#define END_OF_INPUT -1
#define DISPLAY_OFFSET 1
#define CHAR_ALIVE '#'
#define CHAR_DEAD '.'
#define CHAR_ZERO '0'
#define CHAR_NINE '9'
#define ORIGIN 0

/* Indices des coordonnees saisies */
#define X_FROM 0
#define Y_FROM 1
#define X_TO 2
#define Y_TO 3
#define COORDS_SIMPLE 2
#define COORDS_MOVE 4

/* ---------- Resultat de la partie ---------- */
#define NO_WINNER 0
#define NO_SCORE -1

/* ---------- Configuration de depart (territoire du joueur 1) ---------- */
#define START_COUNT 12
#define COORD_X 0
#define COORD_Y 1
#define COORD_DIMENSIONS 2
const int START_CELLS[START_COUNT][COORD_DIMENSIONS] = {
    {2, 2}, {3, 2}, {2, 3}, {3, 3},          /* bloc */
    {5, 5}, {6, 5}, {7, 5},                  /* clignotant */
    {4, 9}, {5, 10}, {3, 11}, {4, 11}, {5, 11} /* planeur */
};



