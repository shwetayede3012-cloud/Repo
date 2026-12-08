
#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int board[MAX][MAX];
int n;

int isSafe(int row, int col)
{
    int i, j;

    // Check same column
    for (i = 0; i < row; i++)
    {
        if (board[i][col] == 1)
            return 0;
    }

    // Check upper-left diagonal
    for (i = row - 1, j = col - 1;
         i >= 0 && j >= 0; i--, j--)
    {
        if (board[i][j] == 1)
            return 0;
    }

    // Check upper-right diagonal
    for (i = row - 1, j = col + 1;
         i >= 0 && j < n; i--, j++)
    {
        if (board[i][j] == 1)
            return 0;
    }

    return 1;
}

int solveNQueens(int row)
{
    if (row == n)
        return 1;

    for (int col = 0; col < n; col++)
    {
        if (isSafe(row, col))
        {
            board[row][col] = 1;

            if (solveNQueens(row + 1))
                return 1;

            // Backtracking
            board[row][col] = 0;
        }
    }

    return 0;
}

int main()
{
    printf("N-QUEENS PROBLEM USING CSP\n");

    printf("\nEnter the value of N: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX)
    {
        printf("Enter N between 1 and %d.\n", MAX);
        return 0;
    }

    printf("\n========== CSP CONSTRAINTS ==========\n");
    printf("C1: Exactly one queen in each row.\n");
    printf("C2: No two queens in the same column.\n");
    printf("C3: No two queens on the same diagonal.\n");

    if (solveNQueens(0))
    {
        printf("\nSolution found:\n\n");

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (board[i][j] == 1)
                    printf(" Q ");
                else
                    printf(" . ");
            }

            printf("\n");
        }
    }
    else
    {
        printf("\nNo solution exists for N = %d.\n", n);
    }

    return 0;
}
