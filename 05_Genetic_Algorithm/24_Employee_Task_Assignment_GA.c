
/*
An IT company has 8 employees and 8 software development tasks. Each employee
has a different skill level, and each task has a specific skill requirement. The company
wants to assign one task to each employee such that the overall productivity is
maximized.
Develop a Genetic Algorithm to find the optimal employee-task assignment.

Requirements:
    • Represent each chromosome as an employee-task assignment.
    • Define a fitness function based on employee-task compatibility.
    • Apply selection, crossover and mutation.
    • Ensure that every task is assigned to exactly one employee.
    • Identify the assignment with maximum productivity.

Expected output: Optimal employee-task allocation and total productivity score.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 8
#define POP 101
#define GEN 500
#define MUTATION_RATE 0.10

int compatibility[N][N];

typedef struct {
    int chromosome[N];
    int fitness;
} Individual;

void calculateFitness(Individual *p) {
    int i;
    p->fitness = 0;

    for (i = 0; i < N; i++) {
        p->fitness += compatibility[i][p->chromosome[i]];
    }
}

void initialize(Individual population[]) {
    int i, j, k, temp;

    for (i = 0; i < POP; i++) {
        for (j = 0; j < N; j++) {
            population[i].chromosome[j] = j;
        }

        for (j = N - 1; j > 0; j--) {
            k = rand() % (j + 1);

            temp = population[i].chromosome[j];
            population[i].chromosome[j] = population[i].chromosome[k];
            population[i].chromosome[k] = temp;
        }

        calculateFitness(&population[i]);
    }
}

int selectParent(Individual population[]) {
    int i, best, candidate;

    best = rand() % POP;

    for (i = 1; i < 3; i++) {
        candidate = rand() % POP;

        if (population[candidate].fitness > population[best].fitness) {
            best = candidate;
        }
    }

    return best;
}

void crossover(int p1[], int p2[], int c1[], int c2[]) {
    int start, end, i, pos, used[N];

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
    }

    for (i = 0; i < N; i++) {
        used[i] = 0;
    }

    for (i = start; i <= end; i++) {
        used[c1[i]] = 1;
    }

    pos = (end + 1) % N;

    for (i = 0; i < N; i++) {
        int gene = p2[(end + 1 + i) % N];

        if (!used[gene]) {
            c1[pos] = gene;
            used[gene] = 1;
            pos = (pos + 1) % N;
        }
    }

    for (i = 0; i < N; i++) {
        used[i] = 0;
    }

    for (i = start; i <= end; i++) {
        used[c2[i]] = 1;
    }

    pos = (end + 1) % N;

    for (i = 0; i < N; i++) {
        int gene = p1[(end + 1 + i) % N];

        if (!used[gene]) {
            c2[pos] = gene;
            used[gene] = 1;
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

        temp = p->chromosome[a];
        p->chromosome[a] = p->chromosome[b];
        p->chromosome[b] = temp;
    }
}

void displayChromosome(int chromosome[]) {
    int i;

    for (i = 0; i < N; i++) {
        printf("%d ", chromosome[i] + 1);
    }

    printf("\n");
}

int main() {
    Individual population[POP], newPopulation[POP];
    Individual best;
    int i, j, generation;
    int p1, p2;

    srand(time(NULL));

    printf("EMPLOYEE TASK ASSIGNMENT USING GENETIC ALGORITHM\n");

    printf("\nEnter Compatibility Matrix (8 x 8):\n");

    for (i = 0; i < N; i++) {
        printf("Employee %d: ", i + 1);

        for (j = 0; j < N; j++) {
            scanf("%d", &compatibility[i][j]);
        }
    }

    initialize(population);

    best = population[0];

    for (i = 1; i < POP; i++) {
        if (population[i].fitness > best.fitness) {
            best = population[i];
        }
    }

    printf("\nInitial Population:\n");

    for (i = 0; i < 5; i++) {
        printf("Chromosome %d: ", i + 1);
        displayChromosome(population[i].chromosome);
        printf("Fitness: %d\n", population[i].fitness);
    }

    for (generation = 0; generation < GEN; generation++) {
        int elite = 0;

        for (i = 1; i < POP; i++) {
            if (population[i].fitness > population[elite].fitness) {
                elite = i;
            }
        }

        newPopulation[0] = population[elite];

        for (i = 1; i < POP; i += 2) {
            p1 = selectParent(population);
            p2 = selectParent(population);

            if (generation == 0 && i == 1) {
                printf("\n========== SELECTION ==========\n");

                printf("Parent 1: ");
                displayChromosome(population[p1].chromosome);

                printf("Parent 2: ");
                displayChromosome(population[p2].chromosome);
            }

            int child1[N], child2[N];

            crossover(
                population[p1].chromosome,
                population[p2].chromosome,
                child1,
                child2
            );

            for (j = 0; j < N; j++) {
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

            if (generation == 0 && i == 1) {
                printf("After Mutation:  ");
                displayChromosome(newPopulation[i].chromosome);
            }

            calculateFitness(&newPopulation[i]);
            calculateFitness(&newPopulation[i + 1]);

            if (i + 1 < POP) {
                if (newPopulation[i + 1].fitness > best.fitness) {
                    best = newPopulation[i + 1];
                }
            }

            if (newPopulation[i].fitness > best.fitness) {
                best = newPopulation[i];
            }
        }

        for (i = 0; i < POP; i++) {
            population[i] = newPopulation[i];
        }

        if ((generation + 1) % 50 == 0) {
            printf("\nGeneration %d - Best Productivity: %d\n",
                   generation + 1, best.fitness);
        }
    }

    printf("\n========== FINAL BEST SOLUTION ==========\n");

    printf("\nEmployee\tAssigned Task\n");

    for (i = 0; i < N; i++) {
        printf("E%d\t\tT%d\n",
               i + 1, best.chromosome[i] + 1);
    }

    printf("\nMaximum Productivity: %d\n", best.fitness);

    return 0;
}
