
#include <stdio.h>

#define MAX 20

int main()
{
    int n, edges;
    int graph[MAX][MAX] = {0};
    int visited[MAX] = {0};
    int parent[MAX];
    int open[MAX], closed[MAX];
    int openCount = 0, closedCount = 0;
    int i, j, current, best;
    int start, goal, found = 0;

    char location[MAX][30];
    float road[MAX][MAX] = {0};
    float h[MAX], totalDistance = 0;

    printf("TOURIST ROUTE RECOMMENDATION USING GBFS\n");

    printf("Enter number of locations: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX)
    {
        printf("Invalid number of locations.\n");
        return 0;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter location %d: ", i + 1);
        scanf("%29s", location[i]);
        parent[i] = -1;
    }

    printf("\nEnter number of roads: ");
    scanf("%d", &edges);

    printf("\nEnter roads (location1 location2 distance):\n");

    for (i = 0; i < edges; i++)
    {
        int u, v;
        float d;

        printf("Road %d: ", i + 1);
        scanf("%d %d %f", &u, &v, &d);

        if (u < 1 || u > n || v < 1 || v > n || d < 0)
        {
            printf("Invalid road details.\n");
            return 0;
        }

        u--;
        v--;

        graph[u][v] = graph[v][u] = 1;
        road[u][v] = road[v][u] = d;
    }

    printf("\nEnter heuristic values (estimated distance to destination):\n");

    for (i = 0; i < n; i++)
    {
        printf("%s: ", location[i]);
        scanf("%f", &h[i]);
    }

    printf("\nEnter hotel number (1 to %d): ", n);
    scanf("%d", &start);

    printf("Enter destination number (1 to %d): ", n);
    scanf("%d", &goal);

    if (start < 1 || start > n || goal < 1 || goal > n)
    {
        printf("Invalid hotel or destination.\n");
        return 0;
    }

    start--;
    goal--;

    open[openCount++] = start;
    visited[start] = 1;

    printf("\n--- SEARCH PROCESS ---\n");

    while (openCount > 0)
    {
        best = 0;

        // Select node with minimum heuristic
        for (i = 1; i < openCount; i++)
        {
            if (h[open[i]] < h[open[best]])
                best = i;
        }

        current = open[best];

        // Remove selected node from OPEN
        for (i = best; i < openCount - 1; i++)
            open[i] = open[i + 1];

        openCount--;

        closed[closedCount++] = current;

        printf("\nSelected: %s (h = %.1f)\n",
               location[current], h[current]);

        if (current == goal)
        {
            found = 1;
        }
        else
        {
            for (j = 0; j < n; j++)
            {
                if (graph[current][j] && !visited[j])
                {
                    visited[j] = 1;
                    parent[j] = current;
                    open[openCount++] = j;
                }
            }
        }

        printf("OPEN: ");

        if (openCount == 0)
            printf("Empty");

        for (i = 0; i < openCount; i++)
            printf("%s(%.1f) ", location[open[i]], h[open[i]]);

        printf("\nCLOSED: ");

        for (i = 0; i < closedCount; i++)
            printf("%s ", location[closed[i]]);

        printf("\n");

        if (found)
            break;
    }

    if (found)
    {
        int path[MAX], count = 0;
        int node = goal;

        while (node != -1 && count < MAX)
        {
            path[count++] = node;
            node = parent[node];
        }

        printf("\nRecommended Tourist Route:\n");

        for (i = count - 1; i >= 0; i--)
        {
            printf("%s", location[path[i]]);

            if (i > 0)
                printf(" -> ");
        }

        for (i = count - 1; i > 0; i--)
        {
            totalDistance += road[path[i]][path[i - 1]];
        }

        printf("\nTotal Road Distance: %.2f km\n", totalDistance);
    }
    else
    {
        printf("\nNo route found!\n");
    }

    return 0;
}
