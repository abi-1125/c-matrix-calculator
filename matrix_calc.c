#include <stdio.h>

#define MAX 10

void read_matrix(int r, int c, int m[MAX][MAX], const char *name) {
    printf("Enter elements of %s (%dx%d):\n", name, r, c);
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            printf("%s[%d][%d]: ", name, i, j);
            scanf("%d", &m[i][j]);
        }
    }
}

void print_matrix(int r, int c, int m[MAX][MAX]) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            printf("%6d ", m[i][j]);
        }
        printf("\n");
    }
}

void add_matrices(int r, int c, int a[MAX][MAX], int b[MAX][MAX], int res[MAX][MAX]) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            res[i][j] = a[i][j] + b[i][j];
        }
    }
}

void sub_matrices(int r, int c, int a[MAX][MAX], int b[MAX][MAX], int res[MAX][MAX]) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            res[i][j] = a[i][j] - b[i][j];
        }
    }
}

void mul_matrices(int r1, int c1, int a[MAX][MAX], int r2, int c2, int b[MAX][MAX], int res[MAX][MAX]) {
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c2; j++) {
            res[i][j] = 0;
            for (int k = 0; k < c1; k++) {
                res[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    (void)r2;
}

void transpose_matrix(int r, int c, int a[MAX][MAX], int res[MAX][MAX]) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            res[j][i] = a[i][j];
        }
    }
}

int main(void) {
    int choice;
    int a[MAX][MAX], b[MAX][MAX], res[MAX][MAX];
    int r1, c1, r2, c2;

    while (1) {
        printf("\n=== Matrix Calculator (Max %dx%d) ===\n", MAX, MAX);
        printf("1. Add Matrices (A + B)\n");
        printf("2. Subtract Matrices (A - B)\n");
        printf("3. Multiply Matrices (A x B)\n");
        printf("4. Transpose Matrix (A^T)\n");
        printf("5. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Exiting.\n");
            break;
        }

        if (choice == 5) {
            printf("Goodbye!\n");
            break;
        }

        switch (choice) {
            case 1:
            case 2:
                printf("Enter rows and columns (1-%d): ", MAX);
                scanf("%d %d", &r1, &c1);
                if (r1 <= 0 || r1 > MAX || c1 <= 0 || c1 > MAX) {
                    printf("Invalid dimensions.\n");
                    break;
                }
                read_matrix(r1, c1, a, "A");
                read_matrix(r1, c1, b, "B");
                if (choice == 1) {
                    add_matrices(r1, c1, a, b, res);
                    printf("\nResult (A + B):\n");
                } else {
                    sub_matrices(r1, c1, a, b, res);
                    printf("\nResult (A - B):\n");
                }
                print_matrix(r1, c1, res);
                break;

            case 3:
                printf("Enter rows and columns of Matrix A (1-%d): ", MAX);
                scanf("%d %d", &r1, &c1);
                printf("Enter rows and columns of Matrix B (1-%d): ", MAX);
                scanf("%d %d", &r2, &c2);
                if (r1 <= 0 || r1 > MAX || c1 <= 0 || c1 > MAX ||
                    r2 <= 0 || r2 > MAX || c2 <= 0 || c2 > MAX) {
                    printf("Invalid dimensions.\n");
                    break;
                }
                if (c1 != r2) {
                    printf("Cannot multiply: columns of A (%d) must equal rows of B (%d).\n", c1, r2);
                    break;
                }
                read_matrix(r1, c1, a, "A");
                read_matrix(r2, c2, b, "B");
                mul_matrices(r1, c1, a, r2, c2, b, res);
                printf("\nResult (A x B):\n");
                print_matrix(r1, c2, res);
                break;

            case 4:
                printf("Enter rows and columns of Matrix A (1-%d): ", MAX);
                scanf("%d %d", &r1, &c1);
                if (r1 <= 0 || r1 > MAX || c1 <= 0 || c1 > MAX) {
                    printf("Invalid dimensions.\n");
                    break;
                }
                read_matrix(r1, c1, a, "A");
                transpose_matrix(r1, c1, a, res);
                printf("\nTranspose (A^T):\n");
                print_matrix(c1, r1, res);
                break;

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}
