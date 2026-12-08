
/*
A cloud service provider has 10 virtual machines and 20 incoming computational tasks.
Each task has different CPU and memory requirements.
The objective is to allocate tasks to virtual machines to minimize resource wastage and
load imbalance.
Develop a Genetic Algorithm for optimal task allocation.

Requirements:
    • Represent task-to-VM assignments as chromosomes.
    • Define fitness using CPU and memory utilization.
    • Penalize overloaded virtual machines.
    • Apply selection, crossover and mutation.
    • Compare resource utilization before and after optimization.

Expected output: Optimized task allocation with improved resource utilization.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define VMS 10
#define TASKS 20
#define POP 100
#define GEN 500

float vmCPU[VMS], vmMEM[VMS];
float taskCPU[TASKS], taskMEM[TASKS];

typedef struct {
    int gene[TASKS];
    float fitness;
} Chromosome;

Chromosome population[POP], newPopulation[POP];

float evaluate(Chromosome c) {
    float usedCPU[VMS] = {0};
    float usedMEM[VMS] = {0};
    float cpuUtil[VMS], memUtil[VMS];
    float avgCPU = 0, avgMEM = 0;
    float cost = 0;

    for (int i = 0; i < TASKS; i++) {
        int vm = c.gene[i];
        usedCPU[vm] += taskCPU[i];
        usedMEM[vm] += taskMEM[i];
    }

    for (int i = 0; i < VMS; i++) {
        cpuUtil[i] = (usedCPU[i] / vmCPU[i]) * 100;
        memUtil[i] = (usedMEM[i] / vmMEM[i]) * 100;

        avgCPU += cpuUtil[i];
        avgMEM += memUtil[i];

        if (cpuUtil[i] > 100)
            cost += 1000 + (cpuUtil[i] - 100) * (cpuUtil[i] - 100) * 10;

        if (memUtil[i] > 100)
            cost += 1000 + (memUtil[i] - 100) * (memUtil[i] - 100) * 10;
    }

    avgCPU /= VMS;
    avgMEM /= VMS;

    for (int i = 0; i < VMS; i++) {
        cost += (cpuUtil[i] - avgCPU) * (cpuUtil[i] - avgCPU);
        cost += (memUtil[i] - avgMEM) * (memUtil[i] - avgMEM);
    }

    return 1.0 / (1.0 + cost);
}

int tournamentSelection() {
    int best = rand() % POP;

    for (int i = 0; i < 3; i++) {
        int candidate = rand() % POP;

        if (population[candidate].fitness > population[best].fitness)
            best = candidate;
    }

    return best;
}

void crossover(Chromosome p1, Chromosome p2,
               Chromosome *c1, Chromosome *c2) {
    for (int i = 0; i < TASKS; i++) {
        if (rand() % 2 == 0) {
            c1->gene[i] = p1.gene[i];
            c2->gene[i] = p2.gene[i];
        } else {
            c1->gene[i] = p2.gene[i];
            c2->gene[i] = p1.gene[i];
        }
    }
}

void mutation(Chromosome *c) {
    int task = rand() % TASKS;
    c->gene[task] = rand() % VMS;
}

void printChromosome(Chromosome c) {
    for (int i = 0; i < TASKS; i++)
        printf("%d ", c.gene[i] + 1);

    printf("\n");
}

void calculateUsage(Chromosome c, float usedCPU[],
                    float usedMEM[]) {
    for (int i = 0; i < VMS; i++) {
        usedCPU[i] = 0;
        usedMEM[i] = 0;
    }

    for (int i = 0; i < TASKS; i++) {
        int vm = c.gene[i];
        usedCPU[vm] += taskCPU[i];
        usedMEM[vm] += taskMEM[i];
    }
}

void displayAllocation(Chromosome c) {
    float usedCPU[VMS], usedMEM[VMS];

    calculateUsage(c, usedCPU, usedMEM);

    printf("\nVM ALLOCATION DETAILS\n");

    for (int i = 0; i < VMS; i++) {
        printf("\nVM %d: ", i + 1);

        int found = 0;

        for (int j = 0; j < TASKS; j++) {
            if (c.gene[j] == i) {
                printf("T%d ", j + 1);
                found = 1;
            }
        }

        if (!found)
            printf("No tasks");

        printf("\nCPU: %.2f / %.2f (%.2f%%)",
               usedCPU[i], vmCPU[i],
               usedCPU[i] / vmCPU[i] * 100);

        printf("\nMemory: %.2f / %.2f (%.2f%%)",
               usedMEM[i], vmMEM[i],
               usedMEM[i] / vmMEM[i] * 100);

        if (usedCPU[i] > vmCPU[i] || usedMEM[i] > vmMEM[i])
            printf("\nStatus: OVERLOADED\n");
        else
            printf("\nStatus: Normal\n");
    }
}

void compareUtilization(Chromosome c, char title[]) {
    float usedCPU[VMS], usedMEM[VMS];
    float totalCPU = 0, totalMEM = 0;
    float capacityCPU = 0, capacityMEM = 0;
    float avgCPU = 0, avgMEM = 0;
    float variance = 0;
    int overloaded = 0;

    calculateUsage(c, usedCPU, usedMEM);

    printf("\n%s\n", title);
    printf("--------------------------------------------------\n");

    for (int i = 0; i < VMS; i++) {
        float cpu = usedCPU[i] / vmCPU[i] * 100;
        float mem = usedMEM[i] / vmMEM[i] * 100;

        printf("VM %d: CPU = %6.2f%% | Memory = %6.2f%%\n",
               i + 1, cpu, mem);

        totalCPU += usedCPU[i];
        totalMEM += usedMEM[i];
        capacityCPU += vmCPU[i];
        capacityMEM += vmMEM[i];

        avgCPU += cpu;
        avgMEM += mem;

        if (cpu > 100 || mem > 100)
            overloaded++;
    }

    avgCPU /= VMS;
    avgMEM /= VMS;

    for (int i = 0; i < VMS; i++) {
        float cpu = usedCPU[i] / vmCPU[i] * 100;
        float mem = usedMEM[i] / vmMEM[i] * 100;

        variance += (cpu - avgCPU) * (cpu - avgCPU);
        variance += (mem - avgMEM) * (mem - avgMEM);
    }

    printf("\nOverall CPU Utilization: %.2f%%\n",
           totalCPU / capacityCPU * 100);

    printf("Overall Memory Utilization: %.2f%%\n",
           totalMEM / capacityMEM * 100);

    printf("Average Unused CPU Capacity: %.2f%%\n",
           (capacityCPU - totalCPU) / capacityCPU * 100);

    printf("Average Unused Memory Capacity: %.2f%%\n",
           (capacityMEM - totalMEM) / capacityMEM * 100);

    printf("Overloaded VMs: %d\n", overloaded);
    printf("Load Imbalance Score: %.2f\n", variance);
}

int main() {
    srand(time(NULL));

    printf("ENTER CPU AND MEMORY CAPACITY OF 10 VMs\n");

    for (int i = 0; i < VMS; i++) {
        printf("VM %d CPU and Memory: ", i + 1);
        scanf("%f %f", &vmCPU[i], &vmMEM[i]);

        if (vmCPU[i] <= 0 || vmMEM[i] <= 0) {
            printf("Capacity must be greater than zero.\n");
            return 1;
        }
    }

    printf("\nENTER CPU AND MEMORY REQUIREMENTS OF 20 TASKS\n");

    for (int i = 0; i < TASKS; i++) {
        printf("Task %d CPU and Memory: ", i + 1);
        scanf("%f %f", &taskCPU[i], &taskMEM[i]);

        if (taskCPU[i] < 0 || taskMEM[i] < 0) {
            printf("Task requirements cannot be negative.\n");
            return 1;
        }
    }

    Chromosome before;

    for (int i = 0; i < TASKS; i++)
        before.gene[i] = i % VMS;

    printf("\nINITIAL ALLOCATION (ROUND ROBIN)\n");
    displayAllocation(before);
    compareUtilization(before, "BEFORE OPTIMIZATION");

    for (int i = 0; i < POP; i++) {
        for (int j = 0; j < TASKS; j++)
            population[i].gene[j] = rand() % VMS;

        population[i].fitness = evaluate(population[i]);
    }

    for (int generation = 0; generation < GEN; generation++) {
        int elite = 0;

        for (int i = 1; i < POP; i++) {
            if (population[i].fitness > population[elite].fitness)
                elite = i;
        }

        newPopulation[0] = population[elite];

        for (int i = 1; i + 1 < POP; i += 2) {
            int p1 = tournamentSelection();
            int p2 = tournamentSelection();

            Chromosome child1, child2;

            crossover(population[p1], population[p2],
                      &child1, &child2);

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

            if ((float)rand() / RAND_MAX < 0.08) {
                int position = rand() % TASKS;
                int oldVM = child1.gene[position];

                mutation(&child1);

                if (generation == 0 && i == 1) {
                    printf("\nMUTATION - CHILD 1\n");
                    printf("Changed Task: %d\n", position + 1);
                    printf("Old VM: %d\n", oldVM + 1);
                    printf("New VM: %d\n",
                           child1.gene[position] + 1);
                    printf("After Mutation: ");
                    printChromosome(child1);
                }
            }

            if ((float)rand() / RAND_MAX < 0.08)
                mutation(&child2);

            child1.fitness = evaluate(child1);
            child2.fitness = evaluate(child2);

            newPopulation[i] = child1;
            newPopulation[i + 1] = child2;
        }

        for (int i = 0; i < POP; i++)
            population[i] = newPopulation[i];

        if ((generation + 1) % 50 == 0) {
            int best = 0;

            for (int i = 1; i < POP; i++) {
                if (population[i].fitness > population[best].fitness)
                    best = i;
            }

            printf("\nGeneration %d | Best Fitness: %.8f\n",
                   generation + 1, population[best].fitness);
        }
    }

    int best = 0;

    for (int i = 1; i < POP; i++) {
        if (population[i].fitness > population[best].fitness)
            best = i;
    }

    printf("\n\nOPTIMIZED TASK ALLOCATION\n");
    printf("Best Fitness: %.8f\n", population[best].fitness);

    printf("\nTask-to-VM Assignment:\n");

    for (int i = 0; i < TASKS; i++)
        printf("Task %d -> VM %d\n",
               i + 1, population[best].gene[i] + 1);

    displayAllocation(population[best]);
    compareUtilization(population[best], "AFTER OPTIMIZATION");

    return 0;
}
