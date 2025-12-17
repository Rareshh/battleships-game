//Spinu Rares 311CA

#include<stdio.h>
#include<stdlib.h>
#include "game.h"

//Aloc memorie unui vector de int
int *alloc_int(int n)
{
	int *v = (int *)malloc((n + 1) * sizeof(int));
	if (!v) {
		fprintf(stderr, "Eroare alocare\n");
		exit(-1);
	}

	return v;
}

//Aloc memorie unui vector de double
double *alloc_double(int n)
{
	double *v = (double *)malloc((n + 1) * sizeof(double));
	if (!v) {
		fprintf(stderr, "Eroare alocare\n");
		exit(-1);
	}

	return v;
}

//Aloc memorie unei matrici
int **matrix_alloc(int n, int m)
{
	int **a = (int **)malloc((n + 1) * sizeof(int *));

	if (!a) {
		fprintf(stderr, "Eroare alocare\n");
		exit(-1);
	}

	for (int i = 1; i <= n; i++) {
		a[i] = (int *)malloc((m + 1) * sizeof(int));
		if (!a[i]) {
			for (int j = i - 1; j >= 1; j--) {
				free(a[j]);
			}
			free(a);

			fprintf(stderr, "Eroare alocare\n");

			exit(-1);
		}
	}
	return a;
}

//Eliberez memoria unei matrici
void free_matrix(int **a, int n)
{
	for (int i = n; i >= 1; i--) {
		free(a[i]);
	}

	free(a);
}

//Initializez elementele unei matrici cu 0
void init(int n, int m, int **a)
{
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			a[i][j] = 0;
		}
	}
}

//Marchez in matrice unde se afla nava Albacore
void place_A(int x, int y, int **a)
{
	a[x][y] = 1;
}

//Marchez in matrice unde se afla nava Laffey
void place_L(int x, int y, char o, int **a)
{
	if (o == 'H') {
		for (int i = y; i <= y + 1; i++) {
			a[x][i] = 2;
		}
		a[x][y] = 2 + 5;
	} else {
		for (int i = x; i >= x - 1; i--) {
			a[i][y] = 2;
		}
		a[x][y] = 2 - 6;
	}

}

//Marchez in matrice unde se afla nava Belfast
void place_B(int x, int y, char o, int **a)
{
	if (o == 'H') {
		for (int i = y; i <= y + 2; i++) {
			a[x][i] = 3;
		}
		a[x][y] = 3 + 5;
	} else {
		for (int i = x; i >= x - 2; i--) {
			a[i][y] = 3;
		}
		a[x][y] = 3 - 6;
	}
}

//Marchez in matrice unde se afla nava Yamato
void place_Y(int x, int y, char o, int **a)
{
	if (o == 'H') {
		for (int i = y; i <= y + 3; i++) {
			a[x][i] = 4;
		}
		a[x][y] = 4 + 5;
	} else {
		for (int i = x; i >= x - 3; i--) {
			a[i][y] = 4;
		}
		a[x][y] = 4 - 6;
	}
}

//Marchez in matrice unde se afla nava Shinano
void place_S(int x, int y, char o, int **a)
{
	if (o == 'H') {
		for (int i = y; i <= y + 4; i++) {
			a[x][i] = 5;
		}
		a[x][y] = 5 + 5;
	} else {
		for (int i = x; i >= x - 4; i--) {
			a[i][y] = 5;
		}
		a[x][y] = 5 - 6;
	}
}

//Verific daca o nava respectiva poate fi amplasata pe pozitia (X, Y)
int is_valid(int x, int y, int l, char o, int **a)
{
	if (o == 'H') {
		for (int i = y; i < y + l; i++) {
			if (a[x][i] != 0) {
				return 0;
			}
		}
	} else {
		for (int i = x; i > x - l; i--) {
			if (a[i][y] != 0) {
				return 0;
			}
		}
	}
	return 1;
}

//Citesc navele si coordonatele acestora de la stdin, apoi le pun in matrice,
//daca pozitia este valida
void player(int **a, int *nr_A, int *nr_L,
			int *nr_B, int *nr_Y, int *nr_S, int m, int n)
{
	int x, y;
	char t, o;
	while (1) {
		scanf(" %c %c%d%d", &t, &o, &x, &y);
		if (t == 'A') {
			if (o == 'H' && (y > m || !is_valid(x, y, 1, o, a))) {
				printf("Nava Albacore nu poate fi amplasata orizontal "
				"la coordonatele (%d, %d).\n", x, y);
				continue;
			}
			if (o == 'V' && (x > n || !is_valid(x, y, 1, o, a))) {
				printf("Nava Albacore nu poate fi amplasata vertical "
				"la coordonatele (%d, %d).\n", x, y);
				continue;
			}
			place_A(x, y, a); (*nr_A)--;
			break;
		}
		if (t == 'L') {
			if (o == 'H' && (y + 1 > m || !is_valid(x, y, 2, o, a))) {
				printf("Nava Laffey nu poate fi amplasata orizontal "
				"la coordonatele (%d, %d).\n", x, y);
				continue;
			}
			if (o == 'V' && (x - 1 < 1 || x > n || !is_valid(x, y, 2, o, a))) {
				printf("Nava Laffey nu poate fi amplasata vertical "
				"la coordonatele (%d, %d).\n", x, y);
				continue;
			}
			place_L(x, y, o, a); (*nr_L)--;
			break;
		}
		if (t == 'B') {
			if (o == 'H' && (y + 2 > m || !is_valid(x, y, 3, o, a))) {
				printf("Nava Belfast nu poate fi amplasata orizontal "
				"la coordonatele (%d, %d).\n", x, y);
				continue;
			}
			if (o == 'V' && (x - 2 < 1 || x > n || !is_valid(x, y, 3, o, a))) {
				printf("Nava Belfast nu poate fi amplasata vertical "
				"la coordonatele (%d, %d).\n", x, y);
				continue;
			}
			place_B(x, y, o, a); (*nr_B)--;
			break;
		}
		if (t == 'Y') {
			if (o == 'H' && (y + 3 > m || !is_valid(x, y, 4, o, a))) {
				printf("Nava Yamato nu poate fi amplasata orizontal "
				"la coordonatele (%d, %d).\n", x, y);
				continue;
			}
			if (o == 'V' && (x - 3 < 1 || x > n || !is_valid(x, y, 4, o, a))) {
				printf("Nava Yamato nu poate fi amplasata vertical "
				"la coordonatele (%d, %d).\n", x, y);
				continue;
			}
			place_Y(x, y, o, a); (*nr_Y)--;
			break;
		}
		if (t == 'S') {
			if (o == 'H' && (y + 4 > m || !is_valid(x, y, 5, o, a))) {
				printf("Nava Shinano nu poate fi amplasata orizontal "
				"la coordonatele (%d, %d).\n", x, y);
				continue;
			}
			if (o == 'V' && (x - 4 < 1 || x > n || !is_valid(x, y, 5, o, a))) {
				printf("Nava Shinano nu poate fi amplasata vertical "
				"la coordonatele (%d, %d).\n", x, y);
				continue;
			}
			place_S(x, y, o, a); (*nr_S)--;
			break;
		}
	}
}

//Calculez numarul de nave si apelez functia player() pentru fiecare jucator
//pana cand nu mai sunt nave de pus
void place_ships(int n, int m, int **a, int **b, int *ships_total)
{
	int nr_A = 2 * (n * m / 20);
	int nr_L = 2 * (n * m / 30);
	int nr_B = 2 * (n * m / 40);
	int nr_Y = 2 * (n * m / 55);
	int nr_S = 2 * (n * m / 70);
	*ships_total = nr_A + nr_L + nr_B + nr_Y + nr_S;

	while (nr_A > 0 || nr_L > 0 || nr_B > 0 || nr_Y > 0 || nr_S > 0) {
		player(a, &nr_A, &nr_L, &nr_B, &nr_Y, &nr_S, m, n);
		player(b, &nr_A, &nr_L, &nr_B, &nr_Y, &nr_S, m, n);
	}
}

//Afisez daca coordonatele (X, Y) au fost deja atacate
void already_hit(int x, int y, int p, int *nr_miss1, int *nr_miss2)
{
	printf("Coordonatele (%d, %d) au fost deja atacate "
		"de jucatorul %d.\n", x, y, p);
	if (p == 1) {
		(*nr_miss1)++;
	} else {
		(*nr_miss2)++;
	}
}

//Afisez daca lovitura la coordonatele (X, Y) a fost ratata
void miss_shot(int x, int y, int **a, int p, int *nr_miss1, int *nr_miss2)
{
	printf("Jucatorul %d a ratat o lovitura la "
		"coordonatele (%d, %d).\n", p, x, y);
	a[x][y] = -10;
	if (p == 1) {
		(*nr_miss1)++;
	} else {
		(*nr_miss2)++;
	}
}

//Afisez daca jucatorul a lovit o nava Albacore
void hit_A(int x, int y, int **a, int p, int *nr_hits1, int *nr_hits2)
{
	printf("Jucatorul %d a distrus o nava Albacore plasata "
		"intre coordonatele (%d, %d) si (%d, %d).\n", p, x, y, x, y);
	a[x][y] = -10;
	if (p == 1) {
		(*nr_hits1)++;
	} else {
		(*nr_hits2)++;
	}
}

//Afisez daca jucatorul a lovit o nava Laffey
void hit_L(int x, int y, int **a, int p, int *nr_hits1, int *nr_hits2)
{
	if (a[x][y] - 5 == 2) {
		printf("Jucatorul %d a distrus o nava Laffey plasata "
		"intre coordonatele (%d, %d) si (%d, %d).\n", p, x, y, x, y + 1);
		for (int i = y + 1; i <= y + 1; i++) {
			if (a[x][i] == 2) {
				a[x][i] = 0;
			}
		}
		a[x][y] = -10;
	} else if (a[x][y] == 2) {
		printf("Jucatorul %d a lovit o nava Laffey "
		"la coordonatele (%d, %d).\n", p, x, y);
		a[x][y] = -10;
	} else if (a[x][y] + 6 == 2) {
		printf("Jucatorul %d a distrus o nava Laffey plasata "
		"intre coordonatele (%d, %d) si (%d, %d).\n", p, x, y, x - 1, y);
		for (int i = x - 1; i >= x - 1; i--) {
			if (a[i][y] == 2) {
				a[i][y] = 0;
			}
		}
		a[x][y] = -10;
	}
	if (p == 1) {
		(*nr_hits1)++;
	} else {
		(*nr_hits2)++;
	}
}

//Afisez daca jucatorul a lovit o nava Belfast
void hit_B(int x, int y, int **a, int p, int *nr_hits1, int *nr_hits2)
{
	if (a[x][y] - 5 == 3) {
		printf("Jucatorul %d a distrus o nava Belfast plasata "
			"intre coordonatele (%d, %d) si (%d, %d).\n", p, x, y, x, y + 2);
		for (int i = y + 1; i <= y + 2; i++) {
			if (a[x][i] == 3) {
				a[x][i] = 0;
			}
		}
		a[x][y] = -10;
	} else if (a[x][y] == 3) {
		printf("Jucatorul %d a lovit o nava Belfast "
		"la coordonatele (%d, %d).\n", p, x, y);
		a[x][y] = -10;
	} else if (a[x][y] + 6 == 3) {
		printf("Jucatorul %d a distrus o nava Belfast plasata "
		"intre coordonatele (%d, %d) si (%d, %d).\n", p, x, y, x - 2, y);
		for (int i = x - 1; i >= x - 2; i--) {
			if (a[i][y] == 3) {
				a[i][y] = 0;
			}
		}
		a[x][y] = -10;
	}
	if (p == 1) {
		(*nr_hits1)++;
	} else {
		(*nr_hits2)++;
	}
}

//Afisez daca jucatorul a lovit o nava Yamato
void hit_Y(int x, int y, int **a, int p, int *nr_hits1, int *nr_hits2)
{
	if (a[x][y] - 5 == 4) {
		printf("Jucatorul %d a distrus o nava Yamato plasata "
		"intre coordonatele (%d, %d) si (%d, %d).\n", p, x, y, x, y + 3);
		for (int i = y + 1; i <= y + 3; i++) {
			if (a[x][i] == 4) {
				a[x][i] = 0;
			}
		}
		a[x][y] = -10;
	} else if (a[x][y] == 4) {
		printf("Jucatorul %d a lovit o nava Yamato "
		"la coordonatele (%d, %d).\n", p, x, y);
		a[x][y] = -10;
	} else if (a[x][y] + 6 == 4) {
		printf("Jucatorul %d a distrus o nava Yamato plasata "
		"intre coordonatele (%d, %d) si (%d, %d).\n", p, x, y, x - 3, y);
		for (int i = x - 1; i >= x - 3; i--) {
			if (a[i][y] == 4) {
				a[i][y] = 0;
			}
		}
		a[x][y] = -10;
	}
	if (p == 1) {
		(*nr_hits1)++;
	} else {
		(*nr_hits2)++;
	}
}

//Afisez daca jucatorul a lovit o nava Shinano
void hit_S(int x, int y, int **a, int p, int *nr_hits1, int *nr_hits2)
{
	if (a[x][y] - 5 == 5) {
		printf("Jucatorul %d a distrus o nava Shinano plasata "
		"intre coordonatele (%d, %d) si (%d, %d).\n", p, x, y, x, y + 4);
		for (int i = y + 1; i <= y + 4; i++) {
			if (a[x][i] == 5) {
				a[x][i] = 0;
			}
		}
		a[x][y] = -10;
	} else if (a[x][y] == 5) {
		printf("Jucatorul %d a lovit o nava Shinano "
		"la coordonatele (%d, %d).\n", p, x, y);
		a[x][y] = -10;
	} else if (a[x][y] + 6 == 5) {
		printf("Jucatorul %d a distrus o nava Shinano plasata "
		"intre coordonatele (%d, %d) si (%d, %d).\n", p, x, y, x - 4, y);
		for (int i = x - 1; i >= x - 4; i--) {
			if (a[i][y] == 5) {
				a[i][y] = 0;
			}
		}
		a[x][y] = -10;
	}
	if (p == 1) {
		(*nr_hits1)++;
	} else {
		(*nr_hits2)++;
	}
}

//Verific ce se afla la coordonatele (X, Y) in urma unui atac
void attack(int x, int y, int **a, int p, int *miss, int *hits)
{
	int nr_hits1 = 0, nr_hits2 = 0, nr_miss1 = 0, nr_miss2 = 0;

	if (a[x][y] == -10) {
		already_hit(x, y, p, &nr_miss1, &nr_miss2);
	}
	if (a[x][y] == 0) {
		miss_shot(x, y, a, p, &nr_miss1, &nr_miss2);
	}
	if (a[x][y] == 1) {
		hit_A(x, y, a, p, &nr_hits1, &nr_hits2);
	}
	if (a[x][y] == 2 || a[x][y] - 5 == 2 || a[x][y] + 6 == 2) {
		hit_L(x, y, a, p, &nr_hits1, &nr_hits2);
	}

	if (a[x][y] == 3 || a[x][y] - 5 == 3 || a[x][y] + 6 == 3) {
		hit_B(x, y, a, p, &nr_hits1, &nr_hits2);
	}

	if (a[x][y] == 4 || a[x][y] - 5 == 4 || a[x][y] + 6 == 4) {
		hit_Y(x, y, a, p, &nr_hits1, &nr_hits2);
	}

	if (a[x][y] == 5 || a[x][y] - 5 == 5 || a[x][y] + 6 == 5) {
		hit_S(x, y, a, p, &nr_hits1, &nr_hits2);
	}
	if (p == 1) {
		*miss = nr_miss1;
		*hits = nr_hits1;
	} else {
		*miss = nr_miss2;
		*hits = nr_hits2;
	}
}

//Verific daca unul dintre jucatori a castigat
int test(int n, int m, int **a)
{
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			if (a[i][j] != 0 && a[i][j] != -10) {
				return 0;
			}
		}
	}
	return 1;
}

//Citesc atacurile de la stdin, si le prelucrez
void game(int **a, int **b, int n, int m, double *acc1, double
*acc2, int *nr_hits1, int *nr_shots1, int *nr_hits2, int *nr_shots2)
{
	int x, y, ok = 1;
	int nr_total1 = 0, nr_total2 = 0, hits1 = 0, hits2 = 0;
	int miss = 0, hits = 0;

	while (ok) {
		scanf("%d%d", &x, &y);
		attack(x, y, b, 1, &miss, &hits);
		nr_total1 = nr_total1 + miss + hits;
		hits1 = hits1 + hits;
		miss = 0;
		hits = 0;
		if (test(n, m, b) == 1) {
			printf("Jucatorul 1 a castigat.\n");
			ok = 0;
			continue;
		}

		scanf("%d%d", &x, &y);
		attack(x, y, a, 2, &miss, &hits);
		nr_total2 = nr_total2 + miss + hits;
		hits2 = hits2 + hits;
		miss = 0;
		hits = 0;
		if (test(n, m, a) == 1) {
			printf("Jucatorul 2 a castigat.\n");
			ok = 0;
			continue;
		}
	}

	*acc1 = (double)hits1 / nr_total1 * 100;
	*acc2 = (double)hits2 / nr_total2 * 100;
	*nr_hits1 = hits1;
	*nr_hits2 = hits2;
	*nr_shots1 = nr_total1;
	*nr_shots2 = nr_total2;

}

//Afisez tabla unui jucator, cu navele puse
void print_matrix(int n, int m, int **a)
{
	for (int i = 1; i <= n; i++) {
		for (int j = 1; j <= m; j++) {
			if (a[i][j] > 5) {
				printf("%d ", a[i][j] - 5);
			} else if (a[i][j] < 0) {
				printf("%d ", a[i][j] + 6);
			} else {
				printf("%d ", a[i][j]);
			}
		}
		printf("\n");
	}
}
