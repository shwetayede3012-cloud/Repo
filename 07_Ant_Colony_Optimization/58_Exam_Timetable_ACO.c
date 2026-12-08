/*
A university needs to schedule examinations for multiple subjects across available
time slots. Some subjects have common students and cannot be conducted
simultaneously.
Develop an ACO-based examination timetable optimization system.

Requirements:
    • Represent subjects and available time slots.
    • Allow ants to construct candidate timetables.
    • Define a fitness function based on examination conflicts.
    • Penalize simultaneous examinations for subjects having common students.
    • Apply pheromone updating.
    • Generate a timetable with minimum conflicts.

Expected output: Optimized examination timetable.
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_SUBJECTS 30
#define MAX_SLOTS 20
#define ANTS 60
#define ITERATIONS 300

#define ALPHA 1.0
#define BETA 3.0
#define RHO 0.35
#define Q 100.0

typedef struct {
    int slot[MAX_SUBJECTS];
    int conflicts;
} Solution;

int n, slots;
int conflict[MAX_SUBJECTS][MAX_SUBJECTS];
double pheromone[MAX_SUBJECTS][MAX_SLOTS];
int order[MAX_SUBJECTS];

Solution best;

/* Calculate number of conflicts for a subject */
int degreeOf(int subject) {
    int j, degree = 0;

    for (j = 0; j < n; j++)
        degree += conflict[subject][j];

    return degree;
}

/* Subjects with more conflicts are scheduled first */
void prepareOrder(void) {
    int i, j;

    for (i = 0; i < n; i++)
        order[i] = i;

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (degreeOf(order[j]) > degreeOf(order[i])) {
                int temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            }
        }
    }
}

/* Calculate total timetable conflicts */
int countConflicts(const Solution *s) {
    int i, j, count = 0;

    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (conflict[i][j] &&
                s->slot[i] == s->slot[j]) {
                count++;
            }
        }
    }

    return count;
}

/* Ant constructs one complete timetable */
Solution constructSolution(void) {
    Solution s;
    int assigned[MAX_SUBJECTS] = {0};
    int p, i;

    for (i = 0; i < n; i++)
        s.slot[i] = -1;

    for (p = 0; p < n; p++) {
        int subject = order[p];

        double weight[MAX_SLOTS] = {0.0};
        double total = 0.0;
        double pick, cumulative = 0.0;

        int t, chosen = -1;

        /* Calculate probability of selecting each slot */
        for (t = 0; t < slots; t++) {
            int addedConflicts = 0;
            int j;

            for (j = 0; j < n; j++) {
                if (assigned[j] &&
                    conflict[subject][j] &&
                    s.slot[j] == t) {
                    addedConflicts++;
                }
            }

            /* Fewer conflicts means a better slot */
            double heuristic =
                1.0 / (1.0 + addedConflicts);

            weight[t] =
                pow(pheromone[subject][t], ALPHA) *
                pow(heuristic, BETA);

            total += weight[t];
        }

        /* Roulette wheel selection */
        pick = ((double)rand() /
                ((double)RAND_MAX + 1.0)) * total;

        for (t = 0; t < slots; t++) {
            cumulative += weight[t];

            if (weight[t] > 0.0 && pick < cumulative) {
                chosen = t;
                break;
            }
        }

        if (chosen == -1)
            chosen = slots - 1;

        s.slot[subject] = chosen;
        assigned[subject] = 1;
    }

    s.conflicts = countConflicts(&s);

    return s;
}

/* Compare two candidate timetables */
int better(const Solution *a, const Solution *b) {
    return a->conflicts < b->conflicts;
}

/* Update pheromone values */
void updatePheromone(Solution population[ANTS]) {
    int i, t, a;

    /* Evaporation */
    for (i = 0; i < n; i++) {
        for (t = 0; t < slots; t++) {
            pheromone[i][t] *= (1.0 - RHO);

            if (pheromone[i][t] < 0.000001)
                pheromone[i][t] = 0.000001;
        }
    }

    /* Deposit more pheromone for better solutions */
    for (a = 0; a < ANTS; a++) {
        double deposit =
            Q / (1.0 + population[a].conflicts);

        for (i = 0; i < n; i++) {
            int selectedSlot = population[a].slot[i];

            pheromone[i][selectedSlot] += deposit;
        }
    }
}

int main(void) {
    int i, j, iter;

    srand((unsigned int)time(NULL));

    printf("===== ACO EXAMINATION TIMETABLE OPTIMIZATION =====\n");

    printf("Enter number of subjects (1-%d): ",
           MAX_SUBJECTS);

    if (scanf("%d", &n) != 1 ||
        n < 1 || n > MAX_SUBJECTS) {
        printf("Invalid number of subjects.\n");
        return 1;
    }

    printf("Enter number of available time slots (1-%d): ",
           MAX_SLOTS);

    if (scanf("%d", &slots) != 1 ||
        slots < 1 || slots > MAX_SLOTS) {
        printf("Invalid number of time slots.\n");
        return 1;
    }

    printf("\nEnter conflict matrix (%d x %d).\n", n, n);
    printf("1 = Subjects have common students\n");
    printf("0 = No common students\n\n");

    for (i = 0; i < n; i++) {
        printf("Subject %d: ", i + 1);

        for (j = 0; j < n; j++) {
            if (scanf("%d", &conflict[i][j]) != 1 ||
                (conflict[i][j] != 0 &&
                 conflict[i][j] != 1)) {
                printf("Enter only 0 or 1.\n");
                return 1;
            }
        }
    }

    /* Validate conflict matrix */
    for (i = 0; i < n; i++) {
        if (conflict[i][i] != 0) {
            printf("Diagonal values must be 0.\n");
            return 1;
        }

        for (j = i + 1; j < n; j++) {
            if (conflict[i][j] != conflict[j][i]) {
                printf("Conflict matrix must be symmetric.\n");
                return 1;
            }
        }
    }

    /* Initialize pheromone */
    for (i = 0; i < n; i++) {
        for (j = 0; j < slots; j++) {
            pheromone[i][j] = 1.0;
        }
    }

    prepareOrder();

    best.conflicts = n * n + 1;

    /* Main ACO algorithm */
    for (iter = 0; iter < ITERATIONS; iter++) {
        Solution population[ANTS];
        int a;

        for (a = 0; a < ANTS; a++) {
            population[a] = constructSolution();

            if (better(&population[a], &best))
                best = population[a];
        }

        updatePheromone(population);

        if ((iter + 1) % 30 == 0) {
            printf("Iteration %3d | Minimum conflicts = %d\n",
                   iter + 1, best.conflicts);
        }

        /* Stop if conflict-free timetable is found */
        if (best.conflicts == 0)
            break;
    }

    /* Display final timetable */
    printf("\n========== OPTIMIZED EXAM TIMETABLE ==========\n");

    printf("Subject\tTime Slot\n");
    printf("---------------------\n");

    for (i = 0; i < n; i++) {
        printf("S%d\tSlot %d\n",
               i + 1, best.slot[i] + 1);
    }

    printf("\nTotal examination conflicts: %d\n",
           best.conflicts);

    if (best.conflicts == 0)
        printf("Result: Conflict-free timetable generated.\n");
    else
        printf("Result: Minimum conflicts found by ACO.\n");

    printf("\nSlot-wise schedule:\n");

    for (j = 0; j < slots; j++) {
        int any = 0;

        printf("Slot %d: ", j + 1);

        for (i = 0; i < n; i++) {
            if (best.slot[i] == j) {
                printf("S%d ", i + 1);
                any = 1;
            }
        }

        if (!any)
            printf("No examination");

        printf("\n");
    }

    printf("==============================================\n");

    return 0;
}
