
/*
An electric vehicle must travel from its starting location to a destination through a city
with multiple charging stations. The vehicle has limited battery capacity, and each
charging station is located at a different distance.
Develop an ACO-based route planning system to minimize travelling distance while
ensuring sufficient battery availability.

Requirements:
    • Represent locations and charging stations as graph nodes.
    • Define distances and energy consumption between locations.
    • Include battery capacity constraints.
    • Implement pheromone-based route selection.
    • Apply pheromone updating.
    • Identify an energy-efficient feasible route.

Expected output: Optimized EV route with charging station selection.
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

int n, source, destination;
int isStation[MAX];

double capacity, initialBattery;
double distanceMatrix[MAX][MAX];
double energyMatrix[MAX][MAX];
double pheromone[MAX][MAX];

int bestPath[MAX];
int bestLength = 0;
double bestDistance = 1e100;

double random01(void) {
    return (double)rand() / ((double)RAND_MAX + 1.0);
}

/* Construct one battery-feasible route */
int constructRoute(int path[], int *length,
                   double *totalDistance) {
    int visited[MAX] = {0};
    int current = source;
    double battery = initialBattery;
    int count = 0, steps;

    if (isStation[current])
        battery = capacity;

    path[count++] = current;
    visited[current] = 1;
    *totalDistance = 0.0;

    for (steps = 0; steps < n - 1; steps++) {
        double weights[MAX] = {0.0};
        double totalWeight = 0.0;
        double pick, cumulative = 0.0;
        int next = -1, j;

        if (current == destination) {
            *length = count;
            return 1;
        }

        /* Recharge when present at a charging station */
        if (isStation[current])
            battery = capacity;

        /* Calculate probability for feasible next nodes */
        for (j = 0; j < n; j++) {
            if (!visited[j] &&
                distanceMatrix[current][j] > 0.0 &&
                energyMatrix[current][j] <= battery) {

                double eta = 1.0 / distanceMatrix[current][j];

                weights[j] =
                    pow(pheromone[current][j], ALPHA) *
                    pow(eta, BETA);

                totalWeight += weights[j];
            }
        }

        if (totalWeight <= 0.0)
            return 0;

        /* Roulette wheel selection */
        pick = random01() * totalWeight;

        for (j = 0; j < n; j++) {
            cumulative += weights[j];

            if (weights[j] > 0.0 && pick <= cumulative) {
                next = j;
                break;
            }
        }

        if (next == -1) {
            for (j = n - 1; j >= 0; j--) {
                if (weights[j] > 0.0) {
                    next = j;
                    break;
                }
            }
        }

        if (next == -1)
            return 0;

        /* Move the EV to the selected node */
        battery -= energyMatrix[current][next];

        *totalDistance += distanceMatrix[current][next];

        current = next;
        visited[current] = 1;
        path[count++] = current;

        /* Recharge after reaching a charging station */
        if (isStation[current])
            battery = capacity;
    }

    if (current == destination) {
        *length = count;
        return 1;
    }

    return 0;
}

/* Evaporate and deposit pheromones */
void updatePheromones(int paths[ANTS][MAX],
                      int lengths[ANTS],
                      double routeDistances[ANTS]) {
    int i, j, k;

    /* Pheromone evaporation */
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            pheromone[i][j] *= (1.0 - RHO);

            if (pheromone[i][j] < 0.000001)
                pheromone[i][j] = 0.000001;
        }
    }

    /* Pheromone deposition on successful routes */
    for (k = 0; k < ANTS; k++) {
        if (lengths[k] < 2 || routeDistances[k] <= 0.0)
            continue;

        double deposit = Q / routeDistances[k];

        for (i = 0; i < lengths[k] - 1; i++) {
            int from = paths[k][i];
            int to = paths[k][i + 1];

            pheromone[from][to] += deposit;
        }
    }
}

int main(void) {
    int i, j, iteration;

    srand((unsigned int)time(NULL));

    printf("===== ACO ELECTRIC VEHICLE ROUTE PLANNING =====\n");

    printf("Enter number of locations (2-%d): ", MAX);

    if (scanf("%d", &n) != 1 || n < 2 || n > MAX) {
        printf("Invalid number of locations.\n");
        return 1;
    }

    printf("Enter source and destination node (0 to %d): ", n - 1);

    if (scanf("%d %d", &source, &destination) != 2 ||
        source < 0 || source >= n ||
        destination < 0 || destination >= n ||
        source == destination) {
        printf("Invalid source or destination.\n");
        return 1;
    }

    printf("Enter maximum battery capacity: ");

    if (scanf("%lf", &capacity) != 1 || capacity <= 0.0) {
        printf("Invalid battery capacity.\n");
        return 1;
    }

    printf("Enter initial battery level (0 to %.2f): ", capacity);

    if (scanf("%lf", &initialBattery) != 1 ||
        initialBattery < 0.0 || initialBattery > capacity) {
        printf("Invalid initial battery level.\n");
        return 1;
    }

    printf("\nEnter charging station availability:\n");
    printf("1 = Charging station, 0 = No charging station\n");

    for (i = 0; i < n; i++) {
        printf("Node %d: ", i);

        if (scanf("%d", &isStation[i]) != 1 ||
            (isStation[i] != 0 && isStation[i] != 1)) {
            printf("Invalid station value.\n");
            return 1;
        }
    }

    printf("\nEnter DISTANCE matrix (0 = no direct road):\n");

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (scanf("%lf", &distanceMatrix[i][j]) != 1 ||
                distanceMatrix[i][j] < 0.0) {
                printf("Invalid distance.\n");
                return 1;
            }
        }
    }

    printf("\nEnter ENERGY CONSUMPTION matrix (0 = no direct road):\n");

    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (scanf("%lf", &energyMatrix[i][j]) != 1 ||
                energyMatrix[i][j] < 0.0) {
                printf("Invalid energy value.\n");
                return 1;
            }
        }
    }

    /* Validate matrices and initialize pheromones */
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            if (i == j) {
                if (distanceMatrix[i][j] != 0.0 ||
                    energyMatrix[i][j] != 0.0) {
                    printf("Diagonal values must be 0.\n");
                    return 1;
                }
            }
            else if ((distanceMatrix[i][j] > 0.0) !=
                     (energyMatrix[i][j] > 0.0)) {
                printf("Both matrices must describe the same roads.\n");
                return 1;
            }

            pheromone[i][j] = 1.0;
        }
    }

    /* Main ACO iterations */
    for (iteration = 0; iteration < ITERATIONS; iteration++) {
        int paths[ANTS][MAX];
        int lengths[ANTS] = {0};
        double routeDistances[ANTS] = {0.0};

        for (i = 0; i < ANTS; i++) {
            int path[MAX];
            int length = 0;
            double routeDistance = 0.0;

            if (constructRoute(path, &length, &routeDistance)) {
                lengths[i] = length;
                routeDistances[i] = routeDistance;

                for (j = 0; j < length; j++)
                    paths[i][j] = path[j];

                if (routeDistance < bestDistance) {
                    bestDistance = routeDistance;
                    bestLength = length;

                    for (j = 0; j < length; j++)
                        bestPath[j] = path[j];
                }
            }
        }

        updatePheromones(paths, lengths, routeDistances);

        if ((iteration + 1) % 20 == 0) {
            if (bestLength)
                printf("Iteration %3d | Best feasible distance = %.2f\n",
                       iteration + 1, bestDistance);
            else
                printf("Iteration %3d | No feasible route found yet.\n",
                       iteration + 1);
        }
    }

    if (!bestLength) {
        printf("\nNo battery-feasible route found by ACO.\n");
        return 0;
    }

    /* Display optimized route */
    printf("\n========== OPTIMIZED EV ROUTE ==========\n");

    printf("Route: ");

    for (i = 0; i < bestLength; i++) {
        printf("%d", bestPath[i]);

        if (isStation[bestPath[i]])
            printf("[CHARGE]");

        if (i < bestLength - 1)
            printf(" -> ");
    }

    printf("\nTotal travelling distance: %.2f units\n",
           bestDistance);

    /* Display battery consumption */
    {
        double battery = initialBattery;

        printf("\nBattery details:\n");

        if (isStation[bestPath[0]])
            battery = capacity;

        printf("Start at node %d: battery = %.2f\n",
               bestPath[0], battery);

        for (i = 1; i < bestLength; i++) {
            int from = bestPath[i - 1];
            int to = bestPath[i];

            battery -= energyMatrix[from][to];

            printf("Travel %d -> %d: consume %.2f, remaining %.2f\n",
                   from, to, energyMatrix[from][to], battery);

            if (isStation[to] && to != destination) {
                battery = capacity;

                printf("  Charging at node %d: battery restored to %.2f\n",
                       to, battery);
            }
        }
    }

    /* Display selected charging stations */
    printf("\nSelected charging stations: ");

    {
        int found = 0;

        for (i = 0; i < bestLength; i++) {
            int node = bestPath[i];

            if (isStation[node] &&
                node != source && node != destination) {
                printf("%d ", node);
                found = 1;
            }
        }

        if (!found)
            printf("None");
    }

    printf("\n========================================\n");

    return 0;
}
