
/*
A power generation company operates five generators with different generation
capacities and operating costs.
The objective is to determine the generation output of each generator to satisfy a
specified electricity demand while minimizing the total generation cost.
Develop a Genetic Algorithm for economic load dispatch.

Requirements:
    • Represent generator outputs as chromosomes.
    • Define fitness based on total generation cost.
    • Ensure that total generation meets the required demand.
    • Consider generator capacity constraints.
    • Generate the minimum-cost generation schedule.

Expected output: Optimal generator output and total generation cost.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define GENERATORS 5
#define POP 100
#define GEN 500

float minPower[GENERATORS];
float maxPower[GENERATORS];
float a[GENERATORS], b[GENERATORS], c[GENERATORS];

float demand;

float population[POP][GENERATORS];
float newPopulation[POP][GENERATORS];
float fitness[POP];

float calculateCost(float output[]) {
    float totalCost = 0;

    for (int i = 0; i < GENERATORS; i++) {
        totalCost += a[i] * output[i] * output[i]
                   + b[i] * output[i] + c[i];
    }

    return totalCost;
}

float totalGeneration(float output[]) {
    float total = 0;

    for (int i = 0; i < GENERATORS; i++)
        total += output[i];

    return total;
}

void repair(float output[]) {
    for (int i = 0; i < GENERATORS; i++) {
        if (output[i] < minPower[i])
            output[i] = minPower[i];

        if (output[i] > maxPower[i])
            output[i] = maxPower[i];
    }

    for (int k = 0; k < 100; k++) {
        float difference = demand - totalGeneration(output);

        if (fabs(difference) < 0.001)
            break;

        float available = 0;

        for (int i = 0; i < GENERATORS; i++) {
            if (difference > 0)
                available += maxPower[i] - output[i];
            else
                available += output[i] - minPower[i];
        }

        if (available <= 0)
            break;

        for (int i = 0; i < GENERATORS; i++) {
            float capacity;

            if (difference > 0)
                capacity = maxPower[i] - output[i];
            else
                capacity = output[i] - minPower[i];

            if (capacity > 0) {
                float adjustment = fabs(difference) *
                                   capacity / available;

                if (adjustment > capacity)
                    adjustment = capacity;

                if (difference > 0)
                    output[i] += adjustment;
                else
                    output[i] -= adjustment;
            }
        }
    }
}

float evaluate(float output[]) {
    float generated = totalGeneration(output);
    float penalty = fabs(demand - generated) * 100000;

    return 1.0 / (1.0 + calculateCost(output) + penalty);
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

void crossover(float p1[], float p2[],
               float c1[], float c2[]) {
    int point = 1 + rand() % (GENERATORS - 1);

    for (int i = 0; i < GENERATORS; i++) {
        if (i < point) {
            c1[i] = p1[i];
            c2[i] = p2[i];
        } else {
            c1[i] = p2[i];
            c2[i] = p1[i];
        }
    }

    repair(c1);
    repair(c2);
}

void mutation(float output[]) {
    int position = rand() % GENERATORS;

    float change = ((float)rand() / RAND_MAX - 0.5) *
                   (maxPower[position] - minPower[position]) * 0.4;

    output[position] += change;

    repair(output);
}

void printChromosome(float output[]) {
    for (int i = 0; i < GENERATORS; i++)
        printf("%.2f ", output[i]);

    printf("\n");
}

int main() {
    srand(time(NULL));

    printf("GENETIC ALGORITHM - ECONOMIC LOAD DISPATCH\n");

    printf("\nEnter required electricity demand (MW): ");
    scanf("%f", &demand);

    if (demand <= 0) {
        printf("Demand must be greater than zero.\n");
        return 1;
    }

    float totalMin = 0, totalMax = 0;

    printf("\nEnter generator details:\n");
    printf("Minimum MW Maximum MW a b c\n");

    for (int i = 0; i < GENERATORS; i++) {
        printf("\nGenerator %d: ", i + 1);

        scanf("%f %f %f %f %f",
              &minPower[i], &maxPower[i],
              &a[i], &b[i], &c[i]);

        if (minPower[i] < 0 || maxPower[i] < minPower[i] ||
            a[i] < 0 || b[i] < 0 || c[i] < 0) {
            printf("Invalid generator data.\n");
            return 1;
        }

        totalMin += minPower[i];
        totalMax += maxPower[i];
    }

    if (demand < totalMin || demand > totalMax) {
        printf("\nDemand cannot be satisfied with given capacities.\n");
        printf("Possible generation range: %.2f to %.2f MW\n",
               totalMin, totalMax);
        return 1;
    }

    for (int i = 0; i < POP; i++) {
        for (int j = 0; j < GENERATORS; j++) {
            population[i][j] = minPower[j] +
                ((float)rand() / RAND_MAX) *
                (maxPower[j] - minPower[j]);
        }

        repair(population[i]);
        fitness[i] = evaluate(population[i]);
    }

    for (int generation = 0; generation < GEN; generation++) {
        int elite = 0;

        for (int i = 1; i < POP; i++) {
            if (fitness[i] > fitness[elite])
                elite = i;
        }

        for (int j = 0; j < GENERATORS; j++)
            newPopulation[0][j] = population[elite][j];

        for (int i = 1; i + 1 < POP; i += 2) {
            int p1 = selection();
            int p2 = selection();

            float child1[GENERATORS], child2[GENERATORS];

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
                int position = rand() % GENERATORS;
                float oldValue = child1[position];

                mutation(child1);

                if (generation == 0 && i == 1) {
                    printf("\nMUTATION - CHILD 1\n");
                    printf("Generator changed: %d\n", position + 1);
                    printf("Old output: %.2f MW\n", oldValue);
                    printf("New output: %.2f MW\n",
                           child1[position]);

                    printf("After mutation: ");
                    printChromosome(child1);
                }
            }

            if ((float)rand() / RAND_MAX < 0.10)
                mutation(child2);

            newPopulation[i][0] = child1[0];
            newPopulation[i + 1][0] = child2[0];

            for (int j = 1; j < GENERATORS; j++) {
                newPopulation[i][j] = child1[j];
                newPopulation[i + 1][j] = child2[j];
            }
        }

        for (int i = 0; i < POP; i++) {
            for (int j = 0; j < GENERATORS; j++)
                population[i][j] = newPopulation[i][j];

            fitness[i] = evaluate(population[i]);
        }

        if ((generation + 1) % 100 == 0) {
            int best = 0;

            for (int i = 1; i < POP; i++) {
                if (fitness[i] > fitness[best])
                    best = i;
            }

            printf("\nGeneration %d | Cost: %.2f",
                   generation + 1,
                   calculateCost(population[best]));
        }
    }

    int best = 0;

    for (int i = 1; i < POP; i++) {
        if (fitness[i] > fitness[best])
            best = i;
    }

    printf("\n\nOPTIMAL GENERATION SCHEDULE\n");

    for (int i = 0; i < GENERATORS; i++) {
        printf("Generator %d: %.2f MW\n",
               i + 1, population[best][i]);
    }

    printf("\nTotal Generation: %.2f MW\n",
           totalGeneration(population[best]));

    printf("Required Demand: %.2f MW\n", demand);

    printf("Total Generation Cost: %.2f\n",
           calculateCost(population[best]));

    return 0;
}
