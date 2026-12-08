
/*
Connect-3 is a two-player deterministic, zero-sum, turn-based game played on a 4 × 4
vertical grid. Player 1 (MAX, symbol 'X') and Player 2 (MIN, symbol 'O') take turns dropping
their pieces into one of the 4 columns. A piece falls to the lowest available empty row in
the chosen column. The first player to align 3 of their pieces horizontally, vertically, or
diagonally wins. If all 16 cells are filled with no winner, the game is a draw.
*/
#include <stdio.h>

#define SIZE 4
#define EMPTY ' '

char board[SIZE][SIZE];

// Initialize the board
void initializeBoard()
{
    int i, j;

    for (i = 0; i < SIZE; i++)
    {
        for (j = 0; j < SIZE; j++)
        {
            board[i][j] = EMPTY;
        }
    }
}

// Display the board
void displayBoard()
{
    int i, j;

    printf("\n");

    for (i = 0; i < SIZE; i++)
    {
        printf("|");

        for (j = 0; j < SIZE; j++)
        {
            printf(" %c |", board[i][j]);
        }

        printf("\n");
    }

    printf("  1   2   3   4\n\n");
}

// Drop a piece into a column
int dropPiece(int col, char piece)
{
    int row;

    if (col < 0 || col >= SIZE)
    {
        return 0;
    }

    for (row = SIZE - 1; row >= 0; row--)
    {
        if (board[row][col] == EMPTY)
        {
            board[row][col] = piece;
            return 1;
        }
    }

    return 0;
}

// Undo a move
void undoMove(int col)
{
    int row;

    for (row = 0; row < SIZE; row++)
    {
        if (board[row][col] != EMPTY)
        {
            board[row][col] = EMPTY;
            return;
        }
    }
}

// Check whether a player has won
int checkWinner(char piece)
{
    int r, c;

    // Horizontal check
    for (r = 0; r < SIZE; r++)
    {
        for (c = 0; c <= SIZE - 3; c++)
        {
            if (board[r][c] == piece &&
                board[r][c + 1] == piece &&
                board[r][c + 2] == piece)
            {
                return 1;
            }
        }
    }

    // Vertical check
    for (r = 0; r <= SIZE - 3; r++)
    {
        for (c = 0; c < SIZE; c++)
        {
            if (board[r][c] == piece &&
                board[r + 1][c] == piece &&
                board[r + 2][c] == piece)
            {
                return 1;
            }
        }
    }

    // Diagonal check (top-left to bottom-right)
    for (r = 0; r <= SIZE - 3; r++)
    {
        for (c = 0; c <= SIZE - 3; c++)
        {
            if (board[r][c] == piece &&
                board[r + 1][c + 1] == piece &&
                board[r + 2][c + 2] == piece)
            {
                return 1;
            }
        }
    }

    // Diagonal check (top-right to bottom-left)
    for (r = 0; r <= SIZE - 3; r++)
    {
        for (c = 2; c < SIZE; c++)
        {
            if (board[r][c] == piece &&
                board[r + 1][c - 1] == piece &&
                board[r + 2][c - 2] == piece)
            {
                return 1;
            }
        }
    }

    return 0;
}

// Check whether the board is full
int isBoardFull()
{
    int c;

    for (c = 0; c < SIZE; c++)
    {
        if (board[0][c] == EMPTY)
        {
            return 0;
        }
    }

    return 1;
}

// Minimax algorithm
int minimax(int depth, int isMax)
{
    int col;
    int bestScore;
    int score;

    if (checkWinner('X'))
    {
        return 10 - depth;
    }

    if (checkWinner('O'))
    {
        return depth - 10;
    }

    if (isBoardFull() || depth == 16)
    {
        return 0;
    }

    if (isMax)
    {
        bestScore = -1000;

        for (col = 0; col < SIZE; col++)
        {
            if (dropPiece(col, 'X'))
            {
                score = minimax(depth + 1, 0);

                undoMove(col);

                if (score > bestScore)
                {
                    bestScore = score;
                }
            }
        }

        return bestScore;
    }
    else
    {
        bestScore = 1000;

        for (col = 0; col < SIZE; col++)
        {
            if (dropPiece(col, 'O'))
            {
                score = minimax(depth + 1, 1);

                undoMove(col);

                if (score < bestScore)
                {
                    bestScore = score;
                }
            }
        }

        return bestScore;
    }
}

// Find the best move for X
int findBestMove()
{
    int col;
    int bestCol = -1;
    int bestScore = -1000;
    int score;

    for (col = 0; col < SIZE; col++)
    {
        if (dropPiece(col, 'X'))
        {
            score = minimax(1, 0);

            undoMove(col);

            if (score > bestScore)
            {
                bestScore = score;
                bestCol = col;
            }
        }
    }

    return bestCol;
}

// Main function
int main()
{
    int col;
    int turn = 1;

    initializeBoard();

    printf("=================================\n");
    printf("       CONNECT-3 GAME\n");
    printf("=================================\n");

    printf("Player 1: X (MAX)\n");
    printf("Player 2: O (MIN)\n");

    while (1)
    {
        displayBoard();

        if (turn == 1)
        {
            printf("Player 1 (X), enter column (1-4): ");

            if (scanf("%d", &col) != 1)
            {
                printf("Invalid input!\n");
                return 0;
            }

            col--;

            if (!dropPiece(col, 'X'))
            {
                printf("Invalid or full column! Try again.\n");
                continue;
            }

            if (checkWinner('X'))
            {
                displayBoard();
                printf("Player 1 (X) Wins!\n");
                break;
            }

            turn = 2;
        }
        else
        {
            printf("Player 2 (O), enter column (1-4): ");

            if (scanf("%d", &col) != 1)
            {
                printf("Invalid input!\n");
                return 0;
            }

            col--;

            if (!dropPiece(col, 'O'))
            {
                printf("Invalid or full column! Try again.\n");
                continue;
            }

            if (checkWinner('O'))
            {
                displayBoard();
                printf("Player 2 (O) Wins!\n");
                break;
            }

            turn = 1;
        }

        if (isBoardFull())
        {
            displayBoard();
            printf("Game Draw!\n");
            break;
        }
    }

    return 0;
}
