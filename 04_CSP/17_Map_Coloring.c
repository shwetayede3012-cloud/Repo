
/*
A government wants to color a map containing seven neighboring states using four
colors: Red, Green, Blue and Yellow.
No two adjacent states should have the same color.
Develop and implement a CSP-based map coloring application.
*/
#include <stdio.h>

#define MAX 20
#define COLORS 4

char state[MAX][30];

char *color[COLORS] = {
    "Red", "Green", "Blue", "Yellow"
};

int graph[MAX][MAX];
int assigned[MAX];

int n;

int isSafe(int s, int c)
{
    for (int i = 0; i < n; i++)
    {
        if (graph[s][i] == 1 && assigned[i] == c)
            return 0;
    }

    return 1;
}

int solveCSP(int s)
{
    if (s == n)
        return 1;

    for (int c = 0; c < COLORS; c++)
    {
        if (isSafe(s, c))
        {
            assigned[s] = c;

            if (solveCSP(s + 1))
                return 1;

            assigned[s] = -1;
        }
    }

    return 0;
}

int main()
{
    int m, a, b;

    printf("MAP COLORING USING CSP\n");

    printf("\nEnter number of states (maximum %d): ", MAX);
    scanf("%d", &n);

    if (n <= 0 || n > MAX)
    {
        printf("Invalid number of states!\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        printf("Enter state %d name: ", i + 1);
        scanf("%29s", state[i]);

        assigned[i] = -1;
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            graph[i][j] = 0;
    }

    printf("\nAvailable Colors:\n");

    for (int i = 0; i < COLORS; i++)
        printf("%d. %s\n", i + 1, color[i]);

    printf("\nEnter number of neighboring state pairs: ");
    scanf("%d", &m);

    printf("\nEnter neighboring state numbers (1 to %d):\n", n);

    for (int i = 0; i < m; i++)
    {
        scanf("%d %d", &a, &b);

        if (a < 1 || a > n || b < 1 || b > n || a == b)
        {
            printf("Invalid pair! Enter again: ");
            i--;
            continue;
        }

        graph[a - 1][b - 1] = 1;
        graph[b - 1][a - 1] = 1;
    }

    printf("\n========== CSP CONSTRAINTS ==========\n");

    printf("C1: Each state must be assigned one of the four colors.\n");
    printf("C2: No two neighboring states can have the same color.\n");

    printf("\n========== NEIGHBORING STATES ==========\n");

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (graph[i][j] == 1)
                printf("%s - %s\n", state[i], state[j]);
        }
    }

    if (solveCSP(0))
    {
        printf("\n========== MAP COLORING RESULT ==========\n");

        for (int i = 0; i < n; i++)
        {
            printf("%s : %s\n", state[i], color[assigned[i]]);
        }

        printf("\nMap colored successfully!\n");
    }
    else
    {
        printf("\nNo valid map coloring possible!\n");
    }

    return 0;
}
