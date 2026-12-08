/*
A computer network consists of 10 routers interconnected through communication
links. Each link has a different transmission cost and delay.
Develop a PSO-based optimization system to find an efficient path between a source
router and destination router.

Requirements:
    • Represent particles as candidate network paths.
    • Define fitness using transmission cost and delay.
    • Ensure that selected paths contain valid network links.
    • Implement pBest and gBest.
    • Identify the best routing path.

Expected output: Optimized network path with minimum routing cost
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define PARTICLES 30
#define ITERATIONS 100

#define MAX_PATH N

#define COST_WEIGHT 0.7
#define DELAY_WEIGHT 0.3

#define C1 0.3
#define C2 0.5

#define INF 999999.0

typedef struct {
    int path[MAX_PATH];
    int length;
    double fitness;

    int bestPath[MAX_PATH];
    int bestLength;
    double bestFitness;
} Particle;

double cost[N][N];
double delay[N][N];

int source, destination;

double random01() {
    return (double)rand() / RAND_MAX;
}

int isVisited(int path[], int length, int node) {
    for (int i = 0; i < length; i++) {
        if (path[i] == node)
            return 1;
    }
    return 0;
}

double calculateFitness(int path[], int length) {
    double totalCost = 0;
    double totalDelay = 0;

    for (int i = 0; i < length - 1; i++) {
        int u = path[i];
        int v = path[i + 1];

        if (cost[u][v] >= INF)
            return INF;

        totalCost += cost[u][v];
        totalDelay += delay[u][v];
    }

    return COST_WEIGHT * totalCost +
           DELAY_WEIGHT * totalDelay;
}

double totalCost(int path[], int length) {
    double result = 0;

    for (int i = 0; i < length - 1; i++)
        result += cost[path[i]][path[i + 1]];

    return result;
}

double totalDelay(int path[], int length) {
    double result = 0;

    for (int i = 0; i < length - 1; i++)
        result += delay[path[i]][path[i + 1]];

    return result;
}

int dfs(int current, int visited[], int path[],
        int *length) {

    visited[current] = 1;
    path[(*length)++] = current;

    if (current == destination)
        return 1;

    int neighbors[N];
    int count = 0;

    for (int i = 0; i < N; i++) {
        if (cost[current][i] < INF && !visited[i])
            neighbors[count++] = i;
    }

    for (int i = count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = neighbors[i];
        neighbors[i] = neighbors[j];
        neighbors[j] = temp;
    }

    for (int i = 0; i < count; i++) {
        if (dfs(neighbors[i], visited, path, length))
            return 1;
    }

    (*length)--;
    visited[current] = 0;

    return 0;
}

int generateRandomPath(int path[], int *length) {
    int visited[N] = {0};

    *length = 0;

    return dfs(source, visited, path, length);
}

int getNextHop(int path[], int length, int current) {
    for (int i = 0; i < length - 1; i++) {
        if (path[i] == current)
            return path[i + 1];
    }

    return -1;
}

int buildNewPath(Particle *p, int newPath[],
                 int *newLength) {

    int visited[N] = {0};

    int current = source;
    *newLength = 0;

    newPath[(*newLength)++] = source;
    visited[source] = 1;

    while (current != destination &&
           *newLength < MAX_PATH) {

        int next = -1;

        double r = random01();

        int pNext = getNextHop(
            p->bestPath, p->bestLength, current
        );

        int gNext = getNextHop(
            globalBestPath, globalBestLength, current
        );

        if (r < C2 && gNext != -1 &&
            !visited[gNext] &&
            cost[current][gNext] < INF) {

            next = gNext;
        }
        else if (r < C2 + C1 && pNext != -1 &&
                 !visited[pNext] &&
                 cost[current][pNext] < INF) {

            next = pNext;
        }
        else {
            int neighbors[N];
            int count = 0;

            for (int i = 0; i < N; i++) {
                if (cost[current][i] < INF &&
                    !visited[i]) {
                    neighbors[count++] = i;
                }
            }

            if (count > 0)
                next = neighbors[rand() % count];
        }

        if (next == -1)
            return 0;

        current = next;
        visited[current] = 1;
        newPath[(*newLength)++] = current;
    }

    return current == destination;
}

int globalBestPath[MAX_PATH];
int globalBestLength;
double globalBestFitness = INF;

void copyPath(int destinationPath[], int sourcePath[],
              int length) {

    for (int i = 0; i < length; i++)
        destinationPath[i] = sourcePath[i];
}

int main() {
    Particle swarm[PARTICLES];

    int edges, u, v;
    int i, j, iteration;

    srand((unsigned int)time(NULL));

    printf("===== PSO NETWORK ROUTING OPTIMIZATION =====\n");

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            cost[i][j] = INF;
            delay[i][j] = 0;
        }
    }

    printf("\nRouters are numbered from 0 to 9.\n");

    printf("Enter number of communication links: ");
    scanf("%d", &edges);

    if (edges < 1 || edges > 45) {
        printf("Invalid number of links.\n");
        return 1;
    }

    printf("\nEnter each link as: Router1 Router2 Cost Delay\n");

    for (i = 0; i < edges; i++) {
        double c, d;

        printf("Link %d: ", i + 1);
        scanf("%d %d %lf %lf", &u, &v, &c, &d);

        if (u < 0 || u >= N || v < 0 || v >= N ||
            u == v || c <= 0 || d <= 0) {
            printf("Invalid link information.\n");
            return 1;
        }

        cost[u][v] = cost[v][u] = c;
        delay[u][v] = delay[v][u] = d;
    }

    printf("\nEnter source router (0-9): ");
    scanf("%d", &source);

    printf("Enter destination router (0-9): ");
    scanf("%d", &destination);

    if (source < 0 || source >= N ||
        destination < 0 || destination >= N ||
        source == destination) {
        printf("Invalid source or destination.\n");
        return 1;
    }

    int checkPath[MAX_PATH];
    int checkLength;

    if (!generateRandomPath(checkPath, &checkLength)) {
        printf("\nNo valid path exists between source and destination.\n");
        return 1;
    }

    globalBestFitness = INF;

    for (i = 0; i < PARTICLES; i++) {

        if (!generateRandomPath(
                swarm[i].path, &swarm[i].length)) {
            printf("Unable to initialize particle.\n");
            return 1;
        }

        swarm[i].fitness = calculateFitness(
            swarm[i].path, swarm[i].length
        );

        copyPath(
            swarm[i].bestPath,
            swarm[i].path,
            swarm[i].length
        );

        swarm[i].bestLength = swarm[i].length;
        swarm[i].bestFitness = swarm[i].fitness;

        if (swarm[i].fitness < globalBestFitness) {
            globalBestFitness = swarm[i].fitness;
            globalBestLength = swarm[i].length;

            copyPath(
                globalBestPath,
                swarm[i].path,
                swarm[i].length
            );
        }
    }

    printf("\nInitial best routing fitness: %.2f\n",
           globalBestFitness);

    for (iteration = 0; iteration < ITERATIONS; iteration++) {

        for (i = 0; i < PARTICLES; i++) {

            int newPath[MAX_PATH];
            int newLength = 0;

            if (!buildNewPath(
                    &swarm[i], newPath, &newLength)) {

                if (!generateRandomPath(newPath, &newLength))
                    continue;
            }

            double newFitness = calculateFitness(
                newPath, newLength
            );

            if (newFitness < swarm[i].bestFitness) {

                swarm[i].bestFitness = newFitness;
                swarm[i].bestLength = newLength;

                copyPath(
                    swarm[i].bestPath,
                    newPath,
                    newLength
                );
            }

            if (newFitness < globalBestFitness) {

                globalBestFitness = newFitness;
                globalBestLength = newLength;

                copyPath(
                    globalBestPath,
                    newPath,
                    newLength
                );
            }

            copyPath(
                swarm[i].path,
                newPath,
                newLength
            );

            swarm[i].length = newLength;
            swarm[i].fitness = newFitness;
        }
    }

    printf("\n========== OPTIMIZATION RESULT ==========\n");

    printf("\nBest Network Path: ");

    for (i = 0; i < globalBestLength; i++) {
        printf("%d", globalBestPath[i]);

        if (i < globalBestLength - 1)
            printf(" -> ");
    }

    printf("\nTotal Transmission Cost : %.2f",
           totalCost(globalBestPath, globalBestLength));

    printf("\nTotal Transmission Delay: %.2f",
           totalDelay(globalBestPath, globalBestLength));

    printf("\nMinimum Routing Fitness : %.2f\n",
           globalBestFitness);

    printf("\n=========================================\n");

    return 0;
}
