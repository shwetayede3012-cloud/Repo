
/*
An ambulance service needs to transport patients from a hospital to different
emergency locations in a city. The road network consists of several intersections, and
each road has a different travelling time.
Develop an ACO-based route optimization system to identify the shortest-time path
from the hospital to an emergency location.

Requirements:
    • Represent intersections as graph nodes.
    • Assign travelling times to road connections.
    • Initialize pheromone values.
    • Calculate the probability of selecting the next intersection.
    • Implement pheromone updating.
    • Identify the minimum-time route.

Expected output: Optimized ambulance route and estimated travelling time.
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX 20
#define ANTS 40
#define ITERATIONS 200
#define ALPHA 1.0
#define BETA 3.0
#define RHO 0.5
#define Q 100.0

int n, source, destination;
double road[MAX][MAX];
double pheromone[MAX][MAX];

int bestPath[MAX];
int bestLength;
double bestTime = 1e100;

double randomValue(void) {
    return (double)rand() / ((double)RAND_MAX + 1.0);
}

void initializePheromone(void) {
    int i, j;

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            pheromone[i][j] = (road[i][j] > 0) ? 1.0 : 0.0;
        }
    }
}

int constructRoute(int path[], double *totalTime) {
    int visited[MAX] = {0};
    int current = source;
    int count = 0;

    path[count++] = source;
    visited[source] = 1;
    *totalTime = 0.0;

    while (current != destination && count < n) {
        double probability[MAX] = {0};
        double total = 0.0;
        double pick, cumulative = 0.0;
        int next = -1;
        int j;

        for (j = 0; j < n; j++) {
            if (road[current][j] > 0 && !visited[j]) {
                double tau = pheromone[current][j];
                double eta = 1.0 / road[current][j];

                probability[j] =
                    pow(tau, ALPHA) * pow(eta, BETA);

                total += probability[j];
            }
        }

        if (total <= 0.0 || !isfinite(total))
            return 0;

        pick = randomValue() * total;

        for (j = 0; j < n; j++) {
            if (probability[j] > 0) {
                cumulative += probability[j];

                if (pick <= cumulative) {
                    next = j;
                    break;
                }
            }
        }

        if (next == -1) {
            for (j = n - 1; j >= 0; j--) {
                if (probability[j] > 0) {
                    next = j;
                    break;
                }
            }
        }

        if (next == -1)
            return 0;

        *totalTime += road[current][next];
        current = next;

        visited[current] = 1;
        path[count++] = current;
    }

    if (current != destination)
        return 0;

    return count;
}

void updatePheromone(int paths[ANTS][MAX],
                     int lengths[ANTS],
                     double times[ANTS]) {
    int i, j, k;

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (road[i][j] > 0) {
                pheromone[i][j] *= (1.0 - RHO);

                if (pheromone[i][j] < 0.000001)
                    pheromone[i][j] = 0.000001;
            }
        }
    }

    for (k = 0; k < ANTS; k++) {
        if (lengths[k] == 0)
            continue;

        double deposit = Q / times[k];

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
        printf("%d", path[i]);

        if (i < length - 1)
            printf(" -> ");
    }

    printf("\n");
}

int main(void) {
    int i, j, iteration;

    srand((unsigned int)time(NULL));

    printf("===== ACO AMBULANCE ROUTE OPTIMIZATION =====\n");

    printf("Enter number of intersections (2-%d): ", MAX);
    scanf("%d", &n);

    if (n < 2 || n > MAX) {
        printf("Invalid number of intersections.\n");
        return 1;
    }

    printf("Enter source hospital node (0 to %d): ", n - 1);
    scanf("%d", &source);

    printf("Enter destination emergency node (0 to %d): ", n - 1);
    scanf("%d", &destination);

    if (source < 0 || source >= n ||
        destination < 0 || destination >= n ||
        source == destination) {
        printf("Invalid source or destination.\n");
        return 1;
    }

    printf("\nEnter road travelling-time matrix.\n");
    printf("Enter 0 if there is no direct road.\n");
    printf("For two-way roads, enter a symmetric matrix.\n\n");

    for (i = 0; i < n; i++) {
        printf("Enter row %d: ", i);

        for (j = 0; j < n; j++) {
            scanf("%lf", &road[i][j]);

            if (road[i][j] < 0) {
                printf("Travel time cannot be negative.\n");
                return 1;
            }
        }
    }

    for (i = 0; i < n; i++) {
        if (road[i][i] != 0) {
            printf("Diagonal values must be zero.\n");
            return 1;
        }

        for (j = i + 1; j < n; j++) {
            if (fabs(road[i][j] - road[j][i]) > 1e-9) {
                printf("Enter a symmetric matrix for two-way roads.\n");
                return 1;
            }
        }
    }

    initializePheromone();

    for (iteration = 0; iteration < ITERATIONS; iteration++) {
        int paths[ANTS][MAX];
        int lengths[ANTS] = {0};
        double times[ANTS] = {0};

        for (i = 0; i < ANTS; i++) {
            int path[MAX];
            double routeTime;

            int count = constructRoute(path, &routeTime);

            if (count > 0) {
                lengths[i] = count;
                times[i] = routeTime;

                for (j = 0; j < count; j++)
                    paths[i][j] = path[j];

                if (routeTime < bestTime) {
                    bestTime = routeTime;
                    bestLength = count;

                    for (j = 0; j < count; j++)
                        bestPath[j] = path[j];
                }
            }
        }

        updatePheromone(paths, lengths, times);

        if ((iteration + 1) % 20 == 0) {
            if (bestTime < 1e100)
                printf("Iteration %3d | Best travelling time: %.2f\n",
                       iteration + 1, bestTime);
            else
                printf("Iteration %3d | No route found yet.\n",
                       iteration + 1);
        }
    }

    printf("\n========== OPTIMIZED AMBULANCE ROUTE ==========\n");

    if (bestTime >= 1e100) {
        printf("No route found by ACO.\n");
        printf("Check whether a road connection exists between source and destination.\n");
    } else {
        printf("Hospital Node: %d\n", source);
        printf("Emergency Node: %d\n", destination);

        printf("Minimum-time route:\n");
        printPath(bestPath, bestLength);

        printf("Estimated travelling time: %.2f minutes\n", bestTime);
    }

    printf("\n===============================================\n");

    return 0;
}
