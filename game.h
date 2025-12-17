//Spinu Rares 311CA

#ifndef game_h
#define game_h

double *alloc_double(int n);
int *alloc_int(int n);
int **matrix_alloc(int n, int m);
void free_matrix(int **a, int n);
void init(int n, int m, int **a);
void place_A(int x, int y, int **a);
void place_L(int x, int y, char o, int **a);
void place_B(int x, int y, char o, int **a);
void place_Y(int x, int y, char o, int **a);
void place_S(int x, int y, char o, int **a);
int is_valid(int x, int y, int l, char o, int **a);
void player(int **a, int *nr_A, int *nr_L, int
*nr_B, int *nr_Y, int *nr_S, int m, int n);
void place_ships(int n, int m, int **a, int **b, int *ships_total);
void attack(int x, int y, int **a, int p, int *miss, int *hits);
int test(int n, int m, int **a);
void game(int **a, int **b, int n, int m, double *acc1, double
*acc2, int *nr_hits1, int *nr_shots1, int *nr_hits2, int *nr_shots2);
void print_matrix(int n, int m, int **a);

#endif
