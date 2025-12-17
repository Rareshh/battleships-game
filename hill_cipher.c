//Spinu Rares 311CA
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "hill_cipher.h"

#define LEN 200

//Sterge caracterul \n de la finalul cuvantului
void trim(char *s)
{
	int n = strlen(s);
	if (s[n - 1] == '\n') {
		s[n - 1] = '\0';
	}
}

//Operatia de MOD care functioneaza conform cerintei ca in matematica
int mod(int x, int n)
{
	if (x % n < 0) {
		return (x % n) + n;
	}
	return x % n;
}

//Aloc memorie unui string
char *alloc_string(int len)
{
	char *s;

	s = (char *)malloc((len + 1) * sizeof(char));

	if (!s) {
		fprintf(stderr, "Eroare alocare a\n");
		exit(-1);
	}
	return s;
}

//Aloc memorie unei matrici
int **matrix_alloc2(int n, int m)
{
	int **a = (int **)malloc(n  * sizeof(int *));

	if (!a) {
		fprintf(stderr, "Eroare alocare\n");
		exit(-1);
	}

	for (int i = 0; i < n; i++) {
		a[i] = (int *)malloc(m * sizeof(int));
		if (!a[i]) {
			for (int j = i - 1; j >= 0; j--) {
				free(a[j]);
			}
			free(a);

			fprintf(stderr, "Eroare alocare\n");

			exit(-1);
		}
	}
	return a;
}

//Initializez matricea cu 0
void init_matrix2(int n, int m, int **a)
{
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			a[i][j] = 0;
		}
	}
}

//Eliberez memoria unei matrici
void free_matrix2(int **a, int n)
{
	for (int i = n - 1; i >= 0; i--) {
		free(a[i]);
	}
	free(a);
}

//Calculez produsul a doua matrici MOD 37
int **matrix_multiplication(int **a, int **b, int n)
{
	int **prod;
	prod = matrix_alloc2(n, 1);
	init_matrix2(n, 1, prod);

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			prod[i][0] = prod[i][0] + a[i][j] * b[j][0];
		}
		prod[i][0] = mod(prod[i][0], 37);
	}

	return prod;
}

//Criptez cuvantul atunci cand are lungimea egala cu radicalul lungimii cheii
char *crypt1(char *key, char *cuv, int n)
{
	int **mat_cuv = matrix_alloc2(n, 1);
	int **mat_key = matrix_alloc2(n, n);

	for (int i = 0; i < n; i++) {
		if (cuv[i] >= '0' && cuv[i] <= '9') {
			mat_cuv[i][0] = cuv[i] - 48;
		}

		if (cuv[i] >= 'A' && cuv[i] <= 'Z') {
			mat_cuv[i][0] = cuv[i] - 55;
		}

		if (cuv[i] == '.') {
			mat_cuv[i][0] = 36;
		}
	}

	int k = 0;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			if (key[k] >= '0' && key[k] <= '9') {
				mat_key[i][j] = key[k] - 48;
			}

			if (key[k] >= 'A' && key[k] <= 'Z') {
				mat_key[i][j] = key[k] - 55;
			}

			if (key[k] == '.') {
				mat_key[i][j] = 36;
			}
			k++;
		}
	}

	int **prod = matrix_multiplication(mat_key, mat_cuv, n);

	for (int i = 0; i < n; i++) {
		if (prod[i][0] <= 9) {
			cuv[i] = '0' + prod[i][0];
		} else if (prod[i][0] >= 10 && prod[i][0] <= 35) {
			cuv[i] = 'A' + (prod[i][0] - 10);
		} else {
			cuv[i] = '.';
		}
	}

	free_matrix2(mat_cuv, n);
	free_matrix2(mat_key, n);
	free_matrix2(prod, n);

	return cuv;
}

//Criptez orice cuvant indiferent de lungimea acestuia
char *crypt(char *key, char *cuv)
{
	int n = strlen(cuv);
	int m = strlen(key);

	if (n * n > m) {
		int j = 0, k = 0;
		char *tmp;
		char *key_copy = alloc_string(m);
		strcpy(key_copy, key);
		tmp = alloc_string((int)sqrt(m));

		while (n) {
			for (int i = 0; i < (int)sqrt(m); i++) {
				tmp[i] = cuv[k++];
			}
			tmp[(int)sqrt(m)] = '\0';
			crypt1(key_copy, tmp, (int)sqrt(m));

			for (int i = 0; i < (int)sqrt(m); i++) {
				cuv[j++] = tmp[i];
			}
			n = n - (int)sqrt(m);
			if (n < (int)sqrt(m) && n != 0) {
				m = n * n;
				key_copy[m] = '\0';
			}
		}
		free(key_copy);
		free(tmp);
		return cuv;
	} else if (n * n < m) {
		char *key_copy = alloc_string(m);
		strcpy(key_copy, key);
		m = n * n;
		key_copy[m] = '\0';
		crypt1(key_copy, cuv, n);
		free(key_copy);
		return cuv;
	} else if (n * n == m) {
		return crypt1(key, cuv, n);
	}
	return NULL;
}

//Creez transpusa unei matrici
int **tr(int **a, int n)
{
	int **tmp = matrix_alloc2(n, n);

	for (int j = 0; j < n; j++) {
		for (int i = 0; i < n; i++) {
			tmp[i][j] = a[j][i];
		}
	}
	return tmp;
}

//Creez matricea fara linia row si coloana col
int **sub_mat(int **a, int n, int row, int col)
{
	int **tmp = matrix_alloc2(n - 1, n - 1);
	int p = 0, q = 0;

	for (int i = 0; i < n; i++) {
		if (i == row) {
			continue;
		}
		q = 0;

		for (int j = 0; j < n; j++) {

			if (j == col) {
				continue;
			}

			tmp[p][q] = a[i][j];
			q++;
		}
		p++;
	}

	return tmp;
}

//Calculez determinantul unei matrici
int determinant(int n, int **a)
{
	if (n == 1) {
		return a[0][0];
	}

	int det = 0, sign = 1;

	for (int j = 0; j < n; j++) {
		int **tmp = (int **)sub_mat(a, n, 0, j);

		det = det + sign * a[0][j] * determinant(n - 1, tmp);

		free_matrix2(tmp, n - 1);
		sign = -1 * sign;
	}
	return det;
}

//Creez adjunta unei matrici
int **adj_mat(int **a, int n, int X)
{
	int **adj = matrix_alloc2(n, n);
	int sign;

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			if ((i + j) % 2 == 0) {
				sign = 1;
			} else {
				sign = -1;
			}
			int **tmp = sub_mat(a, n, i, j);
			int D = sign * determinant(n - 1, tmp);
			free_matrix2(tmp, n - 1);
			adj[i][j] = mod(D, 37);
			adj[i][j] = adj[i][j] * X;
			adj[i][j] = mod(adj[i][j], 37);
		}
	}
	return adj;
}

//Decriptez un cuvant care are lungimea egala cu radicalul lungimii cheii
char *decrypt1(char *key, char *cuv, int n)
{
	int **mat_cuv = matrix_alloc2(n, 1);
	int **mat_key = matrix_alloc2(n, n);

	for (int i = 0; i < n; i++) {
		if (cuv[i] >= '0' && cuv[i] <= '9') {
			mat_cuv[i][0] = cuv[i] - 48;
		}

		if (cuv[i] >= 'A' && cuv[i] <= 'Z') {
			mat_cuv[i][0] = cuv[i] - 55;
		}

		if (cuv[i] == '.') {
			mat_cuv[i][0] = 36;
		}
	}

	int k = 0;
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			if (key[k] >= '0' && key[k] <= '9') {
				mat_key[i][j] = key[k] - 48;
			}

			if (key[k] >= 'A' && key[k] <= 'Z') {
				mat_key[i][j] = key[k] - 55;
			}

			if (key[k] == '.') {
				mat_key[i][j] = 36;
			}
			k++;
		}
	}

	int D = determinant(n, mat_key);
	D = mod(D, 37);
	int ok = 1, X = 1;
	while (ok) {
		if ((D * X) % 37 == 1) {
			ok = 0;
			break;
		}
		X++;
	}

	int **tmp = tr(mat_key, n);
	free_matrix2(mat_key, n);
	mat_key = adj_mat(tmp, n, X);
	int **prod = matrix_multiplication(mat_key, mat_cuv, n);
	for (int i = 0; i < n; i++) {
		if (prod[i][0] <= 9) {
			cuv[i] = '0' + prod[i][0];
		} else if (prod[i][0] >= 10 && prod[i][0] <= 35) {
			cuv[i] = 'A' + (prod[i][0] - 10);
		} else {
			cuv[i] = '.';
		}
	}
	free_matrix2(mat_cuv, n);
	free_matrix2(mat_key, n);
	free_matrix2(prod, n);
	free_matrix2(tmp, n);

	return cuv;
}

//Decriptez un cuvant indiferent de lungimea acestuia
char *decrypt(char *key, char *cuv)
{
	int n = strlen(cuv);
	int m = strlen(key);

	if (n * n == m) {
		return decrypt1(key, cuv, n);
	} else if (n * n < m) {
		char *key_copy = alloc_string(m);
		strcpy(key_copy, key);
		m = n * n;
		key_copy[m] = '\0';
		decrypt1(key_copy, cuv, n);
		free(key_copy);
		return cuv;
	} else if (n * n > m) {
		int j = 0, k = 0;
		char *tmp;
		char *key_copy = alloc_string(m);
		strcpy(key_copy, key);
		tmp = alloc_string((int)sqrt(m));

		while (n) {
			for (int i = 0; i < (int)sqrt(m); i++) {
				tmp[i] = cuv[k++];
			}
			tmp[(int)sqrt(m)] = '\0';
			decrypt1(key_copy, tmp, (int)sqrt(m));

			for (int i = 0; i < (int)sqrt(m); i++) {
				cuv[j++] = tmp[i];
			}
			n = n - (int)sqrt(m);
			if (n < (int)sqrt(m) && n != 0) {
				m = n * n;
				key_copy[m] = '\0';
			}
		}
		free(key_copy);
		free(tmp);
		return cuv;
	}
	return NULL;
}
