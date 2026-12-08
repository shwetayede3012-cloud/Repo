
/*
A tourist wants to visit eight tourist attractions in a city, starting and ending at the hotel.
The distances between tourist locations are different.
Develop an ACO-based tourist route recommendation system to minimize the total
travelling distance.

Requirements:
    • Represent tourist locations as graph nodes.
    • Define a distance matrix.
    • Implement pheromone-based route selection.
    • Apply pheromone evaporation and deposition.
    • Find the shortest visiting sequence.
    • Display the optimized tourist itinerary.

Expected output: Shortest tourist route and total distance.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 9
#define ANTS 40
#define ITERATIONS 200
#define ALPHA 1.0
#define BETA 5.0
#define RHO 0.5
#define Q 100.0

double distance[N][N];
double pheromone[N][N];

int bestRoute[N + 1];
double bestDistance = 1e100;

const char *places[N] = {
    "Hotel",
    "Attraction 1",
    "Attraction 2",
    "Attraction 3",
    "Attraction 4",
    "Attraction 5",
    "Attraction 6",
    "Attraction 7",
    "Attraction 8"
};

double randomValue(void) {
    return (double)rand() / ((double)RAND_MAX + 1.0);
}

void initializePheromone(void) {
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            pheromone[i][j] =
                (i == j) ? 0.0 : 1.0;
        }
    }
}

void constructTour(int route[], double *totalDistance) {
    int visited[N] = {0};
    int current = 0;
    int step, j;

    route[0] = 0;
    visited[0] = 1;
    *totalDistance = 0.0;

    for (step = 1; step < N; step++) {
        double probability[N] = {0.0};
        double total = 0.0;
        double pick, cumulative = 0.0;
        int next = -1;

        for (j = 0; j < N; j++) {
            if (!visited[j]) {
                double tau = pheromone[current][j];
                double eta = 1.0 / distance[current][j];

                probability[j] =
                    pow(tau, ALPHA) * pow(eta, BETA);

                total += probability[j];
            }
        }

        if (total <= 0.0 || !isfinite(total)) {
            int choices[N], count = 0;

            for (j = 0; j < N; j++) {
                if (!visited[j])
                    choices[count++] = j;
            }

            next = choices[rand() % count];
        } else {
            pick = randomValue() * total;

            for (j = 0; j < N; j++) {
                if (!visited[j]) {
                    cumulative += probability[j];

                    if (pick <= cumulative) {
                        next = j;
                        break;
                    }
                }
            }

            if (next == -1) {
                for (j = N - 1; j >= 0; j--) {
                    if (!visited[j]) {
                        next = j;
                        break;
                    }
                }
            }
        }

        route[step] = next;
        visited[next] = 1;

        *totalDistance += distance[current][next];
        current = next;
    }

    route[N] = 0;
    *totalDistance += distance[current][0];
}

void updatePheromone(int routes[ANTS][N + 1],
                     double routeDistances[ANTS]) {
    int i, j, k;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (i != j) {
                pheromone[i][j] *= (1.0 - RHO);

                if (pheromone[i][j] < 0.000001)
                    pheromone[i][j] = 0.000001;
            }
        }
    }

    for (k = 0; k < ANTS; k++) {
        double deposit = Q / routeDistances[k];

        for (i = 0; i < N; i++) {
            int from = routes[k][i];
            int to = routes[k][i + 1];

            pheromone[from][to] += deposit;
            pheromone[to][from] += deposit;
        }
    }
}

void displayRoute(int route[]) {
    int i;

    for (i = 0; i <= N; i++) {
        printf("%s", places[route[i]]);

        if (i < N)
            printf(" -> ");
    }

    printf("\n");
}

int main(void) {
    int i, j, iteration;

    srand((unsigned int)time(NULL));

    printf("===== ACO TOURIST ROUTE OPTIMIZATION =====\n");

    printf("\nHotel = Node 0");
    printf("\nAttractions = Nodes 1 to 8\n");

    printf("\nEnter the 9 x 9 distance matrix:\n");
    printf("Enter 0 on diagonal and positive distances elsewhere.\n");
    printf("For two-way routes, enter a symmetric matrix.\n\n");

    for (i = 0; i < N; i++) {
        printf("Enter distances from Node %d: ", i);

        for (j = 0; j < N; j++) {
            if (scanf("%lf", &distance[i][j]) != 1 ||
                distance[i][j] < 0) {
                printf("Invalid distance.\n");
                return 1;
            }
        }
    }

    for (i = 0; i < N; i++) {
        if (distance[i][i] != 0) {
            printf("Diagonal values must be zero.\n");
            return 1;
        }

        for (j = i + 1; j < N; j++) {
            if (fabs(distance[i][j] - distance[j][i]) > 1e-9) {
                printf("Enter a symmetric matrix for two-way routes.\n");
                return 1;
            }

            if (distance[i][j] <= 0) {
                printf("Distances between different locations must be positive.\n");
                return 1;
            }
        }
    }

    initializePheromone();

    for (iteration = 0; iteration < ITERATIONS; iteration++) {
        int routes[ANTS][N + 1];
        double routeDistances[ANTS];

        for (i = 0; i < ANTS; i++) {
            constructTour(routes[i], &routeDistances[i]);

            if (routeDistances[i] < bestDistance) {
                bestDistance = routeDistances[i];

                for (j = 0; j <= N; j++)
                    bestRoute[j] = routes[i][j];
            }
        }

        updatePheromone(routes, routeDistances);

        if ((iteration + 1) % 20 == 0) {
            printf("Iteration %3d | Best Distance = %.2f\n",
                   iteration + 1, bestDistance);
        }
    }

    printf("\n========== OPTIMIZED TOURIST ITINERARY ==========\n");

    printf("\nShortest Tourist Route:\n");
    displayRoute(bestRoute);

    printf("\nTotal Travelling Distance: %.2f\n", bestDistance);

    printf("\nAll 8 attractions visited exactly once.\n");
    printf("Tour starts and ends at the hotel.\n");

    printf("\n=================================================\n");

    return 0;
}
