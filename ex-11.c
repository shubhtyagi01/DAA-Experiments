
#include <stdio.h>

int max(int a, int b)
{
    return (a > b) ? a : b;
}

int main()
{
    int n, capacity;

    int weight[100], profit[100];
    int dp[101][1001];

    printf("Enter number of items: ");
    scanf("%d", &n);

    printf("Enter capacity of knapsack: ");
    scanf("%d", &capacity);

    printf("Enter weight and profit of each item:\n");

    for (int i = 1; i <= n; i++)
    {
        printf("Item %d: ", i);
        scanf("%d %d", &weight[i], &profit[i]);
    }

    // Initialize DP table
    for (int i = 0; i <= n; i++)
    {
        for (int w = 0; w <= capacity; w++)
        {
            if (i == 0 || w == 0)
                dp[i][w] = 0;

            else if (weight[i] <= w)
                dp[i][w] = max(
                    profit[i] + dp[i - 1][w - weight[i]],
                    dp[i - 1][w]
                );

            else
                dp[i][w] = dp[i - 1][w];
        }
    }

    printf("\nMaximum Profit = %d\n",
           dp[n][capacity]);

    // Display selected items
    printf("Selected items: ");

    int w = capacity;

    for (int i = n; i > 0; i--)
    {
        if (dp[i][w] != dp[i - 1][w])
        {
            printf("%d ", i);
            w = w - weight[i];
        }
    }

    printf("\n");

    return 0;
}
