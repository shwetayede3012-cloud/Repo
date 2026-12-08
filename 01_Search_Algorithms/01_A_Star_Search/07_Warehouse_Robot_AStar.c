
/*
Program No: 7
Problem Statement:
A tourist wants to visit a destination in a city from their
hotel. The city contains multiple tourist locations connected
by roads with different distances.

Develop a route recommendation system using A*.

Show open and closed Lists after each iteration.
*/
#include <stdio.h>
#include <stdlib.h>

#define MAX 20
#define INF 999999

int rows, cols;
int grid[MAX][MAX];
int gCost[MAX][MAX];
int parentR[MAX][MAX], parentC[MAX][MAX];
int openList[MAX][MAX], closedList[MAX][MAX];

int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

int heuristic(int r, int c, int gr, int gc)
{
    return abs(r - gr) + abs(c - gc);
}

int isValid(int r, int c)
{
    return r >= 0 && r < rows &&
           c >= 0 && c < cols &&
           grid[r][c] != 1;
}

void displayLists(int gr, int gc)
{
    int r, c;

    printf("\nOPEN LIST:\n");
    printf("Position\tG\tH\tF\n");

    int found = 0;

    for (r = 0; r < rows; r++)
    {
        for (c = 0; c < cols; c++)
        {
            if (openList[r][c])
            {
                int h = heuristic(r, c, gr, gc);

                printf("(%d,%d)\t\t%d\t%d\t%d\n",
                       r + 1, c + 1,
                       gCost[r][c], h,
                       gCost[r][c] + h);

                found = 1;
            }
        }
    }

    if (!found)
        printf("Empty\n");

    printf("\nCLOSED LIST:\n");

    found = 0;

    for (r = 0; r < rows; r++)
    {
        for (c = 0; c < cols; c++)
        {
            if (closedList[r][c])
            {
                printf("(%d,%d)  ", r + 1, c + 1);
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

    printf("\nWarehouse Grid:\n");

    for (r = 0; r < rows; r++)
    {
        for (c = 0; c < cols; c++)
        {
            if (r == sr && c == sc)
                printf(" S ");
            else if (r == gr && c == gc)
                printf(" G ");
            else if (grid[r][c] == 1)
                printf(" # ");
            else if (grid[r][c] == 2)
                printf(" * ");
            else
                printf(" . ");
        }

        printf("\n");
    }
}

int aStar(int sr, int sc, int gr, int gc)
{
    int iteration = 0;

    int r, c, i;

    for (r = 0; r < rows; r++)
    {
        for (c = 0; c < cols; c++)
        {
            gCost[r][c] = INF;
            parentR[r][c] = -1;
            parentC[r][c] = -1;
            openList[r][c] = 0;
            closedList[r][c] = 0;
        }
    }

    gCost[sr][sc] = 0;
    openList[sr][sc] = 1;

    while (1)
    {
        int bestR = -1, bestC = -1;
        int bestF = INF;

        /* Select node having minimum F value */

        for (r = 0; r < rows; r++)
        {
            for (c = 0; c < cols; c++)
            {
                if (openList[r][c])
                {
                    int h = heuristic(r, c, gr, gc);
                    int f = gCost[r][c] + h;

                    if (f < bestF)
                    {
                        bestF = f;
                        bestR = r;
                        bestC = c;
                    }
                }
            }
        }

        if (bestR == -1)
            return 0;

        /* Remove selected node from OPEN */

        openList[bestR][bestC] = 0;
        closedList[bestR][bestC] = 1;

        iteration++;

        printf("\n========== ITERATION %d ==========\n", iteration);

        printf("Selected Node: (%d,%d)\n",
               bestR + 1, bestC + 1);

        /* Goal reached */

        if (bestR == gr && bestC == gc)
        {
            displayLists(gr, gc);
            printf("\nDestination reached!\n");
            return 1;
        }

        /* Explore four neighboring cells */

        for (i = 0; i < 4; i++)
        {
            int nr = bestR + dr[i];
            int nc = bestC + dc[i];

            if (isValid(nr, nc) && !closedList[nr][nc])
            {
                int newG = gCost[bestR][bestC] + 1;

                if (newG < gCost[nr][nc])
                {
                    gCost[nr][nc] = newG;

                    parentR[nr][nc] = bestR;
                    parentC[nr][nc] = bestC;

                    openList[nr][nc] = 1;
                }
            }
        }

        displayLists(gr, gc);
    }
}

void displayPath(int sr, int sc, int gr, int gc)
{
    int pathR[MAX * MAX];
    int pathC[MAX * MAX];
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
        printf("\nPath reconstruction failed.\n");
        return;
    }

    printf("\nOptimal Path:\n");

    for (int i = count - 1; i >= 0; i--)
    {
        printf("(%d,%d)", pathR[i] + 1, pathC[i] + 1);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nTotal Path Cost: %d\n", gCost[gr][gc]);

    /* Mark the path on the grid */

    for (int i = 1; i < count - 1; i++)
        grid[pathR[i]][pathC[i]] = 2;
}

int main()
{
    int sr, sc, gr, gc;
    int obstacles;
    int r, c;

    printf("===== WAREHOUSE ROBOT NAVIGATION USING A* =====\n");

    printf("\nEnter number of rows and columns: ");
    scanf("%d %d", &rows, &cols);

    if (rows <= 0 || cols <= 0 ||
        rows > MAX || cols > MAX)
    {
        printf("Invalid grid size. Maximum size is 20 x 20.\n");
        return 1;
    }

    printf("\nEnter number of obstacles: ");
    scanf("%d", &obstacles);

    if (obstacles < 0 || obstacles > rows * cols)
    {
        printf("Invalid number of obstacles.\n");
        return 1;
    }

    printf("\nEnter obstacle positions (row column):\n");

    for (int i = 0; i < obstacles; i++)
    {
        scanf("%d %d", &r, &c);

        r--;
        c--;

        if (r < 0 || r >= rows || c < 0 || c >= cols)
        {
            printf("Invalid obstacle position.\n");
            return 1;
        }

        grid[r][c] = 1;
    }

    printf("\nEnter starting position (row column): ");
    scanf("%d %d", &sr, &sc);

    printf("Enter target position (row column): ");
    scanf("%d %d", &gr, &gc);

    /* Convert to zero-based indexing */

    sr--;
    sc--;
    gr--;
    gc--;

    if (sr < 0 || sr >= rows || sc < 0 || sc >= cols ||
        gr < 0 || gr >= rows || gc < 0 || gc >= cols)
    {
        printf("Invalid start or target position.\n");
        return 1;
    }

    if (grid[sr][sc] == 1 || grid[gr][gc] == 1)
    {
        printf("Start or target position cannot be an obstacle.\n");
        return 1;
    }

    displayGrid(sr, sc, gr, gc);

    if (aStar(sr, sc, gr, gc))
    {
        displayPath(sr, sc, gr, gc);

        printf("\nFinal Grid with Optimal Path:\n");
        displayGrid(sr, sc, gr, gc);
    }
    else
    {
        printf("\nNo collision-free path exists!\n");
    }

    return 0;
}
