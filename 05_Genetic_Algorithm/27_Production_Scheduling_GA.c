
/*
A manufacturing company produces five different products using three machines.
Each product requires a specific sequence of operations, and each machine has
limited availability.
Develop a Genetic Algorithm to minimize the total production time (makespan).

Requirements:
    • Represent production schedules as chromosomes.
    • Define fitness using total completion time.
    • Consider machine availability and operation dependencies.
    • Apply suitable crossover and mutation operators.
    • Generate the optimized production schedule.

Expected output: Production schedule with minimum makespan.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PRODUCTS 5
#define MACHINES 3
#define OPERATIONS 15
#define POP 101
#define GEN 500
#define MUTATION_RATE 0.10

int processing[PRODUCTS][MACHINES];

typedef struct {
    int chromosome[OPERATIONS];
    int makespan;
    int start[PRODUCTS][MACHINES];
    int finish[PRODUCTS][MACHINES];
} Individual;

void evaluate(Individual *p) {
    int machineTime[MACHINES] = {0};
    int productTime[PRODUCTS] = {0};
    int count[PRODUCTS] = {0};
    int i, product, machine;
    int start, finish;
    int maxTime = 0;

    for (i = 0; i < OPERATIONS; i++) {
        product = p->chromosome[i] / MACHINES;
        machine = count[product];

        if (machine >= MACHINES) {
            p->makespan = 999999;
            return;
        }

        start = machineTime[machine];

        if (productTime[product] > start) {
            start = productTime[product];
        }

        finish = start + processing[product][machine];

        p->start[product][machine] = start;
        p->finish[product][machine] = finish;

        machineTime[machine] = finish;
        productTime[product] = finish;

        count[product]++;
    }

    for (i = 0; i < PRODUCTS; i++) {
        if (count[i] != MACHINES) {
            p->makespan = 999999;
            return;
        }

        if (productTime[i] > maxTime) {
            maxTime = productTime[i];
        }
    }

    p->makespan = maxTime;
}

void initialize(Individual population[]) {
    int i, j, k, temp;

    for (i = 0; i < POP; i++) {
        for (j = 0; j < OPERATIONS; j++) {
            population[i].chromosome[j] = j;
        }

        for (j = OPERATIONS - 1; j > 0; j--) {
            k = rand() % (j + 1);

            temp = population[i].chromosome[j];
            population[i].chromosome[j] = population[i].chromosome[k];
            population[i].chromosome[k] = temp;
        }

        evaluate(&population[i]);
    }
}

int selectParent(Individual population[]) {
    int i, best, candidate;

    best = rand() % POP;

    for (i = 1; i < 3; i++) {
        candidate = rand() % POP;

        if (population[candidate].makespan <
            population[best].makespan) {
            best = candidate;
        }
    }

    return best;
}

void crossover(int p1[], int p2[], int c1[], int c2[]) {
    int start, end, i, pos;
    int used1[OPERATIONS] = {0};
    int used2[OPERATIONS] = {0};

    start = rand() % OPERATIONS;
    end = rand() % OPERATIONS;

    if (start > end) {
        int temp = start;
        start = end;
        end = temp;
    }

    for (i = 0; i < OPERATIONS; i++) {
        c1[i] = -1;
        c2[i] = -1;
    }

    for (i = start; i <= end; i++) {
        c1[i] = p1[i];
        c2[i] = p2[i];

        used1[p1[i]] = 1;
        used2[p2[i]] = 1;
    }

    pos = (end + 1) % OPERATIONS;

    for (i = 0; i < OPERATIONS; i++) {
        int gene = p2[(end + 1 + i) % OPERATIONS];

        if (!used1[gene]) {
            c1[pos] = gene;
            used1[gene] = 1;
            pos = (pos + 1) % OPERATIONS;
        }
    }

    pos = (end + 1) % OPERATIONS;

    for (i = 0; i < OPERATIONS; i++) {
        int gene = p1[(end + 1 + i) % OPERATIONS];

        if (!used2[gene]) {
            c2[pos] = gene;
            used2[gene] = 1;
            pos = (pos + 1) % OPERATIONS;
        }
    }
}

void mutation(Individual *p, int force) {
    int a, b, temp;

    if (force || (double)rand() / RAND_MAX < MUTATION_RATE) {
        a = rand() % OPERATIONS;
        b = rand() % OPERATIONS;

        while (a == b) {
            b = rand() % OPERATIONS;
        }

        temp = p->chromosome[a];
        p->chromosome[a] = p->chromosome[b];
        p->chromosome[b] = temp;
    }
}

void displayChromosome(int chromosome[]) {
    int i;

    for (i = 0; i < OPERATIONS; i++) {
        printf("P%d-M%d ",
               chromosome[i] / MACHINES + 1,
               chromosome[i] % MACHINES + 1);
    }

    printf("\n");
}

void displaySchedule(Individual best) {
    int p, m;

    printf("\nPRODUCT\tMACHINE\tSTART\tFINISH\n");

    for (p = 0; p < PRODUCTS; p++) {
        for (m = 0; m < MACHINES; m++) {
            printf("P%d\tM%d\t%d\t%d\n",
                   p + 1,
                   m + 1,
                   best.start[p][m],
                   best.finish[p][m]);
        }
    }
}

int main() {
    Individual population[POP], newPopulation[POP];
    Individual best;
    int i, j, generation;
    int p1, p2;

    srand((unsigned int)time(NULL));

    printf("PRODUCTION SCHEDULING USING GENETIC ALGORITHM\n");

    printf("\nEnter processing time for each product on each machine:\n");

    for (i = 0; i < PRODUCTS; i++) {
        printf("\nProduct P%d:\n", i + 1);

        for (j = 0; j < MACHINES; j++) {
            printf("Machine M%d processing time: ", j + 1);
            scanf("%d", &processing[i][j]);

            if (processing[i][j] <= 0) {
                printf("Processing time must be positive.\n");
                return 1;
            }
        }
    }

    initialize(population);

    best = population[0];

    for (i = 1; i < POP; i++) {
        if (population[i].makespan < best.makespan) {
            best = population[i];
        }
    }

    printf("\n========== INITIAL POPULATION ==========\n");

    for (i = 0; i < 5; i++) {
        printf("\nChromosome %d: ", i + 1);
        displayChromosome(population[i].chromosome);
        printf("Makespan: %d\n", population[i].makespan);
    }

    for (generation = 0; generation < GEN; generation++) {
        int elite = 0;

        for (i = 1; i < POP; i++) {
            if (population[i].makespan <
                population[elite].makespan) {
                elite = i;
            }
        }

        newPopulation[0] = population[elite];

        for (i = 1; i + 1 < POP; i += 2) {
            int child1[OPERATIONS], child2[OPERATIONS];

            p1 = selectParent(population);
            p2 = selectParent(population);

            if (generation == 0 && i == 1) {
                printf("\n========== SELECTION ==========\n");

                printf("Parent 1: ");
                displayChromosome(population[p1].chromosome);

                printf("Parent 2: ");
                displayChromosome(population[p2].chromosome);
            }

            crossover(
                population[p1].chromosome,
                population[p2].chromosome,
                child1,
                child2
            );

            for (j = 0; j < OPERATIONS; j++) {
                newPopulation[i].chromosome[j] = child1[j];
                newPopulation[i + 1].chromosome[j] = child2[j];
            }

            if (generation == 0 && i == 1) {
                printf("\n========== CROSSOVER ==========\n");

                printf("Child 1: ");
                displayChromosome(child1);

                printf("Child 2: ");
                displayChromosome(child2);

                printf("\n========== MUTATION ==========\n");

                printf("Before Mutation: ");
                displayChromosome(newPopulation[i].chromosome);
            }

            mutation(&newPopulation[i], generation == 0 && i == 1);
            mutation(&newPopulation[i + 1], 0);

            evaluate(&newPopulation[i]);
            evaluate(&newPopulation[i + 1]);

            if (generation == 0 && i == 1) {
                printf("After Mutation: ");
                displayChromosome(newPopulation[i].chromosome);
            }

            if (newPopulation[i].makespan < best.makespan) {
                best = newPopulation[i];
            }

            if (newPopulation[i + 1].makespan < best.makespan) {
                best = newPopulation[i + 1];
            }
        }

        newPopulation[POP - 1] = population[elite];

        for (i = 0; i < POP; i++) {
            population[i] = newPopulation[i];
        }

        if ((generation + 1) % 50 == 0) {
            printf("\nGeneration %d - Best Makespan: %d\n",
                   generation + 1, best.makespan);
        }
    }

    printf("\n========== OPTIMIZED PRODUCTION SCHEDULE ==========\n");

    displaySchedule(best);

    printf("\nMinimum Makespan: %d\n", best.makespan);

    return 0;
}
