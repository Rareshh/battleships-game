//Spinu Rares 311CA

#ifndef hill_cipher_h
#define hill_cipher_h

void trim(char *s);
int mod(int x, int n);
char *alloc_string(int len);
int **matrix_alloc2(int n, int m);
void init_matrix2(int n, int m, int **a);
void free_matrix2(int **a, int n);
int **matrix_multiplication(int **a, int **b, int n);
char *crypt1(char *key, char *cuv, int n);
char *crypt(char *key, char *cuv);
int determinant(int N, int **matrix);
int **tr(int **a, int n);
int **sub_mat(int **a, int n, int row, int col);
int **adj_mat(int **a, int n, int X);
char *decrypt1(char *key, char *cuv, int n);
char *decrypt(char *key, char *cuv);

#endif
