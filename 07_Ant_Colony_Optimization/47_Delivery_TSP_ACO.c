
/*
A logistics company has a central warehouse and 10 customer locations where
packages must be delivered. A delivery vehicle must visit every customer exactly once
and return to the warehouse. Each route between two locations has a different
distance.
Develop an ACO-based optimization system to identify the shortest delivery route.

Requirements:
    • Represent the warehouse and customer locations as graph nodes.
    • Define distances between locations using a distance matrix.
    • Initialize pheromone values on all possible routes.
    • Calculate transition probabilities using pheromone intensity and heuristic
        information.
    • Implement ant tour construction.
    • Apply pheromone evaporation and pheromone deposition.
    • Identify the shortest delivery route.
    • Plot the improvement in route distance over iterations.

Expected output: Optimal delivery route and minimum total distance.
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 11
#define ANTS 30
#define ITERATIONS 100

#define ALPHA 1.0
#define BETA 5.0
#define RHO 0.5
#define Q 100.0

typedef struct {
    int tour[N + 1];
    int visited[N];
    double length;
} Ant;

double distanceMatrix[N][N];
double pheromone[N][N];
double bestHistory[ITERATIONS];

double random01() {
    return (double)rand() / ((double)RAND_MAX + 1.0);
}

int validateMatrix() {
    for (int i = 0; i < N; i++) {
        if (distanceMatrix[i][i] != 0)
            return 0;

        for (int j = 0; j < N; j++) {
            if (i != j && distanceMatrix[i][j] <= 0)
                return 0;

            if (fabs(distanceMatrix[i][j] -
                     distanceMatrix[j][i]) > 0.000001)
                return 0;
        }
    }
    return 1;
}

void constructTour(Ant *ant) {
    for (int i = 0; i < N; i++)
        ant->visited[i] = 0;

    ant->tour[0] = 0;
    ant->visited[0] = 1;
    ant->length = 0;

    int current = 0;

    for (int step = 1; step < N; step++) {
        double probability[N] = {0};
        double total = 0;

        for (int city = 0; city < N; city++) {
            if (!ant->visited[city]) {
                double eta = 1.0 / distanceMatrix[current][city];

                probability[city] =
                    pow(pheromone[current][city], ALPHA) *
                    pow(eta, BETA);

                total += probability[city];
            }
        }

        int next = -1;

        if (total <= 0 || !isfinite(total)) {
            int choices[N], count = 0;

            for (int city = 0; city < N; city++)
                if (!ant->visited[city])
                    choices[count++] = city;

            next = choices[rand() % count];
        } else {
            double pick = random01() * total;
            double cumulative = 0;

            for (int city = 0; city < N; city++) {
                if (!ant->visited[city]) {
                    cumulative += probability[city];

                    if (pick <= cumulative) {
                        next = city;
                        break;
                    }
                }
            }

            if (next == -1) {
                for (int city = N - 1; city >= 0; city--) {
                    if (!ant->visited[city]) {
                        next = city;
                        break;
                    }
                }
            }
        }

        ant->tour[step] = next;
        ant->visited[next] = 1;

        ant->length += distanceMatrix[current][next];
        current = next;
    }

    ant->tour[N] = 0;
    ant->length += distanceMatrix[current][0];
}

void updatePheromones(Ant ants[ANTS]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            pheromone[i][j] *= (1.0 - RHO);

            if (pheromone[i][j] < 1e-10)
                pheromone[i][j] = 1e-10;
        }
    }

    for (int k = 0; k < ANTS; k++) {
        double deposit = Q / ants[k].length;

        for (int step = 0; step < N; step++) {
            int from = ants[k].tour[step];
            int to = ants[k].tour[step + 1];

            pheromone[from][to] += deposit;
            pheromone[to][from] += deposit;
        }
    }
}

int main() {
    Ant ants[ANTS];

    int bestTour[N + 1];
    double bestDistance = 1e9;

    srand((unsigned int)time(NULL));

    printf("===== ACO DELIVERY ROUTE OPTIMIZATION =====\n");

    printf("\nEnter the 11 x 11 distance matrix.\n");
    printf("Location 0 = Warehouse\n");
    printf("Locations 1 to 10 = Customers\n");
    printf("Enter 0 on diagonal and positive distances elsewhere.\n");
    printf("Use a symmetric distance matrix.\n\n");

    for (int i = 0; i < N; i++) {
        printf("Enter distances from location %d: ", i);

        for (int j = 0; j < N; j++) {
            if (scanf("%lf", &distanceMatrix[i][j]) != 1) {
                printf("Invalid input.\n");
                return 1;
            }
        }
    }

    if (!validateMatrix()) {
        printf("Invalid matrix! Check diagonal, distances and symmetry.\n");
        return 1;
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            pheromone[i][j] = (i == j) ? 0 : 1.0;
        }
    }

    for (int iteration = 0; iteration < ITERATIONS; iteration++) {

        for (int k = 0; k < ANTS; k++) {
            constructTour(&ants[k]);

            if (ants[k].length < bestDistance) {
                bestDistance = ants[k].length;

                for (int j = 0; j <= N; j++)
                    bestTour[j] = ants[k].tour[j];
            }
        }

        updatePheromones(ants);

        bestHistory[iteration] = bestDistance;
    }

    printf("\n========== OPTIMIZED DELIVERY ROUTE ==========\n");

    printf("\nBest Route:\n");

    for (int i = 0; i <= N; i++) {
        if (bestTour[i] == 0)
            printf("Warehouse");
        else
            printf("Customer%d", bestTour[i]);

        if (i < N)
            printf(" -> ");
    }

    printf("\n\nMinimum Total Distance: %.2f\n",
           bestDistance);

    printf("\n===== ROUTE IMPROVEMENT GRAPH =====\n");

    double maxDistance = bestHistory[0];
    double minDistance = bestHistory[ITERATIONS - 1];

    for (int i = 0; i < ITERATIONS; i++) {
        if (bestHistory[i] > maxDistance)
            maxDistance = bestHistory[i];

        if (bestHistory[i] < minDistance)
            minDistance = bestHistory[i];
    }

    for (int i = 0; i < ITERATIONS; i += 5) {
        int bars = 0;

        if (maxDistance > minDistance + 1e-9) {
            bars = (int)(40.0 *
                (maxDistance - bestHistory[i]) /
                (maxDistance - minDistance));
        } else {
            bars = 40;
        }

        printf("Iteration %3d | ", i + 1);

        for (int j = 0; j < bars; j++)
            printf("#");

        printf(" %.2f\n", bestHistory[i]);
    }

    printf("\n===============================================\n");

    return 0;
}
