
/*
A municipal water supply network consists of several interconnected junctions. The
municipality wants to determine whether water can reach a particular residential area
from the main water reservoir.
Implement DFS and BFS to identify connectivity between the reservoir and the target
junction.
Requirements:
    • Represent junctions and pipelines as a graph.
    • Check whether a path exists.
    • Display the path and visited junctions.
    • Identify unreachable junctions.
*/
#include <stdio.h>

#define MAX 20

int graph[MAX][MAX];
int visited[MAX];
char junction[MAX][30];
int n;

/* BFS Algorithm */

int BFS(int start, int goal)
{
    int queue[MAX];
    int parent[MAX];
    int front = 0, rear = 0;
    int current, i;

    for (i = 0; i < n; i++)
    {
        visited[i] = 0;
        parent[i] = -1;
    }

    queue[rear++] = start;
    visited[start] = 1;

    printf("\nBFS Visited Junctions:\n");

    while (front < rear)
    {
        current = queue[front++];

        printf("%s -> ", junction[current]);

        if (current == goal)
            break;

        for (i = 0; i < n; i++)
        {
            if (graph[current][i] && !visited[i])
            {
                visited[i] = 1;
                parent[i] = current;
                queue[rear++] = i;
            }
        }
    }

    if (!visited[goal])
    {
        printf("\nWater cannot reach the target using BFS.\n");
        return 0;
    }

    /* Reconstruct BFS path */

    int path[MAX], count = 0;

    current = goal;

    while (current != -1)
    {
        path[count++] = current;
        current = parent[current];
    }

    printf("\n\nBFS Water Supply Path:\n");

    for (i = count - 1; i >= 0; i--)
    {
        printf("%s", junction[path[i]]);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nWater Supply Status: CONNECTED\n");

    return 1;
}

/* DFS Recursive Function */

void DFS_Visit(int current, int goal,
               int parent[], int *found)
{
    int i;

    visited[current] = 1;

    printf("%s -> ", junction[current]);

    if (current == goal)
    {
        *found = 1;
        return;
    }

    for (i = 0; i < n; i++)
    {
        if (graph[current][i] && !visited[i])
        {
            parent[i] = current;

            DFS_Visit(i, goal, parent, found);

            if (*found)
                return;
        }
    }
}

/* DFS Algorithm */

int DFS(int start, int goal)
{
    int parent[MAX];
    int found = 0;
    int i;

    for (i = 0; i < n; i++)
    {
        visited[i] = 0;
        parent[i] = -1;
    }

    printf("\nDFS Visited Junctions:\n");

    DFS_Visit(start, goal, parent, &found);

    if (!found)
    {
        printf("\nWater cannot reach the target using DFS.\n");
        return 0;
    }

    /* Reconstruct DFS path */

    int path[MAX], count = 0;
    int current = goal;

    while (current != -1)
    {
        path[count++] = current;
        current = parent[current];
    }

    printf("\n\nDFS Water Supply Path:\n");

    for (i = count - 1; i >= 0; i--)
    {
        printf("%s", junction[path[i]]);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nWater Supply Status: CONNECTED\n");

    return 1;
}

/* Find all junctions reachable from reservoir */

void findUnreachable(int start)
{
    int i, j;
    int queue[MAX];
    int front = 0, rear = 0;

    for (i = 0; i < n; i++)
        visited[i] = 0;

    queue[rear++] = start;
    visited[start] = 1;

    while (front < rear)
    {
        int current = queue[front++];

        for (j = 0; j < n; j++)
        {
            if (graph[current][j] && !visited[j])
            {
                visited[j] = 1;
                queue[rear++] = j;
            }
        }
    }

    printf("\nJunctions Unreachable from Reservoir:\n");

    int found = 0;

    for (i = 0; i < n; i++)
    {
        if (!visited[i])
        {
            printf("%s\n", junction[i]);
            found = 1;
        }
    }

    if (!found)
        printf("No unreachable junctions. All are connected.\n");
}

int main()
{
    int edges;
    int u, v;
    int reservoir, target;
    int bfsResult, dfsResult;
    int i, j;

    printf("===== MUNICIPAL WATER SUPPLY NETWORK =====\n");

    printf("\nEnter number of junctions: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX)
    {
        printf("Invalid number of junctions.\n");
        return 1;
    }

    /* Initialize graph */

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            graph[i][j] = 0;
    }

    /* Input junction names */

    printf("\nEnter junction names:\n");

    for (i = 0; i < n; i++)
    {
        printf("Junction %d: ", i + 1);
        scanf("%29s", junction[i]);
    }

    /* Input pipelines */

    printf("\nEnter number of pipelines: ");
    scanf("%d", &edges);

    printf("\nEnter connected junction numbers:\n");

    for (i = 0; i < edges; i++)
    {
        printf("Pipeline %d: ", i + 1);
        scanf("%d %d", &u, &v);

        if (u < 1 || u > n || v < 1 || v > n || u == v)
        {
            printf("Invalid pipeline connection.\n");
            return 1;
        }

        /* Undirected graph */

        graph[u - 1][v - 1] = 1;
        graph[v - 1][u - 1] = 1;
    }

    /* Input reservoir and target */

    printf("\nEnter main reservoir junction number: ");
    scanf("%d", &reservoir);

    printf("Enter target residential junction number: ");
    scanf("%d", &target);

    if (reservoir < 1 || reservoir > n ||
        target < 1 || target > n)
    {
        printf("Invalid junction number.\n");
        return 1;
    }

    reservoir--;
    target--;

    /* Display adjacency matrix */

    printf("\nWater Supply Network (Adjacency Matrix):\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%d ", graph[i][j]);

        printf("\n");
    }

    /* Run BFS */

    printf("\n========== BFS CONNECTIVITY ==========\n");

    bfsResult = BFS(reservoir, target);

    /* Run DFS */

    printf("\n========== DFS CONNECTIVITY ==========\n");

    dfsResult = DFS(reservoir, target);

    /* Compare connectivity */

    printf("\n========== WATER SUPPLY RESULT ==========\n");

    if (bfsResult && dfsResult)
        printf("Target junction is CONNECTED to the reservoir.\n");
    else
        printf("Target junction is NOT CONNECTED to the reservoir.\n");

    /* Find unreachable junctions */

    findUnreachable(reservoir);

    return 0;
}
