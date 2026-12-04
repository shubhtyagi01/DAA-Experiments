
#include <stdio.h>

int n, target;
int a[100], x[100];

void sumOfSubsets(int index, int currentSum, int remainingSum)
{
    if (currentSum == target)
    {
        printf("{ ");
        for (int i = 0; i < n; i++)
        {
            if (x[i] == 1)
                printf("%d ", a[i]);
        }
        printf("}\n");
        return;
    }

    if (index == n || currentSum > target ||
        currentSum + remainingSum < target)
        return;

    // Include the current element
    x[index] = 1;
    sumOfSubsets(index + 1,
                 currentSum + a[index],
                 remainingSum - a[index]);

    // Exclude the current element
    x[index] = 0;
    sumOfSubsets(index + 1,
                 currentSum,
                 remainingSum - a[index]);
}

int main()
{
    int total = 0;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter the elements in increasing order: ");
    for (int i = 0; i < n; i++)
    {
        scanf("%d", &a[i]);
        total += a[i];
    }

    printf("Enter target sum: ");
    scanf("%d", &target);

    printf("\nSubsets with sum %d are:\n", target);

    sumOfSubsets(0, 0, total);

    return 0;
}
