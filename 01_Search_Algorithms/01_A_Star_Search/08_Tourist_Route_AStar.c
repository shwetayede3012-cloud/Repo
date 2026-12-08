
 /*A tourist wants to visit a destination in a city from their hotel. The city contains multiple
tourist locations connected by roads with different distances.
Develop a route recommendation system using Greedy Best First Search#include <stdio.h>
*/
#define MAX 20
#define INF 999999

int graph[MAX][MAX];
int heuristic[MAX];
int openList[MAX], closedList[MAX];
int parent[MAX];
int visited[MAX];

char location[MAX][30];

int main()
{
    int n, edges;
    int source, destination;
    int u, v, distance;
    int current, iteration = 0;
    int i, j;

    printf("===== TOURIST ROUTE FINDER USING GREEDY BEST FIRST SEARCH =====\n");

    printf("\nEnter number of tourist locations: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX)
    {
        printf("Invalid number of locations.\n");
        return 1;
    }

    /* Initialize graph */

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            graph[i][j] = INF;
        }

        parent[i] = -1;
        visited[i] = 0;
        openList[i] = 0;
        closedList[i] = 0;
    }

    /* Input location names */

    printf("\nEnter location names:\n");

    for (i = 0; i < n; i++)
    {
        printf("Location %d: ", i + 1);
        scanf("%29s", location[i]);
    }

    /* Input roads */

    printf("\nEnter number of roads: ");
    scanf("%d", &edges);

    printf("\nEnter roads using location numbers and distance:\n");

    for (i = 0; i < edges; i++)
    {
        printf("Road %d (from to distance): ", i + 1);
        scanf("%d %d %d", &u, &v, &distance);

        if (u < 1 || u > n || v < 1 || v > n || distance <= 0)
        {
            printf("Invalid road details.\n");
            return 1;
        }

        graph[u - 1][v - 1] = distance;
        graph[v - 1][u - 1] = distance;
    }

    /* Input source and destination */

    printf("\nEnter hotel/source location number: ");
    scanf("%d", &source);

    printf("Enter destination location number: ");
    scanf("%d", &destination);

    source--;
    destination--;

    if (source < 0 || source >= n ||
        destination < 0 || destination >= n)
    {
        printf("Invalid source or destination.\n");
        return 1;
    }

    /* Input heuristic values */

    printf("\nEnter estimated straight-line distance from each location to destination:\n");

    for (i = 0; i < n; i++)
    {
        printf("h(%s): ", location[i]);
        scanf("%d", &heuristic[i]);

        if (heuristic[i] < 0)
        {
            printf("Heuristic cannot be negative.\n");
            return 1;
        }
    }

    /* Start Greedy Best First Search */

    openList[source] = 1;
    visited[source] = 1;

    printf("\n===== GREEDY BEST FIRST SEARCH =====\n");

    while (1)
    {
        int minH = INF;
        current = -1;

        /* Select location with minimum heuristic */

        for (i = 0; i < n; i++)
        {
            if (openList[i] && heuristic[i] < minH)
            {
                minH = heuristic[i];
                current = i;
            }
        }

        if (current == -1)
        {
            printf("\nDestination cannot be reached!\n");
            return 0;
        }

        openList[current] = 0;
        closedList[current] = 1;

        iteration++;

        printf("\n========== ITERATION %d ==========\n", iteration);

        printf("Selected Location: %s\n", location[current]);

        /* Check destination */

        if (current == destination)
        {
            printf("\nDestination reached!\n");
        }
        else
        {
            /* Explore connected locations */

            for (i = 0; i < n; i++)
            {
                if (graph[current][i] != INF &&
                    !visited[i])
                {
                    visited[i] = 1;
                    parent[i] = current;
                    openList[i] = 1;
                }
            }
        }

        /* Display OPEN list */

        printf("\nOPEN LIST:\n");

        int found = 0;

        for (i = 0; i < n; i++)
        {
            if (openList[i])
            {
                printf("%s (h=%d)\n",
                       location[i], heuristic[i]);
                found = 1;
            }
        }

        if (!found)
            printf("Empty\n");

        /* Display CLOSED list */

        printf("\nCLOSED LIST:\n");

        found = 0;

        for (i = 0; i < n; i++)
        {
            if (closedList[i])
            {
                printf("%s  ", location[i]);
                found = 1;
            }
        }

        if (!found)
            printf("Empty");

        printf("\n");

        if (current == destination)
            break;
    }

    /* Display final route */

    int path[MAX];
    int count = 0;
    int node = destination;
    int totalDistance = 0;

    while (node != -1)
    {
        path[count++] = node;
        node = parent[node];
    }

    printf("\n===== RECOMMENDED TOURIST ROUTE =====\n");

    for (i = count - 1; i >= 0; i--)
    {
        printf("%s", location[path[i]]);

        if (i > 0)
        {
            int next = path[i - 1];
            totalDistance += graph[path[i]][next];
            printf(" -> ");
        }
    }

    printf("\n");

    printf("\nTotal Road Distance: %d km\n", totalDistance);

    return 0;
}
