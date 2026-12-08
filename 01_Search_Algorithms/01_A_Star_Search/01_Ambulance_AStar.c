/*Problem Title: Emergency Ambulance Dispatch using Heuristic Search
Problem Statement:
A city road network is represented as a weighted, undirected graph G = (V, E), where
vertices represent intersections with 2D GPS coordinates (xi, yi) and edges represent
roads with travel times w(u, v) in minutes. An ambulance stationed at node S must
reach an accident site at node G as quickly as possible. Implement A* Search. Show
open and closed Lists after each iteration*/
#include <stdio.h>
#include <math.h>
#include <float.h>

#define MAX 50
#define INF 999999.0

typedef struct {
    char name;
    double x, y;
} Node;

Node nodes[MAX];

double graph[MAX][MAX];
double g[MAX], h[MAX], f[MAX];

int parent[MAX];
int state[MAX];
// 0 = Not Visited
// 1 = OPEN
// 2 = CLOSED

int n;

// Calculate Euclidean distance between two GPS coordinates
double distance(int a, int b) {
    double dx = nodes[a].x - nodes[b].x;
    double dy = nodes[a].y - nodes[b].y;

    return sqrt(dx * dx + dy * dy);
}

// Find node index using its name
int findNode(char name) {
    for (int i = 0; i < n; i++) {
        if (nodes[i].name == name)
            return i;
    }

    return -1;
}

// Display OPEN and CLOSED lists
void displayLists() {
    printf("\nOPEN LIST:\n");
    printf("---------------------------------------------\n");
    printf("Node\tg(n)\th(n)\tf(n)\n");
    printf("---------------------------------------------\n");

    int found = 0;

    for (int i = 0; i < n; i++) {
        if (state[i] == 1) {
            printf("%c\t%.2f\t%.2f\t%.2f\n",
                   nodes[i].name, g[i], h[i], f[i]);
            found = 1;
        }
    }

    if (!found)
        printf("Empty\n");

    printf("\nCLOSED LIST:\n");
    printf("---------------------------------------------\n");
    printf("Node\tg(n)\th(n)\tf(n)\n");
    printf("---------------------------------------------\n");

    found = 0;

    for (int i = 0; i < n; i++) {
        if (state[i] == 2) {
            printf("%c\t%.2f\t%.2f\t%.2f\n",
                   nodes[i].name, g[i], h[i], f[i]);
            found = 1;
        }
    }

    if (!found)
        printf("Empty\n");

    printf("---------------------------------------------\n");
}

// Calculate an admissible heuristic in minutes
void calculateHeuristic(int goal) {
    double minRatio = DBL_MAX;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (graph[i][j] < INF) {
                double d = distance(i, j);

                if (d > 0) {
                    double ratio = graph[i][j] / d;

                    if (ratio < minRatio)
                        minRatio = ratio;
                }
            }
        }
    }

    if (minRatio == DBL_MAX)
        minRatio = 0;

    for (int i = 0; i < n; i++) {
        h[i] = distance(i, goal) * minRatio;
    }
}

// Find node with minimum f(n) in OPEN
int getBestNode() {
    int best = -1;

    for (int i = 0; i < n; i++) {
        if (state[i] == 1) {
            if (best == -1 ||
                f[i] < f[best] ||
                (fabs(f[i] - f[best]) < 1e-9 &&
                 h[i] < h[best])) {
                best = i;
            }
        }
    }

    return best;
}

// Display final route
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
        printf("\nNo valid path found.\n");
        return;
    }

    printf("\n=============================================\n");
    printf("       EMERGENCY AMBULANCE ROUTE\n");
    printf("=============================================\n");

    printf("Shortest Route: ");

    for (int i = count - 1; i >= 0; i--) {
        printf("%c", nodes[path[i]].name);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nTotal Travel Time: %.2f minutes\n", g[goal]);

    printf("=============================================\n");
}

// A* Search Algorithm
void aStar(int start, int goal) {
    for (int i = 0; i < n; i++) {
        g[i] = INF;
        f[i] = INF;
        parent[i] = -1;
        state[i] = 0;
    }

    calculateHeuristic(goal);

    g[start] = 0;
    f[start] = g[start] + h[start];
    state[start] = 1;

    int iteration = 0;

    printf("\n========== A* SEARCH STARTED ==========\n");

    while (1) {
        int current = getBestNode();

        if (current == -1) {
            printf("\nDestination is unreachable!\n");
            return;
        }

        iteration++;

        printf("\n\n========== ITERATION %d ==========\n", iteration);
        printf("Selected Node: %c\n", nodes[current].name);

        state[current] = 2;

        // Destination reached
        if (current == goal) {
            displayLists();
            printf("\nGoal node reached successfully!\n");
            displayPath(start, goal);
            return;
        }

        // Explore neighbouring nodes
        for (int i = 0; i < n; i++) {
            if (graph[current][i] < INF) {
                if (state[i] == 2)
                    continue;

                double newG = g[current] + graph[current][i];

                if (newG < g[i]) {
                    g[i] = newG;
                    f[i] = g[i] + h[i];
                    parent[i] = current;
                    state[i] = 1;

                    printf("Updated Node %c: g=%.2f, h=%.2f, f=%.2f\n",
                           nodes[i].name, g[i], h[i], f[i]);
                }
            }
        }

        displayLists();
    }
}

int main() {
    int edges;
    char source, destination;

    printf("=============================================\n");
    printf("   EMERGENCY AMBULANCE DISPATCH USING A*\n");
    printf("=============================================\n");

    printf("\nEnter number of intersections: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX) {
        printf("Invalid number of intersections!\n");
        return 1;
    }

    // Initialize graph
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            graph[i][j] = (i == j) ? 0 : INF;
        }
    }

    // Input node names and GPS coordinates
    printf("\nEnter intersection name and GPS coordinates (x y):\n");

    for (int i = 0; i < n; i++) {
        printf("Intersection %d: ", i + 1);
        scanf(" %c %lf %lf",
              &nodes[i].name,
              &nodes[i].x,
              &nodes[i].y);

        if (findNode(nodes[i].name) != i) {
            printf("Duplicate intersection name!\n");
            return 1;
        }
    }

    // Input roads
    printf("\nEnter number of roads: ");
    scanf("%d", &edges);

    if (edges < 0 || edges > MAX * (MAX - 1) / 2) {
        printf("Invalid number of roads!\n");
        return 1;
    }

    printf("\nEnter roads as: Start End TravelTime\n");

    for (int i = 0; i < edges; i++) {
        char u, v;
        double time;

        printf("Road %d: ", i + 1);
        scanf(" %c %c %lf", &u, &v, &time);

        int a = findNode(u);
        int b = findNode(v);

        if (a == -1 || b == -1 || a == b || time <= 0) {
            printf("Invalid road details! Try again.\n");
            i--;
            continue;
        }

        graph[a][b] = time;
        graph[b][a] = time;
    }

    // Input source and destination
    printf("\nEnter ambulance starting node: ");
    scanf(" %c", &source);

    printf("Enter accident site node: ");
    scanf(" %c", &destination);

    int start = findNode(source);
    int goal = findNode(destination);

    if (start == -1 || goal == -1) {
        printf("\nInvalid source or destination!\n");
        return 1;
    }

    aStar(start, goal);

    return 0;
}
