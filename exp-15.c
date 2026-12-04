
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX 1000
#define PRIME 101

// NAIVE STRING MATCHING
void naiveSearch(char text[], char pattern[]) {

    int n = strlen(text);
    int m = strlen(pattern);
    int found = 0;

    printf("\nNaive String Matching:\n");

    for (int i = 0; i <= n - m; i++) {

        int j;

        for (j = 0; j < m; j++) {
            if (text[i + j] != pattern[j])
                break;
        }

        if (j == m) {
            printf("Pattern found at index %d\n", i);
            found = 1;
        }
    }

    if (!found)
        printf("Pattern not found!\n");
}

// RABIN-KARP ALGORITHM
void rabinKarp(char text[], char pattern[]) {

    int n = strlen(text);
    int m = strlen(pattern);

    int d = 256;
    int h = 1;
    int p = 0;
    int t = 0;
    int found = 0;

    printf("\nRabin-Karp Algorithm:\n");

    for (int i = 0; i < m - 1; i++)
        h = (h * d) % PRIME;

    for (int i = 0; i < m; i++) {
        p = (d * p + pattern[i]) % PRIME;
        t = (d * t + text[i]) % PRIME;
    }

    for (int i = 0; i <= n - m; i++) {

        if (p == t) {

            int j;

            for (j = 0; j < m; j++) {
                if (text[i + j] != pattern[j])
                    break;
            }

            if (j == m) {
                printf("Pattern found at index %d\n", i);
                found = 1;
            }
        }

        if (i < n - m) {

            t = (d * (t - text[i] * h)
                 + text[i + m]) % PRIME;

            if (t < 0)
                t += PRIME;
        }
    }

    if (!found)
        printf("Pattern not found!\n");
}

// BUILD LPS ARRAY FOR KMP
void computeLPS(char pattern[], int m, int lps[]) {

    int len = 0;
    int i = 1;

    lps[0] = 0;

    while (i < m) {

        if (pattern[i] == pattern[len]) {

            len++;
            lps[i] = len;
            i++;
        }
        else {

            if (len != 0)
                len = lps[len - 1];

            else {
                lps[i] = 0;
                i++;
            }
        }
    }
}

// KMP STRING MATCHING
void kmpSearch(char text[], char pattern[]) {

    int n = strlen(text);
    int m = strlen(pattern);

    int lps[m];

    computeLPS(pattern, m, lps);

    int i = 0;
    int j = 0;
    int found = 0;

    printf("\nKMP Algorithm:\n");

    while (i < n) {

        if (text[i] == pattern[j]) {
            i++;
            j++;
        }

        if (j == m) {

            printf("Pattern found at index %d\n", i - j);

            found = 1;
            j = lps[j - 1];
        }

        else if (i < n && text[i] != pattern[j]) {

            if (j != 0)
                j = lps[j - 1];

            else
                i++;
        }
    }

    if (!found)
        printf("Pattern not found!\n");
}

// MAIN FUNCTION
int main() {

    char text[MAX], pattern[MAX];

    printf("Enter the text: ");
    scanf("%999s", text);

    printf("Enter the pattern: ");
    scanf("%999s", pattern);

    int n = strlen(text);
    int m = strlen(pattern);

    if (m == 0 || m > n) {
        printf("Invalid pattern length!\n");
        return 1;
    }

    clock_t start, end;
    double naiveTime, rkTime, kmpTime;

    // Naive timing
    start = clock();
    naiveSearch(text, pattern);
    end = clock();

    naiveTime = (double)(end - start) / CLOCKS_PER_SEC;

    // Rabin-Karp timing
    start = clock();
    rabinKarp(text, pattern);
    end = clock();

    rkTime = (double)(end - start) / CLOCKS_PER_SEC;

    // KMP timing
    start = clock();
    kmpSearch(text, pattern);
    end = clock();

    kmpTime = (double)(end - start) / CLOCKS_PER_SEC;

    // Performance comparison
    printf("\n----- PERFORMANCE COMPARISON -----\n");

    printf("Naive Algorithm: %f seconds\n", naiveTime);

    printf("Rabin-Karp Algorithm: %f seconds\n", rkTime);

    printf("KMP Algorithm: %f seconds\n", kmpTime);

    return 0;
}
