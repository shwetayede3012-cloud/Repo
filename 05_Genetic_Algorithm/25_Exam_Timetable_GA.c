
/*
A university needs to schedule examinations for 10 subjects across five days with three
available time slots per day.
Some subjects have common students, and therefore they cannot be scheduled
simultaneously. The objective is to minimize examination conflicts and distribute
examinations efficiently.
Develop a Genetic Algorithm for examination timetable optimization.

Requirements:
    • Represent each chromosome as a timetable.
    • Define a fitness function that penalizes examination conflicts.
    • Apply selection, crossover and mutation.
    • Ensure that conflicting subjects are not scheduled simultaneously.
    • Display the optimized timetable and fitness score.

Expected output: Conflict-free or minimum-conflict examination timetable.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SUBJECTS 10
#define DAYS 5
#define SLOTS 3
#define TOTAL_SLOTS 15
#define POP 100
#define GEN 500
#define MUTATION_RATE 0.10

int conflict[SUBJECTS][SUBJECTS];

typedef struct {
    int timetable[SUBJECTS];
    int fitness;
    int conflicts;
} Individual;

void evaluate(Individual *p) {
    int i, j;
    int count = 0;

    for (i = 0; i < SUBJECTS; i++) {
        for (j = i + 1; j < SUBJECTS; j++) {
            if (conflict[i][j] &&
                p->timetable[i] == p->timetable[j]) {
                count++;
            }
        }
    }

    p->conflicts = count;
    p->fitness = 1000 - count * 100;
}

void initialize(Individual population[]) {
    int i, j;

    for (i = 0; i < POP; i++) {
        for (j = 0; j < SUBJECTS; j++) {
            population[i].timetable[j] = rand() % TOTAL_SLOTS;
        }

        evaluate(&population[i]);
    }
}

int selectParent(Individual population[]) {
    int i, best, candidate;

    best = rand() % POP;

    for (i = 1; i < 3; i++) {
        candidate = rand() % POP;

        if (population[candidate].conflicts <
            population[best].conflicts) {
            best = candidate;
        }
    }

    return best;
}

void crossover(int p1[], int p2[], int c1[], int c2[]) {
    int point, i;

    point = 1 + rand() % (SUBJECTS - 1);

    for (i = 0; i < SUBJECTS; i++) {
        if (i < point) {
            c1[i] = p1[i];
            c2[i] = p2[i];
        } else {
            c1[i] = p2[i];
            c2[i] = p1[i];
        }
    }
}

void mutation(Individual *p, int force) {
    int subject, oldSlot, newSlot;

    if (force || (double)rand() / RAND_MAX < MUTATION_RATE) {
        subject = rand() % SUBJECTS;
        oldSlot = p->timetable[subject];

        newSlot = rand() % (TOTAL_SLOTS - 1);

        if (newSlot >= oldSlot) {
            newSlot++;
        }

        p->timetable[subject] = newSlot;
    }
}

void repair(Individual *p) {
    int i, j, slot;

    for (i = 0; i < SUBJECTS; i++) {
        int attempts = 0;

        while (attempts < TOTAL_SLOTS) {
            int hasConflict = 0;

            for (j = 0; j < i; j++) {
                if (conflict[i][j] &&
                    p->timetable[i] == p->timetable[j]) {
                    hasConflict = 1;
                    break;
                }
            }

            if (!hasConflict) {
                break;
            }

            slot = rand() % TOTAL_SLOTS;
            p->timetable[i] = slot;
            attempts++;
        }
    }

    evaluate(p);
}

void displayChromosome(int timetable[]) {
    int i;

    for (i = 0; i < SUBJECTS; i++) {
        printf("S%d-D%d-T%d  ",
               i + 1,
               timetable[i] / SLOTS + 1,
               timetable[i] % SLOTS + 1);
    }

    printf("\n");
}

void displayTimetable(Individual best) {
    int day, slot, subject, found;

    printf("\nDAY\tSLOT 1\t\tSLOT 2\t\tSLOT 3\n");

    for (day = 0; day < DAYS; day++) {
        printf("Day %d\t", day + 1);

        for (slot = 0; slot < SLOTS; slot++) {
            found = 0;

            for (subject = 0; subject < SUBJECTS; subject++) {
                if (best.timetable[subject] ==
                    day * SLOTS + slot) {
                    printf("S%d\t\t", subject + 1);
                    found = 1;
                    break;
                }
            }

            if (!found) {
                printf("Empty\t\t");
            }
        }

        printf("\n");
    }
}

int main() {
    Individual population[POP], newPopulation[POP];
    Individual best;
    int i, j, generation;
    int p1, p2;

    srand((unsigned int)time(NULL));

    printf("EXAMINATION TIMETABLE OPTIMIZATION USING GA\n");

    printf("\nEnter Subject Conflict Matrix (10 x 10):\n");
    printf("Enter 1 if subjects have common students, otherwise 0.\n");

    for (i = 0; i < SUBJECTS; i++) {
        for (j = 0; j < SUBJECTS; j++) {
            scanf("%d", &conflict[i][j]);
        }
    }

    initialize(population);

    best = population[0];

    for (i = 1; i < POP; i++) {
        if (population[i].conflicts < best.conflicts) {
            best = population[i];
        }
    }

    printf("\n========== INITIAL POPULATION ==========\n");

    for (i = 0; i < 5; i++) {
        printf("\nChromosome %d:\n", i + 1);
        displayChromosome(population[i].timetable);
        printf("Conflicts: %d\n", population[i].conflicts);
    }

    for (generation = 0; generation < GEN; generation++) {
        int elite = 0;

        for (i = 1; i < POP; i++) {
            if (population[i].conflicts <
                population[elite].conflicts) {
                elite = i;
            }
        }

        newPopulation[0] = population[elite];

        for (i = 1; i + 1 < POP; i += 2) {
            int child1[SUBJECTS], child2[SUBJECTS];

            p1 = selectParent(population);
            p2 = selectParent(population);

            if (generation == 0 && i == 1) {
                printf("\n========== SELECTION ==========\n");

                printf("Parent 1:\n");
                displayChromosome(population[p1].timetable);

                printf("Parent 2:\n");
                displayChromosome(population[p2].timetable);
            }

            crossover(
                population[p1].timetable,
                population[p2].timetable,
                child1,
                child2
            );

            for (j = 0; j < SUBJECTS; j++) {
                newPopulation[i].timetable[j] = child1[j];
                newPopulation[i + 1].timetable[j] = child2[j];
            }

            if (generation == 0 && i == 1) {
                printf("\n========== CROSSOVER ==========\n");

                printf("Child 1:\n");
                displayChromosome(child1);

                printf("Child 2:\n");
                displayChromosome(child2);

                printf("\n========== MUTATION ==========\n");

                printf("Before Mutation:\n");
                displayChromosome(newPopulation[i].timetable);
            }

            mutation(&newPopulation[i], generation == 0 && i == 1);
            mutation(&newPopulation[i + 1], 0);

            repair(&newPopulation[i]);
            repair(&newPopulation[i + 1]);

            if (generation == 0 && i == 1) {
                printf("After Mutation and Repair:\n");
                displayChromosome(newPopulation[i].timetable);
            }

            if (newPopulation[i].conflicts < best.conflicts) {
                best = newPopulation[i];
            }

            if (newPopulation[i + 1].conflicts < best.conflicts) {
                best = newPopulation[i + 1];
            }
        }

        newPopulation[POP - 1] = population[elite];

        for (i = 0; i < POP; i++) {
            population[i] = newPopulation[i];
        }

        if ((generation + 1) % 50 == 0) {
            printf("\nGeneration %d - Best Conflicts: %d",
                   generation + 1, best.conflicts);
        }
    }

    printf("\n\n========== OPTIMIZED EXAM TIMETABLE ==========\n");

    displayTimetable(best);

    printf("\nFitness Score: %d\n", best.fitness);
    printf("Total Examination Conflicts: %d\n", best.conflicts);

    if (best.conflicts == 0) {
        printf("Result: Conflict-Free Timetable\n");
    } else {
        printf("Result: Minimum-Conflict Timetable Found\n");
    }

    return 0;
}
