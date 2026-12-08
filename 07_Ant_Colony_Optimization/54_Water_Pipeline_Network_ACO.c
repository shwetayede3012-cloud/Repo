/*
A municipality wants to establish a water distribution network connecting a central
reservoir to multiple residential areas. Different pipeline connections have different
installation costs.
Develop an ACO-based optimization system to identify a low-cost network connecting
all required locations.

Requirements:
    • Represent water distribution points as graph nodes.
    • Define pipeline installation costs.
    • Initialize pheromone values.
    • Define heuristic information using installation costs.
    • Apply pheromone evaporation and deposition.
    • Identify a low-cost connected network.

Expected output: Optimized pipeline network and total installation cost.
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX 20
#define ANTS 50
#define ITERATIONS 200

#define ALPHA 1.0
#define BETA 3.0
#define RHO 0.5
#define Q 100.0

int n;

double cost[MAX][MAX];
double pheromone[MAX][MAX];

int bestTree[MAX][2];
int bestEdges = 0;
double bestCost = 1e100;

double random01(void) {
    return (double)rand() / ((double)RAND_MAX + 1.0);
}

/* Construct a connected, cycle-free pipeline network */
int constructTree(int tree[][2], double *totalCost) {
    int visited[MAX] = {0};
    int edgeCount = 0;
    int i;

    /* Node 0 is the central reservoir */
    visited[0] = 1;
    *totalCost = 0.0;

    while (edgeCount < n - 1) {
        double weight[MAX][MAX] = {{0.0}};
        double totalWeight = 0.0;
        double pick, cumulative = 0.0;

        int from = -1;
        int to = -1;

        /* Find possible connections from visited to unvisited nodes */
        for (i = 0; i < n; i++) {
            int j;

            if (!visited[i])
                continue;

            for (j = 0; j < n; j++) {
                if (!visited[j] && cost[i][j] > 0.0) {
                    double eta = 1.0 / cost[i][j];

                    weight[i][j] =
                        pow(pheromone[i][j], ALPHA) *
                        pow(eta, BETA);

                    totalWeight += weight[i][j];
                }
            }
        }

        if (totalWeight <= 0.0)
            return 0;

        /* Roulette wheel selection */
        pick = random01() * totalWeight;

        for (i = 0; i < n && to == -1; i++) {
            int j;

            for (j = 0; j < n; j++) {
                cumulative += weight[i][j];

                if (weight[i][j] > 0.0 &&
                    pick <= cumulative) {
                    from = i;
                    to = j;
                    break;
                }
            }
        }

        if (to == -1) {
            for (i = 0; i < n && to == -1; i++) {
                int j;

                for (j = 0; j < n; j++) {
                    if (weight[i][j] > 0.0) {
                        from = i;
                        to = j;
                        break;
                    }
                }
            }
        }

        if (to == -1)
            return 0;

        /* Add selected pipeline */
        tree[edgeCount][0] = from;
        tree[edgeCount][1] = to;

        edgeCount++;

        *totalCost += cost[from][to];

        visited[to] = 1;
    }

    return edgeCount;
}

/* Pheromone evaporation and deposition */
void updatePheromone(
    int trees[ANTS][MAX][2],
    int edgeCounts[ANTS],
    double treeCosts[ANTS]) {

    int i, j, a, e;

    /* Evaporation */
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            pheromone[i][j] *= (1.0 - RHO);

            if (pheromone[i][j] < 0.000001)
                pheromone[i][j] = 0.000001;
        }
    }

    /* Deposit pheromone on successful networks */
    for (a = 0; a < ANTS; a++) {
        if (edgeCounts[a] != n - 1 ||
            treeCosts[a] <= 0.0)
            continue;

        double deposit = Q / treeCosts[a];

        for (e = 0; e < edgeCounts[a]; e++) {
            int u = trees[a][e][0];
            int v = trees[a][e][1];

            pheromone[u][v] += deposit;
            pheromone[v][u] += deposit;
        }
    }
}

int main(void) {
    int i, j, iteration;

    srand((unsigned int)time(NULL));

    printf("===== ACO WATER DISTRIBUTION NETWORK =====\n");

    printf("Enter number of locations (2-%d): ", MAX);

    if (scanf("%d", &n) != 1 || n < 2 || n > MAX) {
        printf("Invalid number of locations.\n");
        return 1;
    }

    printf("\nNode 0 is the central reservoir.\n");

    printf("Enter symmetric pipeline installation cost matrix.\n");
    printf("Enter 0 when no direct pipeline connection exists.\n\n");

    /* Input cost matrix */
    for (i = 0; i < n; i++) {
        printf("Row %d: ", i);

        for (j = 0; j < n; j++) {
            if (scanf("%lf", &cost[i][j]) != 1 ||
                cost[i][j] < 0.0) {
                printf("Invalid pipeline cost.\n");
                return 1;
            }
        }
    }

    /* Validate matrix */
    for (i = 0; i < n; i++) {
        if (cost[i][i] != 0.0) {
            printf("Diagonal values must be 0.\n");
            return 1;
        }

        for (j = i + 1; j < n; j++) {
            if (fabs(cost[i][j] - cost[j][i]) > 1e-9) {
                printf("Cost matrix must be symmetric.\n");
                return 1;
            }
        }
    }

    /* Initialize pheromone */
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            pheromone[i][j] = 1.0;
        }
    }

    /* ACO iterations */
    for (iteration = 0; iteration < ITERATIONS; iteration++) {
        int trees[ANTS][MAX][2];
        int edgeCounts[ANTS] = {0};
        double treeCosts[ANTS] = {0.0};

        for (i = 0; i < ANTS; i++) {
            int tree[MAX][2];
            double total;

            int count = constructTree(tree, &total);

            if (count == n - 1) {
                edgeCounts[i] = count;
                treeCosts[i] = total;

                for (j = 0; j < count; j++) {
                    trees[i][j][0] = tree[j][0];
                    trees[i][j][1] = tree[j][1];
                }

                /* Store the best network */
                if (total < bestCost) {
                    bestCost = total;
                    bestEdges = count;

                    for (j = 0; j < count; j++) {
                        bestTree[j][0] = tree[j][0];
                        bestTree[j][1] = tree[j][1];
                    }
                }
            }
        }

        updatePheromone(trees, edgeCounts, treeCosts);

        if ((iteration + 1) % 20 == 0) {
            if (bestEdges == n - 1) {
                printf("Iteration %3d | Best network cost = %.2f\n",
                       iteration + 1, bestCost);
            } else {
                printf("Iteration %3d | No connected network found yet.\n",
                       iteration + 1);
            }
        }
    }

    /* Display final network */
    if (bestEdges != n - 1) {
        printf("\nNo connected pipeline network exists for the given matrix.\n");
        return 0;
    }

    printf("\n========== OPTIMIZED PIPELINE NETWORK ==========\n");

    printf("Reservoir is node 0.\n");

    for (i = 0; i < bestEdges; i++) {
        int u = bestTree[i][0];
        int v = bestTree[i][1];

        printf("Pipeline: %d <-> %d | Installation cost: %.2f\n",
               u, v, cost[u][v]);
    }

    printf("\nTotal installation cost: %.2f\n", bestCost);

    printf("Number of pipelines installed: %d\n", bestEdges);

    printf("All %d locations are connected to the reservoir.\n", n);

    printf("================================================\n");

    return 0;
}
