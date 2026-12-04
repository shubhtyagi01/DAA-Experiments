
#include <stdio.h>

#define MAX 20

int n, capacity;
int weight[MAX], profit[MAX];

int bestBacktracking = 0;
int bestBranchBound = 0;

// Backtracking
void backtracking(int index, int currentWeight,
                  int currentProfit)
{
    if (currentWeight > capacity)
        return;

    if (currentProfit > bestBacktracking)
        bestBacktracking = currentProfit;

    if (index == n)
        return;

    // Include current item
    backtracking(index + 1,
                 currentWeight + weight[index],
                 currentProfit + profit[index]);

    // Exclude current item
    backtracking(index + 1,
                 currentWeight,
                 currentProfit);
}

// Calculate upper bound
double calculateBound(int index, int currentWeight,
                      int currentProfit)
{
    double bound = currentProfit;
    int remaining = capacity - currentWeight;

    for (int i = index; i < n; i++)
    {
        if (weight[i] <= remaining)
        {
            remaining -= weight[i];
            bound += profit[i];
        }
        else
        {
            bound += (double)profit[i] *
                     remaining / weight[i];
            break;
        }
    }

    return bound;
}

// Branch and Bound
void branchAndBound(int index, int currentWeight,
                    int currentProfit)
{
    if (currentWeight > capacity)
        return;

    if (currentProfit > bestBranchBound)
        bestBranchBound = currentProfit;

    if (index == n)
        return;

    double bound = calculateBound(index,
                                  currentWeight,
                                  currentProfit);

    if (bound <= bestBranchBound)
        return;

    // Include current item
    branchAndBound(index + 1,
                   currentWeight + weight[index],
                   currentProfit + profit[index]);

    // Exclude current item
    branchAndBound(index + 1,
                   currentWeight,
                   currentProfit);
}

int main()
{
    printf("Enter number of items: ");
    scanf("%d", &n);

    printf("Enter capacity of knapsack: ");
    scanf("%d", &capacity);

    printf("Enter weight and profit of each item:\n");

    for (int i = 0; i < n; i++)
    {
        printf("Item %d: ", i + 1);
        scanf("%d %d", &weight[i], &profit[i]);
    }

    backtracking(0, 0, 0);

    branchAndBound(0, 0, 0);

    printf("\nBacktracking Maximum Profit: %d",
           bestBacktracking);

    printf("\nBranch and Bound Maximum Profit: %d\n",
           bestBranchBound);

    return 0;
}
