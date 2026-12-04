
#include <stdio.h>
#include <time.h>

#define MAX 64

// Traditional Matrix Multiplication
void traditional(int A[MAX][MAX], int B[MAX][MAX],
                 int C[MAX][MAX], int n) {

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {

            C[i][j] = 0;

            for (int k = 0; k < n; k++)
                C[i][j] += A[i][k] * B[k][j];
        }
    }
}

// Add two matrices
void add(int A[MAX][MAX], int B[MAX][MAX],
         int C[MAX][MAX], int n) {

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];
}

// Subtract two matrices
void subtract(int A[MAX][MAX], int B[MAX][MAX],
              int C[MAX][MAX], int n) {

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] - B[i][j];
}

// Strassen's Algorithm
void strassen(int A[MAX][MAX], int B[MAX][MAX],
              int C[MAX][MAX], int n) {

    if (n == 1) {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int k = n / 2;

    int A11[MAX][MAX], A12[MAX][MAX];
    int A21[MAX][MAX], A22[MAX][MAX];

    int B11[MAX][MAX], B12[MAX][MAX];
    int B21[MAX][MAX], B22[MAX][MAX];

    int M1[MAX][MAX], M2[MAX][MAX];
    int M3[MAX][MAX], M4[MAX][MAX];
    int M5[MAX][MAX], M6[MAX][MAX];
    int M7[MAX][MAX];

    int X[MAX][MAX], Y[MAX][MAX];

    int C11[MAX][MAX], C12[MAX][MAX];
    int C21[MAX][MAX], C22[MAX][MAX];

    // Divide matrices into four parts
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {

            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + k];
            A21[i][j] = A[i + k][j];
            A22[i][j] = A[i + k][j + k];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + k];
            B21[i][j] = B[i + k][j];
            B22[i][j] = B[i + k][j + k];
        }
    }

    // M1 = (A11 + A22) * (B11 + B22)
    add(A11, A22, X, k);
    add(B11, B22, Y, k);
    strassen(X, Y, M1, k);

    // M2 = (A21 + A22) * B11
    add(A21, A22, X, k);
    strassen(X, B11, M2, k);

    // M3 = A11 * (B12 - B22)
    subtract(B12, B22, Y, k);
    strassen(A11, Y, M3, k);

    // M4 = A22 * (B21 - B11)
    subtract(B21, B11, Y, k);
    strassen(A22, Y, M4, k);

    // M5 = (A11 + A12) * B22
    add(A11, A12, X, k);
    strassen(X, B22, M5, k);

    // M6 = (A21 - A11) * (B11 + B12)
    subtract(A21, A11, X, k);
    add(B11, B12, Y, k);
    strassen(X, Y, M6, k);

    // M7 = (A12 - A22) * (B21 + B22)
    subtract(A12, A22, X, k);
    add(B21, B22, Y, k);
    strassen(X, Y, M7, k);

    // Calculate result submatrices
    add(M1, M4, X, k);
    subtract(X, M5, Y, k);
    add(Y, M7, C11, k);

    add(M3, M5, C12, k);

    add(M2, M4, C21, k);

    subtract(M1, M2, X, k);
    add(X, M3, Y, k);
    add(Y, M6, C22, k);

    // Combine result
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {

            C[i][j] = C11[i][j];
            C[i][j + k] = C12[i][j];
            C[i + k][j] = C21[i][j];
            C[i + k][j + k] = C22[i][j];
        }
    }
}

// Display matrix
void display(int C[MAX][MAX], int n) {

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%d ", C[i][j]);

        printf("\n");
    }
}

int main() {

    int A[MAX][MAX], B[MAX][MAX];
    int C1[MAX][MAX], C2[MAX][MAX];

    int n;

    printf("Enter matrix size (power of 2): ");
    scanf("%d", &n);

    if (n < 1 || n > MAX || (n & (n - 1)) != 0) {
        printf("Invalid size! Enter a power of 2 up to 64.\n");
        return 1;
    }

    printf("\nEnter elements of Matrix A:\n");

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &A[i][j]);

    printf("\nEnter elements of Matrix B:\n");

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &B[i][j]);

    // Traditional multiplication
    clock_t start = clock();

    traditional(A, B, C1, n);

    clock_t end = clock();

    double traditionalTime =
        (double)(end - start) / CLOCKS_PER_SEC;

    // Strassen multiplication
    start = clock();

    strassen(A, B, C2, n);

    end = clock();

    double strassenTime =
        (double)(end - start) / CLOCKS_PER_SEC;

    printf("\nTraditional Multiplication Result:\n");
    display(C1, n);

    printf("\nStrassen Multiplication Result:\n");
    display(C2, n);

    printf("\n--- PERFORMANCE COMPARISON ---\n");

    printf("Traditional Time: %f seconds\n",
           traditionalTime);

    printf("Strassen Time: %f seconds\n",
           strassenTime);

    return 0;
}
