
#include <stdio.h>
#include <string.h>
#include <time.h>

void naiveSearch(char text[], char pattern[])
{
    int n = strlen(text);
    int m = strlen(pattern);
    int found = 0;

    printf("\nNaive String Matching:\n");

    for (int i = 0; i <= n - m; i++)
    {
        int j;

        for (j = 0; j < m; j++)
        {
            if (text[i + j] != pattern[j])
                break;
        }

        if (j == m)
        {
            printf("Pattern found at index %d\n", i);
            found = 1;
        }
    }

    if (!found)
        printf("Pattern not found.\n");
}

void rabinKarp(char text[], char pattern[])
{
    int n = strlen(text);
    int m = strlen(pattern);
    int d = 256, q = 101;
    int p = 0, t = 0, h = 1;
    int found = 0;

    printf("\nRabin-Karp String Matching:\n");

    if (m == 0 || m > n)
    {
        printf("Pattern not found.\n");
        return;
    }

    for (int i = 0; i < m - 1; i++)
        h = (h * d) % q;

    for (int i = 0; i < m; i++)
    {
        p = (d * p + pattern[i]) % q;
        t = (d * t + text[i]) % q;
    }

    for (int i = 0; i <= n - m; i++)
    {
        if (p == t)
        {
            int j;

            for (j = 0; j < m; j++)
            {
                if (text[i + j] != pattern[j])
                    break;
            }

            if (j == m)
            {
                printf("Pattern found at index %d\n", i);
                found = 1;
            }
        }

        if (i < n - m)
        {
            t = (d * (t - text[i] * h)
                 + text[i + m]) % q;

            if (t < 0)
                t += q;
        }
    }

    if (!found)
        printf("Pattern not found.\n");
}

void computeLPS(char pattern[], int m, int lps[])
{
    int len = 0;
    int i = 1;

    lps[0] = 0;

    while (i < m)
    {
        if (pattern[i] == pattern[len])
        {
            len++;
            lps[i] = len;
            i++;
        }
        else if (len != 0)
        {
            len = lps[len - 1];
        }
        else
        {
            lps[i] = 0;
            i++;
        }
    }
}

void KMP(char text[], char pattern[])
{
    int n = strlen(text);
    int m = strlen(pattern);
    int lps[100];
    int i = 0, j = 0, found = 0;

    printf("\nKMP String Matching:\n");

    if (m == 0 || m > n)
    {
        printf("Pattern not found.\n");
        return;
    }

    computeLPS(pattern, m, lps);

    while (i < n)
    {
        if (text[i] == pattern[j])
        {
            i++;
            j++;
        }

        if (j == m)
        {
            printf("Pattern found at index %d\n", i - j);
            found = 1;
            j = lps[j - 1];
        }
        else if (i < n && text[i] != pattern[j])
        {
            if (j != 0)
                j = lps[j - 1];
            else
                i++;
        }
    }

    if (!found)
        printf("Pattern not found.\n");
}

int main()
{
    char text[1000], pattern[100];

    printf("Enter the text: ");
    scanf("%999s", text);

    printf("Enter the pattern: ");
    scanf("%99s", pattern);

    clock_t start, end;
    double timeTaken;

    start = clock();
    naiveSearch(text, pattern);
    end = clock();
    timeTaken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Naive execution time: %lf seconds\n", timeTaken);

    start = clock();
    rabinKarp(text, pattern);
    end = clock();
    timeTaken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Rabin-Karp execution time: %lf seconds\n", timeTaken);

    start = clock();
    KMP(text, pattern);
    end = clock();
    timeTaken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("KMP execution time: %lf seconds\n", timeTaken);

    return 0;
}
