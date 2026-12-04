
#include <stdio.h>
#include <limits.h>

#define MAX 20

// Print optimal parenthesization
void printParenthesis(int s[MAX][MAX],
                      int i, int j) {

    if (i == j) {
        printf("A%d", i);
        return;
    }

    printf("(");

    printParenthesis(s, i, s[i][j]);

    printParenthesis(s, s[i][j] + 1, j);

    printf(")");
}

// Matrix Chain Multiplication
void matrixChainOrder(int p[], int n) {

    int m[MAX][MAX];
    int s[MAX][MAX];

    // Initialize diagonal elements
    for (int i = 1; i <= n; i++)
        m[i][i] = 0;

    // Calculate minimum multiplication cost
    for (int length = 2; length <= n; length++) {

        for (int i = 1; i <= n - length + 1; i++) {

            int j = i + length - 1;

            m[i][j] = INT_MAX;

            for (int k = i; k < j; k++) {

                long long cost =
                    (long long)m[i][k] +
                    m[k + 1][j] +
                    (long long)p[i - 1] *
                    p[k] * p[j];

                if (cost < m[i][j]) {

                    m[i][j] = (int)cost;

                    s[i][j] = k;
                }
            }
        }
    }

    // Display minimum multiplication cost
    printf("\nMinimum Number of Multiplications: %d\n",
           m[1][n]);

    // Display optimal parenthesization
    printf("\nOptimal Parenthesization: ");

    printParenthesis(s, 1, n);

    printf("\n");

    // Display DP table
    printf("\nDP Table:\n");

    for (int i = 1; i <= n; i++) {

        for (int j = 1; j <= n; j++) {

            if (j < i)
                printf("   -   ");

            else
                printf("%6d ", m[i][j]);
        }

        printf("\n");
    }
}

// Main Function
int main() {

    int n;
    int p[MAX];

    printf("Enter number of matrices: ");
    scanf("%d", &n);

    if (n < 1 || n >= MAX) {
        printf("Invalid number of matrices!\n");
        return 1;
    }

    printf("\nEnter dimensions of matrices:\n");

    printf("Enter %d dimensions:\n", n + 1);

    for (int i = 0; i <= n; i++) {

        scanf("%d", &p[i]);

        if (p[i] <= 0) {
            printf("Invalid dimension!\n");
            return 1;
        }
    }

    matrixChainOrder(p, n);

    return 0;
}
