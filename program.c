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

/* =====================================================================
 *                         LOGIQUE DU JEU
 * ===================================================================== */

int in_bounds(int x, int y) {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

int cell_cur_state(int world[HEIGHT][WIDTH], int x, int y) {
    return in_bounds(x, y) && world[y][x] % BASE == ALIVE;
}

int cell_next_state(int world[HEIGHT][WIDTH], int x, int y) {
    return world[y][x] / BASE;
}

void set_alive(int world[HEIGHT][WIDTH], int x, int y) {
    if (in_bounds(x, y)) world[y][x] = ALIVE;
}

/* Place la configuration de depart a gauche, puis la copie en miroir a droite
 * pour que les deux joueurs partent a egalite. */
void initialize_world(int world[HEIGHT][WIDTH]) {
    int i, x, y;
    for (i = 0; i < START_COUNT; i++)
        set_alive(world, START_CELLS[i][COORD_X], START_CELLS[i][COORD_Y]);
    for (y = 0; y < HEIGHT; y++)
        for (x = 0; x < TERRITORY_WIDTH; x++)
            world[y][WIDTH - 1 - x] = world[y][x];
}

int count_alive_neighbors(int world[HEIGHT][WIDTH], int x, int y) {
    int dx, dy, count = 0;
    for (dy = -NEIGHBOR_DISTANCE; dy <= NEIGHBOR_DISTANCE; dy++)
        for (dx = -NEIGHBOR_DISTANCE; dx <= NEIGHBOR_DISTANCE; dx++) {
            if (dx == 0 && dy == 0) continue;
            if (cell_cur_state(world, x + dx, y + dy)) count++;
        }
    return count;
}

/* Stocke l'etat suivant dans les dizaines, l'etat courant reste dans les unites. */
void cell_compute_next_state(int world[HEIGHT][WIDTH], int x, int y) {
    int neighbors = count_alive_neighbors(world, x, y);
    int alive = cell_cur_state(world, x, y);
    int next = neighbors == BIRTH
            || (alive && neighbors >= SURVIVAL_MIN && neighbors <= SURVIVAL_MAX);
    world[y][x] = alive + BASE * next;
}

void next_generation(int world[HEIGHT][WIDTH]) {
    int x, y;
    for (y = 0; y < HEIGHT; y++)
        for (x = 0; x < WIDTH; x++) cell_compute_next_state(world, x, y);
    for (y = 0; y < HEIGHT; y++)
        for (x = 0; x < WIDTH; x++) world[y][x] = cell_next_state(world, x, y);
}

/* Nombre de cellules vivantes dans le territoire d'un joueur. */
int score(int world[HEIGHT][WIDTH], int player) {
    int x, y, total = 0;
    int start = (player - FIRST_PLAYER) * TERRITORY_WIDTH;
    for (y = 0; y < HEIGHT; y++)
        for (x = start; x < start + TERRITORY_WIDTH; x++)
            total += cell_cur_state(world, x, y);
    return total;
}

/* Renvoie le numero du gagnant, ou NO_WINNER en cas d'egalite en tete. */
int get_winner(int world[HEIGHT][WIDTH]) {
    int player, current;
    int winner = NO_WINNER, best = NO_SCORE;
    for (player = FIRST_PLAYER; player < FIRST_PLAYER + PLAYERS; player++) {
        current = score(world, player);
        if (current > best) {
            best = current;
            winner = player;
        } else if (current == best) {
            winner = NO_WINNER;
        }
    }
    return winner;
}

/* Distance (valeur absolue de la difference) entre deux coordonnees. */
int distance(int a, int b) {
    if (a > b) return a - b;
    return b - a;
}

int can_move(int world[HEIGHT][WIDTH], int x, int y, int nx, int ny) {
    return cell_cur_state(world, x, y)
        && in_bounds(nx, ny)
        && !cell_cur_state(world, nx, ny)
        && distance(x, nx) <= MOVE_DISTANCE
        && distance(y, ny) <= MOVE_DISTANCE;
}

/* Applique l'action si elle est valide. Aucune saisie ni affichage ici. */
int apply_action(int world[HEIGHT][WIDTH], int action, int x, int y, int nx, int ny) {
    if (action == PASS) return VALID;
    if (!in_bounds(x, y)) return INVALID;
    if (action == ADD && !cell_cur_state(world, x, y)) {
        world[y][x] = ALIVE;
        return VALID;
    }
    if (action == REMOVE && cell_cur_state(world, x, y)) {
        world[y][x] = DEAD;
        return VALID;
    }
    if (action == MOVE && can_move(world, x, y, nx, ny)) {
        world[y][x] = DEAD;
        world[ny][nx] = ALIVE;
        return VALID;
    }
    return INVALID;
}

/* =====================================================================
 *                         AFFICHAGE
 * ===================================================================== */

void display_world(int world[HEIGHT][WIDTH]) {
    int x, y;
    printf("       Territoire J1                 Territoire J2\n    ");
    for (x = 0; x < WIDTH; x++) {
        if (x == TERRITORY_WIDTH) printf("| ");
        printf("%2d ", x + DISPLAY_OFFSET);
    }
    printf("\n");
    for (y = 0; y < HEIGHT; y++) {
        printf("%2d  ", y + DISPLAY_OFFSET);
        for (x = 0; x < WIDTH; x++) {
            if (x == TERRITORY_WIDTH) printf("| ");
            printf(" %c ", cell_cur_state(world, x, y) ? CHAR_ALIVE : CHAR_DEAD);
        }
        printf("\n");
    }
}

void display_scores(int world[HEIGHT][WIDTH]) {
    int player;
    for (player = FIRST_PLAYER; player < FIRST_PLAYER + PLAYERS; player++)
        printf(" | J%d : %d", player, score(world, player));
    printf("\n");
}

void display_result(int world[HEIGHT][WIDTH]) {
    int winner = get_winner(world);
    display_world(world);
    printf("Scores finaux");
    display_scores(world);
    if (winner == NO_WINNER) printf("Match nul !\n");
    else printf("Joueur %d gagne !\n", winner);
}

/* =====================================================================
 *                         SAISIE
 * ===================================================================== */

/* Lit une ligne et la convertit en entier dans [min, max], sans scanf.
 * Redemande tant que la saisie est invalide. END_OF_INPUT si fin de saisie. */
int read_number(int min, int max) {
    char line[INPUT_SIZE];
    int i, c, length, value, valid;
    while (1) {
        length = 0; valid = 1; value = 0;
        while ((c = getchar()) != '\n' && c != EOF) {
            if (length < INPUT_SIZE - 1) line[length++] = c;
            else valid = 0;
        }
        if (c == EOF && length == 0) return END_OF_INPUT;
        if (length == 0) valid = 0;
        for (i = 0; i < length && valid; i++) {
            if (line[i] < CHAR_ZERO || line[i] > CHAR_NINE) valid = 0;
            else {
                value = value * BASE + line[i] - CHAR_ZERO;
                if (value > max) valid = 0;
            }
        }
        if (valid && value >= min && value <= max) return value;
        printf("Entrez un entier entre %d et %d : ", min, max);
    }
}

/* Demande l'action puis les coordonnees utiles (converties en indices 0-based
 * dans coords). Renvoie l'action choisie, ou QUIT si le joueur arrete. */
int read_action(int player, int coords[COORDS_MOVE]) {
    char labels[COORDS_MOVE][LABEL_SIZE] = {
        "Colonne", "Ligne", "Colonne destination", "Ligne destination"
    };
    int limits[COORDS_MOVE] = {WIDTH, HEIGHT, WIDTH, HEIGHT};
    int action, i, count, value;

    printf("\nJoueur %d : %d Ajouter | %d Retirer | %d Deplacer | %d Passer | %d Quitter\nChoix : ",
           player, ADD, REMOVE, MOVE, PASS, QUIT);
    action = read_number(QUIT, PASS);
    if (action <= QUIT) return QUIT;
    if (action == PASS) return PASS;

    count = (action == MOVE) ? COORDS_MOVE : COORDS_SIMPLE;
    for (i = 0; i < count; i++) {
        printf("%s (%d-%d) : ", labels[i], DISPLAY_OFFSET, limits[i]);
        value = read_number(DISPLAY_OFFSET, limits[i]);
        if (value == END_OF_INPUT) return QUIT;
        coords[i] = value - DISPLAY_OFFSET;
    }
    return action;
}

/* Fait jouer un joueur jusqu'a une action valide. Renvoie VALID, ou INVALID
 * si le joueur quitte (la partie s'arrete alors). */
int player_turn(int world[HEIGHT][WIDTH], int player) {
    int coords[COORDS_MOVE] = {ORIGIN};
    int action, played;
    do {
        action = read_action(player, coords);
        if (action == QUIT) return INVALID;
        played = apply_action(world, action, coords[X_FROM], coords[Y_FROM],
                              coords[X_TO], coords[Y_TO]);
        if (!played) printf("Action impossible. Reessayez sans perdre votre tour.\n");
    } while (!played);
    return VALID;
}

/* =====================================================================
 *                         PROGRAMME PRINCIPAL
 * ===================================================================== */

int main(void) {
    int world[HEIGHT][WIDTH] = {DEAD};
    int turn, player;

    initialize_world(world);
    printf("CONWAY SURVIVAL - %c vivante, %c morte\n%d tours par joueur. Toute la grille est accessible.\n",
           CHAR_ALIVE, CHAR_DEAD, TURNS_PER_PLAYER);
    for (turn = 0; turn < TOTAL_TURNS; turn++) {
        player = turn % PLAYERS + FIRST_PLAYER;
        printf("\nGeneration %d", turn);
        display_scores(world);
        display_world(world);
        if (!player_turn(world, player)) {
            printf("Partie interrompue.\n");
            return 0;
        }
        next_generation(world);
    }
    display_result(world);
    return 0;
}



