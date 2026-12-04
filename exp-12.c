
#include <stdio.h>
#include <string.h>

#define D 256
#define Q 101

void rabinKarp(char text[], char pattern[])
{
    int n = strlen(text);
    int m = strlen(pattern);

    int i, j;
    int p = 0;  // Pattern hash
    int t = 0;  // Text window hash
    int h = 1;
    int found = 0;

    if (m == 0 || m > n)
    {
        printf("Pattern not found.\n");
        return;
    }

    // Calculate h = D^(m-1) % Q
    for (i = 0; i < m - 1; i++)
        h = (h * D) % Q;

    // Calculate initial hash values
    for (i = 0; i < m; i++)
    {
        p = (D * p + pattern[i]) % Q;
        t = (D * t + text[i]) % Q;
    }

    // Slide the pattern over the text
    for (i = 0; i <= n - m; i++)
    {
        // Check hash values
        if (p == t)
        {
            // Verify characters to avoid hash collision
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

        // Calculate hash for next window
        if (i < n - m)
        {
            t = (D * (t - text[i] * h)
                 + text[i + m]) % Q;

            if (t < 0)
                t += Q;
        }
    }

    if (!found)
        printf("Pattern not found.\n");
}

int main()
{
    char text[1000];
    char pattern[100];

    printf("Enter the text: ");
    scanf("%999s", text);

    printf("Enter the pattern: ");
    scanf("%99s", pattern);

    rabinKarp(text, pattern);

    return 0;
}
