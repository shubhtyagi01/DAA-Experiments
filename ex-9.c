
#include <stdio.h>
#include <stdlib.h>

int board[20][20];
int n, solutionCount = 0;

int isSafe(int row, int col)
{
    int i, j;

    // Check same column
    for (i = 0; i < row; i++)
        if (board[i][col] == 1)
            return 0;

    // Check upper-left diagonal
    for (i = row - 1, j = col - 1;
         i >= 0 && j >= 0; i--, j--)
        if (board[i][j] == 1)
            return 0;

    // Check upper-right diagonal
    for (i = row - 1, j = col + 1;
         i >= 0 && j < n; i--, j++)
        if (board[i][j] == 1)
            return 0;

    return 1;
}

void printBoard()
{
    solutionCount++;

    printf("\nSolution %d:\n", solutionCount);

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (board[i][j] == 1)
                printf("Q ");
            else
                printf(". ");
        }
        printf("\n");
    }
}

void solveNQueens(int row)
{
    if (row == n)
    {
        printBoard();
        return;
    }

    for (int col = 0; col < n; col++)
    {
        if (isSafe(row, col))
        {
            board[row][col] = 1;

            solveNQueens(row + 1);

            // Backtrack
            board[row][col] = 0;
        }
    }
}

int main()
{
    printf("Enter number of queens: ");
    scanf("%d", &n);

    if (n < 1 || n > 20)
    {
        printf("Please enter N between 1 and 20.\n");
        return 0;
    }

    solveNQueens(0);

    if (solutionCount == 0)
        printf("\nNo solution exists.\n");
    else
        printf("\nTotal solutions: %d\n", solutionCount);

    return 0;
}
