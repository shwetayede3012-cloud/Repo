
/*
A tourist wants to visit a destination in a city from their hotel. The city contains multiple
tourist locations connected by roads with different distances.
Develop a route recommendation system using Greedy Best First Search.
*/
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
    int i, u, v, current;
    int start, goal;
    int found = 0;

    char location[MAX][30];
    float distance[MAX][MAX] = {0};
    float h[MAX], g[MAX] = {0};
    float totalDistance = 0;

    printf("GREEDY BEST FIRST SEARCH - TOURIST ROUTE\n");

    printf("Enter number of tourist locations: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX)
    {
        printf("Invalid number of locations.\n");
        return 0;
    }

    for (i = 0; i < n; i++)
    {
        printf("Enter location %d name: ", i + 1);
        scanf("%29s", location[i]);
    }

    printf("\nEnter number of roads: ");
    scanf("%d", &edges);

    printf("\nEnter roads (location1 location2 distance):\n");

    for (i = 0; i < edges; i++)
    {
        int a, b;
        float d;

        printf("Road %d: ", i + 1);
        scanf("%d %d %f", &a, &b, &d);

        if (a < 1 || a > n || b < 1 || b > n || d < 0)
        {
            printf("Invalid road details.\n");
            return 0;
        }

        graph[a - 1][b - 1] = 1;
        graph[b - 1][a - 1] = 1;

        distance[a - 1][b - 1] = d;
        distance[b - 1][a - 1] = d;
    }

    printf("\nEnter heuristic value for each location");
    printf("\n(Estimated distance to destination):\n");

    for (i = 0; i < n; i++)
    {
        printf("%s: ", location[i]);
        scanf("%f", &h[i]);
    }

    printf("\nSelect starting hotel (1 to %d): ", n);
    scanf("%d", &start);

    printf("Select destination (1 to %d): ", n);
    scanf("%d", &goal);

    if (start < 1 || start > n || goal < 1 || goal > n)
    {
        printf("Invalid source or destination.\n");
        return 0;
    }

    start--;
    goal--;

    for (i = 0; i < n; i++)
        parent[i] = -1;

    open[openCount++] = start;
    visited[start] = 1;

    printf("\n--- SEARCH PROCESS ---\n");

    while (openCount > 0)
    {
        int best = 0;

        // Select location having minimum heuristic value
        for (i = 1; i < openCount; i++)
        {
            if (h[open[i]] < h[open[best]])
                best = i;
        }

        current = open[best];

        // Remove selected location from OPEN
        for (i = best; i < openCount - 1; i++)
            open[i] = open[i + 1];

        openCount--;

        closed[closedCount++] = current;

        printf("\nSelected Location: %s (h = %.1f)\n",
               location[current], h[current]);

        // Check whether destination is reached
        if (current == goal)
        {
            found = 1;
        }
        else
        {
            // Explore neighbouring locations
            for (u = 0; u < n; u++)
            {
                if (graph[current][u] && !visited[u])
                {
                    visited[u] = 1;
                    parent[u] = current;

                    g[u] = g[current] + distance[current][u];

                    open[openCount++] = u;
                }
            }
        }

        printf("OPEN List: ");

        if (openCount == 0)
            printf("Empty");

        for (i = 0; i < openCount; i++)
        {
            v = open[i];
            printf("%s(%.1f) ", location[v], h[v]);
        }

        printf("\nCLOSED List: ");

        for (i = 0; i < closedCount; i++)
            printf("%s ", location[closed[i]]);

        printf("\n");

        if (found)
            break;
    }

    if (found)
    {
        int path[MAX], count = 0;

        current = goal;

        while (current != -1)
        {
            path[count++] = current;
            current = parent[current];
        }

        printf("\n--- RECOMMENDED TOURIST ROUTE ---\n");

        for (i = count - 1; i >= 0; i--)
        {
            printf("%s", location[path[i]]);

            if (i > 0)
                printf(" -> ");
        }

        // Calculate actual road distance of selected route
        for (i = count - 1; i > 0; i--)
        {
            int a = path[i];
            int b = path[i - 1];

            totalDistance += distance[a][b];
        }

        printf("\nTotal Road Distance: %.2f km\n", totalDistance);
    }
    else
    {
        printf("\nNo route exists between hotel and destination.\n");
    }

    return 0;
}
