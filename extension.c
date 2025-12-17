//Spinu Rares 311CA
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "game.h"
#include "extension.h"
#include "hill_cipher.h"

//Rotunjesc numarul cu 2 zecimale
double round(double x)
{
	x = (int)(x * 100);
	return (double)(x / 100);
}

//Sortez meciurile in functie de ponderea acestora
void sort(double *acc, int *nr_ships, int n, int k)
{
	int pondere1 = 0, pondere2 = 0;
	for (int i = 1; i < n; i++) {
		for (int j = i + 1; j <= n; j++) {

			if (k == 1) {
				pondere1 = (100 - acc[i]) * nr_ships[i];
				pondere2 = (100 - acc[j]) * nr_ships[j];
				if (pondere1 < pondere2) {
					double tmp1 = acc[i];
					acc[i] = acc[j];
					acc[j] = tmp1;

					int tmp2 = nr_ships[i];
					nr_ships[i] = nr_ships[j];
					nr_ships[j] = tmp2;
				}
			} else {
				pondere1 = acc[i] * nr_ships[i];
				pondere2 = acc[j] * nr_ships[j];

				if (pondere1 > pondere2) {
					double tmp1 = acc[i];
					acc[i] = acc[j];
					acc[j] = tmp1;

					int tmp2 = nr_ships[i];
					nr_ships[i] = nr_ships[j];
					nr_ships[j] = tmp2;
				}
			}
		}
	}
}

//Calculez acuratetea totala dintr-o sesiune de joc
void calc_acc_total(double *acc_total, double
*player_acc, int *nr_ships, int n)
{
	double s1 = 0, s2 = 0;
	for (int i = 1; i <= n; i++) {
		s1 = s1 + player_acc[i] * nr_ships[i];
		s2 = s2 + nr_ships[i];
	}

	*acc_total = (double)s1 / s2;
}

//Verific cerinta data si calculez datele in functie de ce se cere,
//apoi returnez rezultatul
char *solve_stats(char *cuv, double *player_acc, double
player_acc_total, int *nr_hits, int *nr_shots, int J, int *nr_ships)
{
	char *rez = alloc_string(15);
	if (cuv[1] == 'U') {
		int k = 0;
		int game_nr = (cuv[2] - 48) * 100 + (cuv[3] - 48) * 10 + cuv[4] - 48;
		if (game_nr > J) {
			printf("Nu exista date pentru meciul cerut.\n");
			return NULL;
		}
		double acc = (cuv[5] - 48) * 100 + (cuv[6] - 48) * 10 + cuv[7] - 48 +
					(cuv[9] - 48) * 0.1 + (cuv[10] - 48) * 0.01;
		if (cuv[11] == 'M' && cuv[12] == 'I' && cuv[13] == 'N') {
			double player_acc_copy = player_acc[game_nr];
			while (player_acc_copy <= acc) {
				k++;
				player_acc_copy = (double)(nr_hits[game_nr] + k) /
				nr_shots[game_nr] * 100;
			}
		} else {
			double player_acc_copy = player_acc[game_nr];
			if (player_acc_copy >= acc) {
				while (player_acc_copy >= acc) {
					k++;
					player_acc_copy = (double)(nr_hits[game_nr] - k) /
					nr_shots[game_nr] * 100;
				}
				k--;
			}
		}
		snprintf(rez, 15 * sizeof(char), "%06.2lf.%d"
		, round(player_acc[game_nr]), k);
	} else {
		double acc = (cuv[5] - 48) * 100 + (cuv[6] - 48) * 10 + cuv[7] - 48 +
					(cuv[9] - 48) * 0.1 + (cuv[10] - 48) * 0.01;
		int k = 0;
		double *acc_copy = alloc_double(J);
		int *nr_ships_copy = alloc_int(J);
		for (int i = 1; i <= J; ++i) {
			acc_copy[i] = player_acc[i];
			nr_ships_copy[i] = nr_ships[i];
		}
		sort(acc_copy, nr_ships_copy, J, 1);
		if (cuv[11] == 'M' && cuv[12] == 'I' && cuv[13] == 'N') {
			double acc_total_copy = player_acc_total;
			sort(acc_copy, nr_ships_copy, J, 1);
			while (acc_total_copy < acc) {
				k++;
				if (k > J) {
					free(acc_copy); return NULL;
				}
				acc_copy[k] = 100;
				calc_acc_total(&acc_total_copy, acc_copy, nr_ships_copy, J);
			}
		} else {
			double acc_total_copy = player_acc_total;
			sort(acc_copy, nr_ships_copy, J, 2);
			while (acc_total_copy >= acc) {
				k++;
				if (k > J) {
					free(acc_copy); return NULL;
				}
				acc_copy[k] = 0;
				calc_acc_total(&acc_total_copy, acc_copy, nr_ships_copy, J);
			}
			if (k > 0) {
				k--;
			}
		}
		snprintf(rez, 15 * sizeof(char), "%06.2lf.%d"
		, round(player_acc_total), k);
		free(nr_ships_copy); free(acc_copy);
	}
	return rez;
}

//Afisez rezultatul necriptat
void player_stats(char *cuv, double *player_acc, double
player_acc_total, int *nr_hits, int *nr_shots, int J, int *nr_ships)
{
	char *rez = solve_stats(cuv, player_acc, player_acc_total, nr_hits,
	nr_shots, J, nr_ships);
	if (!rez) {
		return;
	}

	printf("%s\n", rez);
	free(rez);
}

//Afisez rezultatul criptat
void player_stats_crypt(char *cuv, char *key, double *player_acc, double
player_acc_total, int *nr_hits, int *nr_shots, int J, int *nr_ships)
{
	char *rez = solve_stats(cuv, player_acc, player_acc_total,
	nr_hits, nr_shots, J, nr_ships);
	if (!rez) {
		return;
	}

	crypt(key, rez);

	printf("%s\n", rez);
	free(rez);
}
