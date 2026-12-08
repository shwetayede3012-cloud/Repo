

/*
A delivery robot operates inside a hospital and must transport medicines from the
pharmacy to a patient's room. The hospital consists of interconnected locations such
as wards, corridors, lifts and reception areas.
Implement BFS and DFS to find a route between the pharmacy and the patient's room.
Requirements:
    • Model hospital locations as graph nodes.
    • Implement BFS and DFS.
    • Display the visited locations and final route.
    • Compare the number of nodes explored by both algorithms.
*/
#include <stdio.h>

#define MAX 20

int graph[MAX][MAX];
int visited[MAX];
char location[MAX][30];
int n;

/* BFS Algorithm */

int BFS(int start, int goal)
{
    int queue[MAX];
    int parent[MAX];
    int front = 0, rear = 0;
    int count = 0;
    int current, i;

    for (i = 0; i < n; i++)
    {
        visited[i] = 0;
        parent[i] = -1;
    }

    queue[rear++] = start;
    visited[start] = 1;

    printf("\nBFS Visited Locations:\n");

    while (front < rear)
    {
        current = queue[front++];
        count++;

        printf("%s -> ", location[current]);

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
        printf("\nNo route found using BFS.\n");
        return -1;
    }

    /* Reconstruct BFS path */

    int path[MAX], size = 0;
    current = goal;

    while (current != -1)
    {
        path[size++] = current;
        current = parent[current];
    }

    printf("\n\nBFS Medicine Delivery Route:\n");

    for (i = size - 1; i >= 0; i--)
    {
        printf("%s", location[path[i]]);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nBFS Nodes Explored: %d\n", count);

    return count;
}

/* DFS Recursive Function */

void DFS_Visit(int current, int goal,
               int parent[], int path[],
               int *count, int *found)
{
    int i;

    visited[current] = 1;
    (*count)++;

    printf("%s -> ", location[current]);

    path[(*found == 0) ? (*count - 1) : 0] = current;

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

            DFS_Visit(i, goal, parent, path, count, found);

            if (*found)
                return;
        }
    }
}

/* DFS Algorithm */

int DFS(int start, int goal)
{
    int parent[MAX];
    int path[MAX];
    int count = 0;
    int found = 0;
    int i;

    for (i = 0; i < n; i++)
    {
        visited[i] = 0;
        parent[i] = -1;
    }

    printf("\nDFS Visited Locations:\n");

    DFS_Visit(start, goal, parent, path, &count, &found);

    if (!found)
    {
        printf("\nNo route found using DFS.\n");
        return -1;
    }

    /* Reconstruct DFS path using parent array */

    int route[MAX], size = 0;
    int current = goal;

    while (current != -1)
    {
        route[size++] = current;
        current = parent[current];
    }

    printf("\n\nDFS Medicine Delivery Route:\n");

    for (i = size - 1; i >= 0; i--)
    {
        printf("%s", location[route[i]]);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nDFS Nodes Explored: %d\n", count);

    return count;
}

int main()
{
    int edges;
    int u, v;
    int start, goal;
    int bfsCount, dfsCount;
    int i, j;

    printf("===== HOSPITAL MEDICINE DELIVERY SYSTEM =====\n");

    printf("\nEnter number of hospital locations: ");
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
            graph[i][j] = 0;
    }

    /* Input hospital locations */

    printf("\nEnter hospital location names:\n");

    for (i = 0; i < n; i++)
    {
        printf("Location %d: ", i + 1);
        scanf("%29s", location[i]);
    }

    /* Input connections */

    printf("\nEnter number of connections: ");
    scanf("%d", &edges);

    printf("\nEnter connected location numbers:\n");

    for (i = 0; i < edges; i++)
    {
        printf("Connection %d: ", i + 1);
        scanf("%d %d", &u, &v);

        if (u < 1 || u > n || v < 1 || v > n || u == v)
        {
            printf("Invalid connection.\n");
            return 1;
        }

        /* Undirected graph */

        graph[u - 1][v - 1] = 1;
        graph[v - 1][u - 1] = 1;
    }

    /* Input source and destination */

    printf("\nEnter pharmacy location number: ");
    scanf("%d", &start);

    printf("Enter patient's room number: ");
    scanf("%d", &goal);

    if (start < 1 || start > n || goal < 1 || goal > n)
    {
        printf("Invalid source or destination.\n");
        return 1;
    }

    start--;
    goal--;

    /* Display adjacency matrix */

    printf("\nHospital Graph (Adjacency Matrix):\n");

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%d ", graph[i][j]);

        printf("\n");
    }

    /* Run BFS */

    printf("\n========== BREADTH FIRST SEARCH ==========\n");

    bfsCount = BFS(start, goal);

    /* Run DFS */

    printf("\n========== DEPTH FIRST SEARCH ==========\n");

    dfsCount = DFS(start, goal);

    /* Compare explored nodes */

    printf("\n========== ALGORITHM COMPARISON ==========\n");

    if (bfsCount != -1)
        printf("BFS Nodes Explored: %d\n", bfsCount);
    else
        printf("BFS: No route found\n");

    if (dfsCount != -1)
        printf("DFS Nodes Explored: %d\n", dfsCount);
    else
        printf("DFS: No route found\n");

    if (bfsCount != -1 && dfsCount != -1)
    {
        if (bfsCount < dfsCount)
            printf("\nBFS explored fewer nodes.\n");
        else if (dfsCount < bfsCount)
            printf("\nDFS explored fewer nodes.\n");
        else
            printf("\nBoth explored the same number of nodes.\n");
    }

    printf("\nBFS guarantees shortest path in an unweighted graph.\n");

    return 0;
}
