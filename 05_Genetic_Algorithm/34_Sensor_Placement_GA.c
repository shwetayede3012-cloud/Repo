
/*
A wireless sensor network must cover a geographical area using a limited number of
sensor nodes. Each sensor has a specified communication and sensing range.
Develop a Genetic Algorithm to identify suitable sensor positions that maximize
coverage while minimizing the number of sensors.

Requirements:
    • Represent sensor positions as chromosomes.
    • Define fitness using coverage percentage and number of sensors.
    • Avoid unnecessary overlap between sensor coverage regions.
    • Apply selection, crossover and mutation.
    • Display the optimized sensor positions.

Expected output: Optimized sensor placement and coverage percentage.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define AREA 100
#define GRID 20
#define MAX_SENSORS 10
#define POP 60
#define GEN 200
#define RADIUS 20.0

#define MUTATION_RATE 0.20

typedef struct {
    float x[MAX_SENSORS];
    float y[MAX_SENSORS];
    int count;
    float fitness;
    float coverage;
    float overlap;
} Chromosome;

Chromosome population[POP];
Chromosome newPopulation[POP];

float randomValue() {
    return (float)rand() / RAND_MAX;
}

float randomPosition() {
    return randomValue() * AREA;
}

float distance(float x1, float y1, float x2, float y2) {
    return sqrtf((x2 - x1) * (x2 - x1) +
                 (y2 - y1) * (y2 - y1));
}

void calculateCoverage(Chromosome *c) {
    int coveredPoints = 0;
    int overlapPoints = 0;

    for (int i = 0; i < GRID; i++) {
        for (int j = 0; j < GRID; j++) {
            int count = 0;

            float px = (i + 0.5f) * AREA / GRID;
            float py = (j + 0.5f) * AREA / GRID;

            for (int k = 0; k < c->count; k++) {
                if (distance(px, py, c->x[k], c->y[k]) <= RADIUS)
                    count++;
            }

            if (count > 0)
                coveredPoints++;

            if (count > 1)
                overlapPoints++;
        }
    }

    c->coverage = (float)coveredPoints / (GRID * GRID) * 100.0f;
    c->overlap = (float)overlapPoints / (GRID * GRID) * 100.0f;
}

void evaluate(Chromosome *c) {
    calculateCoverage(c);

    float sensorPenalty = (float)c->count / MAX_SENSORS;

    c->fitness = 0.75f * (c->coverage / 100.0f)
               - 0.15f * sensorPenalty
               - 0.10f * (c->overlap / 100.0f);
}

void initializePopulation() {
    for (int i = 0; i < POP; i++) {
        population[i].count = 3 + rand() % 8;

        for (int j = 0; j < MAX_SENSORS; j++) {
            population[i].x[j] = randomPosition();
            population[i].y[j] = randomPosition();
        }

        evaluate(&population[i]);
    }
}

int selection() {
    int best = rand() % POP;

    for (int i = 0; i < 3; i++) {
        int candidate = rand() % POP;

        if (population[candidate].fitness >
            population[best].fitness) {
            best = candidate;
        }
    }

    return best;
}

void crossover(Chromosome p1, Chromosome p2,
               Chromosome *c1, Chromosome *c2) {

    int point = 1 + rand() % (MAX_SENSORS - 1);

    c1->count = p1.count;
    c2->count = p2.count;

    for (int i = 0; i < MAX_SENSORS; i++) {
        if (i < point) {
            c1->x[i] = p1.x[i];
            c1->y[i] = p1.y[i];

            c2->x[i] = p2.x[i];
            c2->y[i] = p2.y[i];
        } else {
            c1->x[i] = p2.x[i];
            c1->y[i] = p2.y[i];

            c2->x[i] = p1.x[i];
            c2->y[i] = p1.y[i];
        }
    }

    evaluate(c1);
    evaluate(c2);
}

void mutation(Chromosome *c) {
    int choice = rand() % 3;

    if (choice == 0 && c->count < MAX_SENSORS) {
        int position = c->count;

        c->x[position] = randomPosition();
        c->y[position] = randomPosition();

        c->count++;
    }
    else if (choice == 1 && c->count > 1) {
        int position = rand() % c->count;

        for (int i = position; i < c->count - 1; i++) {
            c->x[i] = c->x[i + 1];
            c->y[i] = c->y[i + 1];
        }

        c->count--;
    }
    else {
        int position = rand() % c->count;

        c->x[position] = randomPosition();
        c->y[position] = randomPosition();
    }

    evaluate(c);
}

void printChromosome(Chromosome c) {
    printf("Number of Sensors: %d\n", c.count);

    for (int i = 0; i < c.count; i++) {
        printf("Sensor %d: X = %.2f, Y = %.2f\n",
               i + 1, c.x[i], c.y[i]);
    }

    printf("Coverage: %.2f%%\n", c.coverage);
    printf("Overlap: %.2f%%\n", c.overlap);
    printf("Fitness: %.4f\n", c.fitness);
}

int findBest() {
    int best = 0;

    for (int i = 1; i < POP; i++) {
        if (population[i].fitness >
            population[best].fitness) {
            best = i;
        }
    }

    return best;
}

int main() {
    srand((unsigned int)time(NULL));

    printf("GENETIC ALGORITHM - WIRELESS SENSOR PLACEMENT\n");

    printf("\nArea: %d x %d units\n", AREA, AREA);
    printf("Sensor Sensing Range: %.2f units\n", RADIUS);
    printf("Maximum Sensors: %d\n", MAX_SENSORS);
    printf("Population: %d\n", POP);
    printf("Generations: %d\n", GEN);

    initializePopulation();

    printf("\nINITIAL POPULATION - FIRST CHROMOSOME\n");
    printChromosome(population[0]);

    for (int generation = 0; generation < GEN; generation++) {

        int elite = findBest();

        newPopulation[0] = population[elite];

        for (int i = 1; i < POP; i += 2) {

            int p1 = selection();
            int p2 = selection();

            Chromosome child1, child2;

            crossover(population[p1], population[p2],
                      &child1, &child2);

            if (generation == 0 && i == 1) {
                printf("\nGENERATION 1 - GENETIC OPERATIONS\n");

                printf("\nSELECTION\n");

                printf("\nParent 1:\n");
                printChromosome(population[p1]);

                printf("\nParent 2:\n");
                printChromosome(population[p2]);

                printf("\nCROSSOVER\n");

                printf("\nChild 1:\n");
                printChromosome(child1);

                printf("\nChild 2:\n");
                printChromosome(child2);

                Chromosome before = child1;

                mutation(&child1);

                printf("\nMUTATION\n");

                printf("\nBefore Mutation:\n");
                printChromosome(before);

                printf("\nAfter Mutation:\n");
                printChromosome(child1);
            }
            else {
                if (randomValue() < MUTATION_RATE)
                    mutation(&child1);

                if (randomValue() < MUTATION_RATE)
                    mutation(&child2);
            }

            newPopulation[i] = child1;
            newPopulation[i + 1] = child2;
        }

        for (int i = 0; i < POP; i++)
            population[i] = newPopulation[i];

        if ((generation + 1) % 20 == 0) {
            int best = findBest();

            printf("\nGeneration %d | Coverage: %.2f%% | Sensors: %d | Fitness: %.4f\n",
                   generation + 1,
                   population[best].coverage,
                   population[best].count,
                   population[best].fitness);
        }
    }

    int best = findBest();

    printf("\n========== OPTIMIZED SENSOR PLACEMENT ==========\n");
    printChromosome(population[best]);

    printf("\n========== FINAL COVERAGE RESULT ==========\n");

    printf("Geographical Area: %d x %d units\n", AREA, AREA);
    printf("Number of Sensors: %d\n", population[best].count);
    printf("Coverage Percentage: %.2f%%\n",
           population[best].coverage);
    printf("Overlap Percentage: %.2f%%\n",
           population[best].overlap);
    printf("Uncovered Area: %.2f square units\n",
           (100.0f - population[best].coverage) / 100.0f
           * AREA * AREA);

    printf("\nOptimal Sensor Placement Completed.\n");

    return 0;
}
