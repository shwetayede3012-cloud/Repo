
/*
Program No: 6
Problem Statement:
A smart city navigation system must find the optimal route
between a source location and a destination.

Several roads connect different locations, and each road has
a specific travel distance. The system also has estimated
straight-line distances from each location to the destination.

Implement the A* search algorithm to determine the optimal
route. Show open and closed Lists after each iteration.
*/

#include <stdio.h>
#include <string.h>
#include <math.h>

#define MAX 50
#define INF 999999.0

char location[MAX][30];

double graph[MAX][MAX];
double g[MAX], h[MAX], f[MAX];

int parent[MAX];
int open[MAX], closed[MAX];
int n;

// Find location index by name
int findLocation(char name[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(location[i], name) == 0)
            return i;
    }

    return -1;
}

// Display OPEN and CLOSED lists
void displayLists() {
    printf("\n--------------- OPEN LIST ---------------\n");
    printf("%-12s %-10s %-10s %-10s\n",
           "Location", "g(n)", "h(n)", "f(n)");

    int found = 0;

    for (int i = 0; i < n; i++) {
        if (open[i]) {
            printf("%-12s %-10.2f %-10.2f %-10.2f\n",
                   location[i], g[i], h[i], f[i]);
            found = 1;
        }
    }

    if (!found)
        printf("Empty\n");

    printf("\n-------------- CLOSED LIST --------------\n");
    printf("%-12s %-10s %-10s %-10s\n",
           "Location", "g(n)", "h(n)", "f(n)");

    found = 0;

    for (int i = 0; i < n; i++) {
        if (closed[i]) {
            printf("%-12s %-10.2f %-10.2f %-10.2f\n",
                   location[i], g[i], h[i], f[i]);
            found = 1;
        }
    }

    if (!found)
        printf("Empty\n");

    printf("------------------------------------------\n");
}

// Find location having minimum f(n)
int getBestLocation() {
    int best = -1;

    for (int i = 0; i < n; i++) {
        if (open[i]) {
            if (best == -1 || f[i] < f[best])
                best = i;
        }
    }

    return best;
}

// Display final optimal route
void displayPath(int start, int goal) {
    int path[MAX];
    int count = 0;
    int current = goal;

    while (current != -1 && count < MAX) {
        path[count++] = current;

        if (current == start)
            break;

        current = parent[current];
    }

    if (count == 0 || path[count - 1] != start) {
        printf("\nNo route found!\n");
        return;
    }

    printf("\n==========================================\n");
    printf("          SMART CITY NAVIGATION\n");
    printf("==========================================\n");

    printf("Optimal Route: ");

    for (int i = count - 1; i >= 0; i--) {
        printf("%s", location[path[i]]);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nTotal Travel Distance: %.2f units\n", g[goal]);

    printf("==========================================\n");
}

// A* Search Algorithm
void aStar(int start, int goal) {
    for (int i = 0; i < n; i++) {
        g[i] = INF;
        f[i] = INF;
        parent[i] = -1;
        open[i] = 0;
        closed[i] = 0;
    }

    g[start] = 0;
    f[start] = h[start];
    open[start] = 1;

    int iteration = 0;

    printf("\n========== A* SEARCH STARTED ==========\n");

    while (1) {
        int current = getBestLocation();

        if (current == -1) {
            printf("\nDestination is unreachable!\n");
            return;
        }

        iteration++;

        printf("\n\n========== ITERATION %d ==========\n",
               iteration);

        printf("Selected Location: %s\n",
               location[current]);

        open[current] = 0;
        closed[current] = 1;

        // Check whether destination is reached
        if (current == goal) {
            displayLists();

            printf("\nDestination reached successfully!\n");

            displayPath(start, goal);
            return;
        }

        // Explore neighbouring locations
        for (int i = 0; i < n; i++) {
            if (graph[current][i] < INF) {

                double newG = g[current] + graph[current][i];

                if (newG < g[i]) {
                    g[i] = newG;
                    f[i] = g[i] + h[i];
                    parent[i] = current;

                    // Add or reopen location in OPEN
                    if (closed[i]) {
                        closed[i] = 0;
                    }

                    open[i] = 1;

                    printf("Updated %s: g=%.2f, h=%.2f, f=%.2f\n",
                           location[i], g[i], h[i], f[i]);
                }
            }
        }

        // Show both lists after every iteration
        displayLists();
    }
}

int main() {
    int edges;
    char source[30], destination[30];

    printf("==========================================\n");
    printf("       SMART CITY NAVIGATION USING A*\n");
    printf("==========================================\n");

    printf("\nEnter number of locations: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX) {
        printf("Invalid number of locations!\n");
        return 1;
    }

    // Initialize graph
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            graph[i][j] = (i == j) ? 0 : INF;
        }
    }

    // Input location names
    printf("\nEnter location names:\n");

    for (int i = 0; i < n; i++) {
        printf("Location %d: ", i + 1);
        scanf("%29s", location[i]);

        for (int j = 0; j < i; j++) {
            if (strcmp(location[i], location[j]) == 0) {
                printf("Duplicate location name!\n");
                return 1;
            }
        }
    }

    // Input roads
    printf("\nEnter number of roads: ");
    scanf("%d", &edges);

    if (edges < 0 || edges > MAX * (MAX - 1) / 2) {
        printf("Invalid number of roads!\n");
        return 1;
    }

    printf("\nEnter roads as: Location1 Location2 Distance\n");

    for (int i = 0; i < edges; i++) {
        char a[30], b[30];
        double distance;

        printf("Road %d: ", i + 1);
        scanf("%29s %29s %lf", a, b, &distance);

        int u = findLocation(a);
        int v = findLocation(b);

        if (u == -1 || v == -1 || u == v || distance <= 0) {
            printf("Invalid road details! Try again.\n");
            i--;
            continue;
        }

        // Undirected graph
        graph[u][v] = distance;
        graph[v][u] = distance;
    }

    // Input source and destination
    printf("\nEnter source location: ");
    scanf("%29s", source);

    printf("Enter destination location: ");
    scanf("%29s", destination);

    int start = findLocation(source);
    int goal = findLocation(destination);

    if (start == -1 || goal == -1) {
        printf("\nInvalid source or destination!\n");
        return 1;
    }

    // Input heuristic values
    printf("\nEnter estimated straight-line distance");
    printf(" from each location to %s:\n", destination);

    for (int i = 0; i < n; i++) {
        printf("h(%s): ", location[i]);
        scanf("%lf", &h[i]);

        if (h[i] < 0) {
            printf("Heuristic cannot be negative!\n");
            return 1;
        }
    }

    aStar(start, goal);

    return 0;
}
