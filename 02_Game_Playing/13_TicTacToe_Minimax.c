
/*
Develop an intelligent Tic-Tac-Toe game in which a human player competes against an
AI agent. The AI agent must use the Minimax algorithm to select the best possible
move. Implement.
*/
#include <stdio.h>

char board[3][3];

// Initialize board
void initializeBoard()
{
    int i, j;

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            board[i][j] = ' ';
        }
    }
}

// Display board
void displayBoard()
{
    int i, j;

    printf("\n");

    for (i = 0; i < 3; i++)
    {
        printf(" ");

        for (j = 0; j < 3; j++)
        {
            printf("%c", board[i][j]);

            if (j < 2)
                printf(" | ");
        }

        printf("\n");

        if (i < 2)
            printf("---+---+---\n");
    }

    printf("\n");
}

// Check winner
int checkWinner()
{
    int i;

    // Check rows and columns
    for (i = 0; i < 3; i++)
    {
        if (board[i][0] != ' ' &&
            board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
        {
            return board[i][0] == 'X' ? 10 : -10;
        }

        if (board[0][i] != ' ' &&
            board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
        {
            return board[0][i] == 'X' ? 10 : -10;
        }
    }

    // Check diagonals
    if (board[0][0] != ' ' &&
        board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
    {
        return board[0][0] == 'X' ? 10 : -10;
    }

    if (board[0][2] != ' ' &&
        board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
    {
        return board[0][2] == 'X' ? 10 : -10;
    }

    return 0;
}

// Check whether board is full
int isBoardFull()
{
    int i, j;

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            if (board[i][j] == ' ')
                return 0;
        }
    }

    return 1;
}

// Minimax algorithm
int minimax(int depth, int isMax)
{
    int result = checkWinner();

    if (result == 10)
        return result - depth;

    if (result == -10)
        return result + depth;

    if (isBoardFull())
        return 0;

    int i, j;
    int bestScore;

    if (isMax)
    {
        bestScore = -1000;

        for (i = 0; i < 3; i++)
        {
            for (j = 0; j < 3; j++)
            {
                if (board[i][j] == ' ')
                {
                    board[i][j] = 'X';

                    int score = minimax(depth + 1, 0);

                    board[i][j] = ' ';

                    if (score > bestScore)
                        bestScore = score;
                }
            }
        }

        return bestScore;
    }
    else
    {
        bestScore = 1000;

        for (i = 0; i < 3; i++)
        {
            for (j = 0; j < 3; j++)
            {
                if (board[i][j] == ' ')
                {
                    board[i][j] = 'O';

                    int score = minimax(depth + 1, 1);

                    board[i][j] = ' ';

                    if (score < bestScore)
                        bestScore = score;
                }
            }
        }

        return bestScore;
    }
}

// Find best move for AI
void findBestMove()
{
    int i, j;
    int bestScore = 1000;
    int bestRow = -1;
    int bestCol = -1;

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            if (board[i][j] == ' ')
            {
                board[i][j] = 'O';

                int score = minimax(0, 1);

                board[i][j] = ' ';

                if (score < bestScore)
                {
                    bestScore = score;
                    bestRow = i;
                    bestCol = j;
                }
            }
        }
    }

    if (bestRow != -1)
    {
        board[bestRow][bestCol] = 'O';

        printf("AI chooses position: %d %d\n",
               bestRow + 1, bestCol + 1);
    }
}

// Main function
int main()
{
    int row, col;

    initializeBoard();

    printf("================================\n");
    printf("       TIC-TAC-TOE GAME\n");
    printf("================================\n");

    printf("Human Player: X\n");
    printf("AI Player: O\n");

    while (1)
    {
        displayBoard();

        // Human move
        printf("Enter row and column (1-3): ");
        scanf("%d %d", &row, &col);

        row--;
        col--;

        if (row < 0 || row >= 3 ||
            col < 0 || col >= 3 ||
            board[row][col] != ' ')
        {
            printf("Invalid move! Try again.\n");
            continue;
        }

        board[row][col] = 'X';

        if (checkWinner() == 10)
        {
            displayBoard();
            printf("Congratulations! Human wins!\n");
            break;
        }

        if (isBoardFull())
        {
            displayBoard();
            printf("Game Draw!\n");
            break;
        }

        // AI move
        findBestMove();

        if (checkWinner() == -10)
        {
            displayBoard();
            printf("AI wins!\n");
            break;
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
