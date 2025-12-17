//Spinu Rares 311CA
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "game.h"
#include "hill_cipher.h"
#include "extension.h"
#define LEN 200

int main(void)
{
	int J, n, m, **a, **b, *nr_ships, *nr_hits1,
	*nr_hits2, *nr_shots1, *nr_shots2;
	double *acc1, *acc2, acc_total1 = 0, acc_total2 = 0;
	scanf("%d", &J);
	acc1 = alloc_double(J); acc2 = alloc_double(J);
	nr_hits1 = alloc_int(J); nr_hits2 = alloc_int(J);
	nr_shots1 = alloc_int(J); nr_shots2 = alloc_int(J);
	nr_ships = alloc_int(J);

	//Parcurg fiecare meci de la 1 la J
	for (int i = 1; i <= J; i++) {
		scanf("%d%d", &n, &m);
		a = matrix_alloc(n, m);
		if (!a) {
			fprintf(stderr, "Eroare alocare a\n");
			return 0;
		}
		b = matrix_alloc(n, m);
		if (!b) {
			fprintf(stderr, "Eroare alocare a\n");
			return 0;
		}
		init(n, m, a); init(n, m, b);
		place_ships(n, m, a, b, &nr_ships[i]);

		print_matrix(n, m, a); printf("\n"); print_matrix(n, m, b);

		game(a, b, n, m, &acc1[i], &acc2[i], &nr_hits1[i]
		, &nr_shots1[i], &nr_hits2[i], &nr_shots2[i]);
		free_matrix(a, n);
		free_matrix(b, n);
	}
	calc_acc_total(&acc_total1, acc1, nr_ships, J);
	calc_acc_total(&acc_total2, acc2, nr_ships, J);
	//Dupa citirea datelor pentru meciuri mai raman caractere \n,
	//pe care le scot cu linia de mai jos
	int c;
	while ((c = getchar()) != '\n')
		;
	char *key = alloc_string(LEN);
	char *cuv = alloc_string(LEN);
	//Citesc cheia
	fgets(key, LEN, stdin); trim(key);
	int ok = 1;
	//Citesc fiecare cerinta, si o rezolv
	while (ok && strcmp(key, "Q") != 0) {
		fgets(cuv, LEN, stdin); trim(cuv);
		if (strcmp(cuv, "Q") == 0) {
			break;
		}
		if (key[0] != '-') {//Rezolv pentru cerinte criptate
			decrypt(key, cuv);
			if (cuv[0] == 'O') {
				//Pentru player1
				player_stats_crypt(cuv, key, acc1, acc_total1, nr_hits1
				, nr_shots1, J, nr_ships);
			} else {
				//Pentru player2
				player_stats_crypt(cuv, key, acc2, acc_total2, nr_hits2
				, nr_shots2, J, nr_ships);
			}
		} else {//Rezolv pentru cerinte necriptate
			if (cuv[0] == 'O') {
				//Pentru player1
				player_stats(cuv, acc1, acc_total1, nr_hits1
				, nr_shots1, J, nr_ships);
			} else {
				//Pentru player2
				player_stats(cuv, acc2, acc_total2, nr_hits2
				, nr_shots2, J, nr_ships);
			}
		}
	}
	free(key); free(cuv);
	free(acc1); free(acc2);
	free(nr_hits1); free(nr_hits2);
	free(nr_shots1); free(nr_shots2);
	free(nr_ships);
	return 0;
}
