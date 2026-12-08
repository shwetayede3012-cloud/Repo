

/*
A logistics company has to deliver packages to 10 different customer locations from a
central warehouse. The delivery vehicle must visit every customer exactly once and
return to the warehouse. The objective is to minimize the total travelling distance.
Develop a Genetic Algorithm to determine the optimal delivery route.

Requirements:
    • Represent each chromosome as a permutation of customer locations.
    • Generate an initial population of random routes.
    • Define fitness based on total travelling distance.
    • Implement selection, crossover and mutation.
    • Use an appropriate permutation-based crossover operator.
    • Display the best route and minimum distance.
    • Plot the improvement in fitness over generations.

Expected output: Optimized delivery route and total distance.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 10
#define POP 101
#define GEN 500
#define MUTATION_RATE 0.10

double x[N + 1], y[N + 1];
double history[GEN + 1];

typedef struct {
    int route[N];
    double distance;
} Individual;

double calculateDistance(int route[]) {
    double total = 0.0;
    int i, from, to;

    from = 0;

    for (i = 0; i < N; i++) {
        to = route[i] + 1;

        total += sqrt(
            pow(x[from] - x[to], 2) +
            pow(y[from] - y[to], 2)
        );

        from = to;
    }

    total += sqrt(
        pow(x[from] - x[0], 2) +
        pow(y[from] - y[0], 2)
    );

    return total;
}

void evaluate(Individual *p) {
    p->distance = calculateDistance(p->route);
}

void displayRoute(int route[]) {
    int i;

    printf("Warehouse");

    for (i = 0; i < N; i++) {
        printf(" -> C%d", route[i] + 1);
    }

    printf(" -> Warehouse\n");
}

void initialize(Individual population[]) {
    int i, j, k, temp;

    for (i = 0; i < POP; i++) {
        for (j = 0; j < N; j++) {
            population[i].route[j] = j;
        }

        for (j = N - 1; j > 0; j--) {
            k = rand() % (j + 1);

            temp = population[i].route[j];
            population[i].route[j] = population[i].route[k];
            population[i].route[k] = temp;
        }

        evaluate(&population[i]);
    }
}

int selectParent(Individual population[]) {
    int i, best, candidate;

    best = rand() % POP;

    for (i = 1; i < 3; i++) {
        candidate = rand() % POP;

        if (population[candidate].distance <
            population[best].distance) {
            best = candidate;
        }
    }

    return best;
}

void crossover(int p1[], int p2[], int c1[], int c2[]) {
    int start, end, i, pos;
    int used1[N] = {0};
    int used2[N] = {0};

    start = rand() % N;
    end = rand() % N;

    if (start > end) {
        int temp = start;
        start = end;
        end = temp;
    }

    for (i = 0; i < N; i++) {
        c1[i] = -1;
        c2[i] = -1;
    }

    for (i = start; i <= end; i++) {
        c1[i] = p1[i];
        c2[i] = p2[i];

        used1[p1[i]] = 1;
        used2[p2[i]] = 1;
    }

    pos = (end + 1) % N;

    for (i = 0; i < N; i++) {
        int gene = p2[(end + 1 + i) % N];

        if (!used1[gene]) {
            c1[pos] = gene;
            used1[gene] = 1;
            pos = (pos + 1) % N;
        }
    }

    pos = (end + 1) % N;

    for (i = 0; i < N; i++) {
        int gene = p1[(end + 1 + i) % N];

        if (!used2[gene]) {
            c2[pos] = gene;
            used2[gene] = 1;
            pos = (pos + 1) % N;
        }
    }
}

void mutation(Individual *p, int force) {
    int a, b, temp;

    if (force || (double)rand() / RAND_MAX < MUTATION_RATE) {
        a = rand() % N;
        b = rand() % N;

        while (a == b) {
            b = rand() % N;
        }

        temp = p->route[a];
        p->route[a] = p->route[b];
        p->route[b] = temp;
    }
}

void displayGraph() {
    int i, j;
    double maxDistance = history[0];

    for (i = 1; i <= GEN; i++) {
        if (history[i] > maxDistance) {
            maxDistance = history[i];
        }
    }

    printf("\n========== FITNESS IMPROVEMENT GRAPH ==========\n");
    printf("Best Distance (shorter bar = better route)\n\n");

    for (i = 0; i <= GEN; i += 25) {
        int bars = 0;

        if (maxDistance > 0) {
            bars = (int)(history[i] / maxDistance * 40);
        }

        printf("Gen %3d | ", i);

        for (j = 0; j < bars; j++) {
            printf("*");
        }

        printf(" %.2f\n", history[i]);
    }
}

int main() {
    Individual population[POP], newPopulation[POP];
    Individual best;
    int i, j, generation;
    int p1, p2;

    srand((unsigned int)time(NULL));

    printf("GENETIC ALGORITHM - DELIVERY ROUTE OPTIMIZATION\n");

    printf("\nEnter Warehouse Coordinates (X Y): ");
    scanf("%lf %lf", &x[0], &y[0]);

    printf("\nEnter Coordinates of 10 Customers:\n");

    for (i = 1; i <= N; i++) {
        printf("Customer C%d (X Y): ", i);
        scanf("%lf %lf", &x[i], &y[i]);
    }

    initialize(population);

    best = population[0];

    for (i = 1; i < POP; i++) {
        if (population[i].distance < best.distance) {
            best = population[i];
        }
    }

    printf("\n========== INITIAL POPULATION ==========\n");

    for (i = 0; i < 5; i++) {
        printf("\nChromosome %d: ", i + 1);
        displayRoute(population[i].route);
        printf("Distance: %.2f\n", population[i].distance);
    }

    history[0] = best.distance;

    for (generation = 0; generation < GEN; generation++) {
        int elite = 0;

        for (i = 1; i < POP; i++) {
            if (population[i].distance <
                population[elite].distance) {
                elite = i;
            }
        }

        newPopulation[0] = population[elite];

        for (i = 1; i < POP; i += 2) {
            int child1[N], child2[N];

            p1 = selectParent(population);
            p2 = selectParent(population);

            if (generation == 0 && i == 1) {
                printf("\n========== SELECTION ==========\n");

                printf("Parent 1: ");
                displayRoute(population[p1].route);

                printf("Parent 2: ");
                displayRoute(population[p2].route);
            }

            crossover(
                population[p1].route,
                population[p2].route,
                child1,
                child2
            );

            for (j = 0; j < N; j++) {
                newPopulation[i].route[j] = child1[j];
                newPopulation[i + 1].route[j] = child2[j];
            }

            if (generation == 0 && i == 1) {
                printf("\n========== CROSSOVER (OX) ==========\n");

                printf("Child 1: ");
                displayRoute(child1);

                printf("Child 2: ");
                displayRoute(child2);

                printf("\n========== MUTATION ==========\n");

                printf("Before Mutation: ");
                displayRoute(newPopulation[i].route);
            }

            mutation(&newPopulation[i], generation == 0 && i == 1);
            mutation(&newPopulation[i + 1], 0);

            evaluate(&newPopulation[i]);
            evaluate(&newPopulation[i + 1]);

            if (generation == 0 && i == 1) {
                printf("After Mutation:  ");
                displayRoute(newPopulation[i].route);
            }

            if (newPopulation[i].distance < best.distance) {
                best = newPopulation[i];
            }

            if (newPopulation[i + 1].distance < best.distance) {
                best = newPopulation[i + 1];
            }
        }

        for (i = 0; i < POP; i++) {
            population[i] = newPopulation[i];
        }

        history[generation + 1] = best.distance;

        if ((generation + 1) % 50 == 0) {
            printf("\nGeneration %d - Best Distance: %.2f\n",
                   generation + 1, best.distance);
        }
    }

    printf("\n========== OPTIMIZED DELIVERY ROUTE ==========\n");

    displayRoute(best.route);

    printf("\nMinimum Total Distance: %.2f\n", best.distance);

    displayGraph();

    return 0;
}
