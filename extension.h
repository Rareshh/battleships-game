//Spinu Rares 311CA

#ifndef extension_h
#define extension_h

double round(double x);
void sort(double *x, int *nr_ships, int n, int k);
void calc_acc_total(double *acc_total, double
*player_acc, int *nr_ships, int n);
char *solve_stats(char *cuv, double *player_acc, double
player_acc_total, int *nr_hits, int *nr_shots, int J, int *nr_ships);
void player_stats(char *cuv, double *player_acc, double
player_acc_total, int *nr_hits, int *nr_shots, int J, int *nr_ships);
void player_stats_crypt(char *cuv, char *key, double *player_acc, double
player_acc_total, int *nr_hits, int *nr_shots, int J, int *nr_ships);

#endif
