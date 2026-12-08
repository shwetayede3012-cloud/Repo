
/*
A city has four interconnected traffic signals. Each signal controls traffic movement in
different directions, and each direction experiences different traffic volumes.
Develop a Genetic Algorithm to optimize the green signal duration to minimize the
average waiting time of vehicles.

Requirements:
    • Represent signal durations as chromosomes.
    • Define fitness based on average vehicle waiting time.
    • Set minimum and maximum green signal duration constraints.
    • Apply crossover and mutation.
    • Compare optimized and initial signal timings.

Expected output: Optimized traffic signal timings and reduced waiting time.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIGNALS 4
#define POP 100
#define GEN 300
#define MIN_GREEN 10
#define MAX_GREEN 60

int traffic[SIGNALS];
int population[POP][SIGNALS];
int newPopulation[POP][SIGNALS];

float fitness[POP];

float waitingTime(int green[]) {
    float totalWaiting = 0;
    int totalVehicles = 0;

    for (int i = 0; i < SIGNALS; i++) {
        int cycle = 4 * green[i];
        float redTime = cycle - green[i];

        float wait = redTime / 2.0;

        totalWaiting += wait * traffic[i];
        totalVehicles += traffic[i];
    }

    return totalWaiting / totalVehicles;
}

float calculateFitness(int green[]) {
    return 1.0 / (1.0 + waitingTime(green));
}

int randomGreen() {
    return MIN_GREEN + rand() % (MAX_GREEN - MIN_GREEN + 1);
}

void evaluatePopulation() {
    for (int i = 0; i < POP; i++)
        fitness[i] = calculateFitness(population[i]);
}

int selection() {
    int best = rand() % POP;

    for (int i = 0; i < 3; i++) {
        int candidate = rand() % POP;

        if (fitness[candidate] > fitness[best])
            best = candidate;
    }

    return best;
}

void crossover(int p1[], int p2[], int c1[], int c2[]) {
    int point = 1 + rand() % (SIGNALS - 1);

    for (int i = 0; i < SIGNALS; i++) {
        if (i < point) {
            c1[i] = p1[i];
            c2[i] = p2[i];
        } else {
            c1[i] = p2[i];
            c2[i] = p1[i];
        }
    }
}

void mutation(int chromosome[]) {
    int position = rand() % SIGNALS;
    chromosome[position] = randomGreen();
}

void printChromosome(int chromosome[]) {
    for (int i = 0; i < SIGNALS; i++)
        printf("%d ", chromosome[i]);

    printf("\n");
}

int main() {
    srand(time(NULL));

    printf("TRAFFIC SIGNAL OPTIMIZATION USING GENETIC ALGORITHM\n");

    printf("\nEnter traffic volume for 4 signals:\n");

    for (int i = 0; i < SIGNALS; i++) {
        printf("Signal %d vehicles: ", i + 1);
        scanf("%d", &traffic[i]);

        if (traffic[i] <= 0) {
            printf("Traffic volume must be greater than zero.\n");
            return 1;
        }
    }

    int initial[SIGNALS];

    for (int i = 0; i < SIGNALS; i++)
        initial[i] = 30;

    printf("\nINITIAL SIGNAL TIMINGS\n");

    for (int i = 0; i < SIGNALS; i++)
        printf("Signal %d: %d seconds\n", i + 1, initial[i]);

    float initialWait = waitingTime(initial);

    printf("Initial Average Waiting Time: %.2f seconds\n",
           initialWait);

    for (int i = 0; i < POP; i++) {
        for (int j = 0; j < SIGNALS; j++)
            population[i][j] = randomGreen();
    }

    evaluatePopulation();

    for (int generation = 0; generation < GEN; generation++) {
        int elite = 0;

        for (int i = 1; i < POP; i++) {
            if (fitness[i] > fitness[elite])
                elite = i;
        }

        for (int j = 0; j < SIGNALS; j++)
            newPopulation[0][j] = population[elite][j];

        for (int i = 1; i + 1 < POP; i += 2) {
            int p1 = selection();
            int p2 = selection();

            int child1[SIGNALS], child2[SIGNALS];

            crossover(population[p1], population[p2],
                      child1, child2);

            if (generation == 0 && i == 1) {
                printf("\nGENERATION 1 - GENETIC OPERATIONS\n");

                printf("\nSELECTION\n");
                printf("Parent 1: ");
                printChromosome(population[p1]);

                printf("Parent 2: ");
                printChromosome(population[p2]);

                printf("\nCROSSOVER\n");
                printf("Child 1: ");
                printChromosome(child1);

                printf("Child 2: ");
                printChromosome(child2);
            }

            if ((float)rand() / RAND_MAX < 0.10) {
                int position = rand() % SIGNALS;
                int oldValue = child1[position];

                mutation(child1);

                if (generation == 0 && i == 1) {
                    printf("\nMUTATION\n");
                    printf("Signal changed: %d\n", position + 1);
                    printf("Old duration: %d\n", oldValue);
                    printf("New duration: %d\n",
                           child1[position]);

                    printf("After mutation: ");
                    printChromosome(child1);
                }
            }

            if ((float)rand() / RAND_MAX < 0.10)
                mutation(child2);

            for (int j = 0; j < SIGNALS; j++) {
                newPopulation[i][j] = child1[j];
                newPopulation[i + 1][j] = child2[j];
            }
        }

        for (int i = 0; i < POP; i++) {
            for (int j = 0; j < SIGNALS; j++)
                population[i][j] = newPopulation[i][j];
        }

        evaluatePopulation();

        if ((generation + 1) % 50 == 0) {
            int best = 0;

            for (int i = 1; i < POP; i++) {
                if (fitness[i] > fitness[best])
                    best = i;
            }

            printf("\nGeneration %d | Average Waiting Time: %.2f seconds",
                   generation + 1,
                   waitingTime(population[best]));
        }
    }

    int best = 0;

    for (int i = 1; i < POP; i++) {
        if (fitness[i] > fitness[best])
            best = i;
    }

    printf("\n\nOPTIMIZED TRAFFIC SIGNAL TIMINGS\n");

    for (int i = 0; i < SIGNALS; i++) {
        printf("Signal %d: %d seconds\n",
               i + 1, population[best][i]);
    }

    float optimizedWait = waitingTime(population[best]);

    printf("\nCOMPARISON\n");
    printf("Initial Average Waiting Time: %.2f seconds\n",
           initialWait);

    printf("Optimized Average Waiting Time: %.2f seconds\n",
           optimizedWait);

    printf("Waiting Time Reduction: %.2f seconds\n",
           initialWait - optimizedWait);

    return 0;
}
