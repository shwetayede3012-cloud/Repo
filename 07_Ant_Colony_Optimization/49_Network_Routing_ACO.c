
/*
A communication network consists of 10 routers connected through multiple
communication links. Each link has a different transmission cost and delay.
Develop an ACO-based network routing system to identify an efficient path between a
source router and a destination router.

Requirements:
    • Represent routers as graph nodes.
    • Define link costs and connectivity.
    • Initialize pheromone levels on network links.
    • Define heuristic information based on link cost.
    • Implement ant-based route selection.
    • Update pheromone levels based on successful paths.
    • Identify the path with minimum routing cost.

Expected output: Optimized network path and total routing cost.
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 10
#define ANTS 40
#define ITERATIONS 200
#define ALPHA 1.0
#define BETA 3.0
#define RHO 0.5
#define Q 100.0

double cost[N][N];
double pheromone[N][N];

int source, destination;
int bestPath[N];
int bestLength = 0;
double bestCost = 1e100;

double randomValue(void) {
    return (double)rand() / ((double)RAND_MAX + 1.0);
}

void initializePheromone(void) {
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            pheromone[i][j] = (cost[i][j] > 0) ? 1.0 : 0.0;
        }
    }
}

int constructRoute(int path[], double *totalCost) {
    int visited[N] = {0};
    int current = source;
    int count = 0;

    path[count++] = source;
    visited[source] = 1;
    *totalCost = 0.0;

    while (current != destination && count < N) {
        double probability[N] = {0};
        double total = 0.0;
        double pick, cumulative = 0.0;
        int next = -1;
        int j;

        for (j = 0; j < N; j++) {
            if (cost[current][j] > 0 && !visited[j]) {
                double tau = pheromone[current][j];
                double eta = 1.0 / cost[current][j];

                probability[j] =
                    pow(tau, ALPHA) * pow(eta, BETA);

                total += probability[j];
            }
        }

        if (total <= 0.0 || !isfinite(total))
            return 0;

        pick = randomValue() * total;

        for (j = 0; j < N; j++) {
            if (probability[j] > 0) {
                cumulative += probability[j];

                if (pick <= cumulative) {
                    next = j;
                    break;
                }
            }
        }

        if (next == -1) {
            for (j = N - 1; j >= 0; j--) {
                if (probability[j] > 0) {
                    next = j;
                    break;
                }
            }
        }

        if (next == -1)
            return 0;

        *totalCost += cost[current][next];
        current = next;

        visited[current] = 1;
        path[count++] = current;
    }

    if (current != destination)
        return 0;

    return count;
}

void updatePheromone(int paths[ANTS][N],
                     int lengths[ANTS],
                     double costs[ANTS]) {
    int i, j, k;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (cost[i][j] > 0) {
                pheromone[i][j] *= (1.0 - RHO);

                if (pheromone[i][j] < 0.000001)
                    pheromone[i][j] = 0.000001;
            }
        }
    }

    for (k = 0; k < ANTS; k++) {
        if (lengths[k] == 0)
            continue;

        double deposit = Q / costs[k];

        for (i = 0; i < lengths[k] - 1; i++) {
            int u = paths[k][i];
            int v = paths[k][i + 1];

            pheromone[u][v] += deposit;
            pheromone[v][u] += deposit;
        }
    }
}

void printPath(int path[], int length) {
    int i;

    for (i = 0; i < length; i++) {
        printf("Router %d", path[i]);

        if (i < length - 1)
            printf(" -> ");
    }

    printf("\n");
}

int main(void) {
    int i, j, iteration;

    srand((unsigned int)time(NULL));

    printf("===== ACO NETWORK ROUTING OPTIMIZATION =====\n");

    printf("There are 10 routers numbered 0 to 9.\n");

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

    printf("\nEnter the 10 x 10 link cost matrix.\n");
    printf("Enter 0 if no direct link exists.\n");
    printf("For two-way links, enter a symmetric matrix.\n\n");

    for (i = 0; i < N; i++) {
        printf("Enter row %d: ", i);

        for (j = 0; j < N; j++) {
            if (scanf("%lf", &cost[i][j]) != 1 ||
                cost[i][j] < 0) {
                printf("Invalid link cost.\n");
                return 1;
            }
        }
    }

    for (i = 0; i < N; i++) {
        if (cost[i][i] != 0) {
            printf("Diagonal values must be zero.\n");
            return 1;
        }

        for (j = i + 1; j < N; j++) {
            if (fabs(cost[i][j] - cost[j][i]) > 1e-9) {
                printf("Enter a symmetric matrix for two-way links.\n");
                return 1;
            }
        }
    }

    initializePheromone();

    for (iteration = 0; iteration < ITERATIONS; iteration++) {
        int paths[ANTS][N] = {{0}};
        int lengths[ANTS] = {0};
        double routeCosts[ANTS] = {0};

        for (i = 0; i < ANTS; i++) {
            int path[N];
            double totalCost;

            int count = constructRoute(path, &totalCost);

            if (count > 0) {
                lengths[i] = count;
                routeCosts[i] = totalCost;

                for (j = 0; j < count; j++)
                    paths[i][j] = path[j];

                if (totalCost < bestCost) {
                    bestCost = totalCost;
                    bestLength = count;

                    for (j = 0; j < count; j++)
                        bestPath[j] = path[j];
                }
            }
        }

        updatePheromone(paths, lengths, routeCosts);

        if ((iteration + 1) % 20 == 0) {
            if (bestLength > 0)
                printf("Iteration %3d | Best routing cost: %.2f\n",
                       iteration + 1, bestCost);
            else
                printf("Iteration %3d | No route found yet.\n",
                       iteration + 1);
        }
    }

    printf("\n========== OPTIMIZED NETWORK ROUTE ==========\n");

    if (bestLength == 0) {
        printf("No route found between source and destination.\n");
    } else {
        printf("Source Router: %d\n", source);
        printf("Destination Router: %d\n", destination);

        printf("\nOptimized Path:\n");
        printPath(bestPath, bestLength);

        printf("Minimum Total Routing Cost: %.2f\n", bestCost);
    }

    printf("\n==============================================\n");

    return 0;
}
