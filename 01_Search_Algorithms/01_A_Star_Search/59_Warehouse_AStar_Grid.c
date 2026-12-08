
/*
Program No: 59
Problem Title: Autonomous Robot Navigation using A*

Real-world Scenario:
An autonomous robot must transport a package from a storage
location to a dispatch station while avoiding obstacles.

Problem Statement:
A warehouse is represented as a 6 x 6 grid.

0 represents a free cell.
1 represents an obstacle.
S represents the starting position.
G represents the goal position.

The robot can move in four directions:
up, down, left and right.

Implement an A* search-based navigation system to find
a path from S to G.
*/
#include <stdio.h>
#include <stdlib.h>

#define SIZE 6
#define INF 999999

int grid[SIZE][SIZE] = {
    {0, 0, 0, 1, 0, 0},
    {1, 1, 0, 1, 0, 1},
    {0, 0, 0, 0, 0, 1},
    {0, 1, 1, 1, 0, 0},
    {0, 0, 0, 0, 0, 1},
    {1, 1, 1, 0, 0, 0}
};

int g[SIZE][SIZE];
int parentR[SIZE][SIZE];
int parentC[SIZE][SIZE];

int openList[SIZE][SIZE];
int closedList[SIZE][SIZE];

int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

int heuristic(int r, int c, int gr, int gc)
{
    return abs(r - gr) + abs(c - gc);
}

int isValid(int r, int c)
{
    return r >= 0 && r < SIZE &&
           c >= 0 && c < SIZE &&
           grid[r][c] != 1;
}

void displayLists(int gr, int gc)
{
    int r, c, found = 0;

    printf("\nOPEN LIST:\n");
    printf("Position\tG\tH\tF\n");

    for (r = 0; r < SIZE; r++)
    {
        for (c = 0; c < SIZE; c++)
        {
            if (openList[r][c])
            {
                int h = heuristic(r, c, gr, gc);

                printf("(%d,%d)\t\t%d\t%d\t%d\n",
                       r + 1, c + 1,
                       g[r][c], h, g[r][c] + h);

                found = 1;
            }
        }
    }

    if (!found)
        printf("Empty\n");

    printf("\nCLOSED LIST:\n");

    found = 0;

    for (r = 0; r < SIZE; r++)
    {
        for (c = 0; c < SIZE; c++)
        {
            if (closedList[r][c])
            {
                printf("(%d,%d) ", r + 1, c + 1);
                found = 1;
            }
        }
    }

    if (!found)
        printf("Empty");

    printf("\n");
}

void displayGrid(int sr, int sc, int gr, int gc)
{
    int r, c;

    for (r = 0; r < SIZE; r++)
    {
        for (c = 0; c < SIZE; c++)
        {
            if (r == sr && c == sc)
                printf(" S ");
            else if (r == gr && c == gc)
                printf(" G ");
            else if (grid[r][c] == 1)
                printf(" 1 ");
            else if (grid[r][c] == 2)
                printf(" * ");
            else
                printf(" 0 ");
        }

        printf("\n");
    }
}

int aStar(int sr, int sc, int gr, int gc)
{
    int r, c, i, iteration = 0;

    for (r = 0; r < SIZE; r++)
    {
        for (c = 0; c < SIZE; c++)
        {
            g[r][c] = INF;
            parentR[r][c] = -1;
            parentC[r][c] = -1;
            openList[r][c] = 0;
            closedList[r][c] = 0;
        }
    }

    g[sr][sc] = 0;
    openList[sr][sc] = 1;

    while (1)
    {
        int currentR = -1;
        int currentC = -1;
        int minF = INF;

        /* Find node with minimum F value */

        for (r = 0; r < SIZE; r++)
        {
            for (c = 0; c < SIZE; c++)
            {
                if (openList[r][c])
                {
                    int h = heuristic(r, c, gr, gc);
                    int f = g[r][c] + h;

                    if (f < minF)
                    {
                        minF = f;
                        currentR = r;
                        currentC = c;
                    }
                }
            }
        }

        if (currentR == -1)
            return 0;

        openList[currentR][currentC] = 0;
        closedList[currentR][currentC] = 1;

        iteration++;

        printf("\n========== ITERATION %d ==========\n",
               iteration);

        printf("Selected Node: (%d,%d)\n",
               currentR + 1, currentC + 1);

        /* Check goal */

        if (currentR == gr && currentC == gc)
        {
            displayLists(gr, gc);
            printf("\nGoal reached!\n");
            return 1;
        }

        /* Explore neighboring cells */

        for (i = 0; i < 4; i++)
        {
            int nr = currentR + dr[i];
            int nc = currentC + dc[i];

            if (isValid(nr, nc) && !closedList[nr][nc])
            {
                int newG = g[currentR][currentC] + 1;

                if (newG < g[nr][nc])
                {
                    g[nr][nc] = newG;

                    parentR[nr][nc] = currentR;
                    parentC[nr][nc] = currentC;

                    openList[nr][nc] = 1;
                }
            }
        }

        displayLists(gr, gc);
    }
}

void displayPath(int sr, int sc, int gr, int gc)
{
    int pathR[SIZE * SIZE];
    int pathC[SIZE * SIZE];
    int count = 0;

    int r = gr, c = gc;

    while (r != -1 && c != -1)
    {
        pathR[count] = r;
        pathC[count] = c;
        count++;

        if (r == sr && c == sc)
            break;

        int pr = parentR[r][c];
        int pc = parentC[r][c];

        r = pr;
        c = pc;
    }

    if (count == 0 ||
        pathR[count - 1] != sr ||
        pathC[count - 1] != sc)
    {
        printf("Path reconstruction failed.\n");
        return;
    }

    printf("\nOptimal Path:\n");

    for (int i = count - 1; i >= 0; i--)
    {
        printf("(%d,%d)", pathR[i] + 1, pathC[i] + 1);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nTotal Path Cost: %d\n", g[gr][gc]);

    /* Mark path */

    for (int i = 1; i < count - 1; i++)
        grid[pathR[i]][pathC[i]] = 2;
}

int main()
{
    int sr, sc, gr, gc;

    printf("===== WAREHOUSE ROBOT NAVIGATION USING A* =====\n");

    printf("\nWarehouse Grid (6 x 6):\n");

    printf("0 = Free Cell, 1 = Obstacle\n");

    displayGrid(-1, -1, -1, -1);

    printf("\nEnter starting position S (row column): ");
    scanf("%d %d", &sr, &sc);

    printf("Enter goal position G (row column): ");
    scanf("%d %d", &gr, &gc);

    sr--;
    sc--;
    gr--;
    gc--;

    if (sr < 0 || sr >= SIZE || sc < 0 || sc >= SIZE ||
        gr < 0 || gr >= SIZE || gc < 0 || gc >= SIZE)
    {
        printf("Invalid position!\n");
        return 1;
    }

    if (grid[sr][sc] == 1 || grid[gr][gc] == 1)
    {
        printf("Start or goal cannot be an obstacle!\n");
        return 1;
    }

    printf("\nInitial Warehouse Grid:\n");
    displayGrid(sr, sc, gr, gc);

    if (aStar(sr, sc, gr, gc))
    {
        displayPath(sr, sc, gr, gc);

        printf("\nFinal Grid with Optimal Path:\n");
        displayGrid(sr, sc, gr, gc);
    }
    else
    {
        printf("\nNo valid path found!\n");
    }

    return 0;
}
