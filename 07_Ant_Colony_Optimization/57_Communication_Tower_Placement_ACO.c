
/*
A telecom company wants to install communication towers in a city to provide
maximum geographical coverage at minimum installation cost.
Develop an ACO-based tower placement system.

Requirements:
    • Represent possible tower locations as nodes.
    • Define coverage areas and installation costs.
    • Define fitness based on coverage and cost.
    • Apply pheromone-based solution construction.
    • Update pheromone values based on solution quality.
    • Identify suitable tower locations.

Expected output: Optimized tower placement and coverage percentage.
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX 30
#define ANTS 50
#define ITERATIONS 200

#define ALPHA 1.0
#define BETA 2.0
#define RHO 0.4
#define Q 100.0

typedef struct {
    int selected[MAX];
    int covered[MAX];
    int coverageCount;
    double totalCost;
    int success;
} Solution;

int areas, towers;

int coverage[MAX][MAX];
double installCost[MAX];
double pheromone[MAX];

double targetCoverage;

Solution best;

double random01(void) {
    return (double)rand() / ((double)RAND_MAX + 1.0);
}

/* Compare two solutions */
int better(const Solution *a, const Solution *b) {
    if (a->success != b->success)
        return a->success > b->success;

    if (a->success) {
        if (a->totalCost < b->totalCost - 1e-9)
            return 1;

        if (a->totalCost > b->totalCost + 1e-9)
            return 0;

        return a->coverageCount > b->coverageCount;
    }

    if (a->coverageCount != b->coverageCount)
        return a->coverageCount > b->coverageCount;

    return a->totalCost < b->totalCost - 1e-9;
}

/* Count newly covered areas */
int countNewCoverage(int tower, const int covered[]) {
    int a, count = 0;

    for (a = 0; a < areas; a++) {
        if (coverage[tower][a] && !covered[a])
            count++;
    }

    return count;
}

/* Each ant constructs a tower placement solution */
Solution constructSolution(void) {
    Solution s = {0};

    int step;

    for (step = 0; step < towers; step++) {
        double weights[MAX] = {0.0};

        double total = 0.0;
        double pick, cumulative = 0.0;

        int t, chosen = -1;

        /* Stop when required coverage is achieved */
        if (100.0 * s.coverageCount / areas >= targetCoverage) {
            s.success = 1;
            break;
        }

        /* Calculate probability for each candidate tower */
        for (t = 0; t < towers; t++) {
            if (!s.selected[t]) {
                int gain = countNewCoverage(t, s.covered);

                if (gain > 0) {
                    double heuristic =
                        (double)gain / installCost[t];

                    weights[t] =
                        pow(pheromone[t], ALPHA) *
                        pow(heuristic, BETA);

                    total += weights[t];
                }
            }
        }

        if (total <= 0.0)
            break;

        /* Roulette wheel selection */
        pick = random01() * total;

        for (t = 0; t < towers; t++) {
            cumulative += weights[t];

            if (weights[t] > 0.0 && pick <= cumulative) {
                chosen = t;
                break;
            }
        }

        if (chosen < 0) {
            for (t = towers - 1; t >= 0; t--) {
                if (weights[t] > 0.0) {
                    chosen = t;
                    break;
                }
            }
        }

        if (chosen < 0)
            break;

        /* Select tower */
        s.selected[chosen] = 1;

        s.totalCost += installCost[chosen];

        /* Update covered geographical areas */
        for (t = 0; t < areas; t++) {
            if (coverage[chosen][t])
                s.covered[t] = 1;
        }

        s.coverageCount = 0;

        for (t = 0; t < areas; t++)
            s.coverageCount += s.covered[t];
    }

    if (100.0 * s.coverageCount / areas >= targetCoverage)
        s.success = 1;

    return s;
}

/* Pheromone evaporation and deposition */
void updatePheromone(Solution solutions[ANTS]) {
    int t, a;

    /* Evaporation */
    for (t = 0; t < towers; t++) {
        pheromone[t] *= (1.0 - RHO);

        if (pheromone[t] < 0.000001)
            pheromone[t] = 0.000001;
    }

    /* Deposition */
    for (a = 0; a < ANTS; a++) {
        double deposit;

        if (solutions[a].totalCost <= 0.0)
            continue;

        if (solutions[a].success) {
            deposit = Q / solutions[a].totalCost;
        } else {
            deposit = Q *
                ((double)solutions[a].coverageCount / areas) /
                solutions[a].totalCost;
        }

        for (t = 0; t < towers; t++) {
            if (solutions[a].selected[t])
                pheromone[t] += deposit;
        }
    }
}

int main(void) {
    int t, a, iter;

    srand((unsigned int)time(NULL));

    printf("===== ACO TELECOM TOWER PLACEMENT =====\n");

    printf("Enter number of geographical areas (1-%d): ", MAX);

    if (scanf("%d", &areas) != 1 ||
        areas < 1 || areas > MAX) {
        printf("Invalid number of areas.\n");
        return 1;
    }

    printf("Enter number of candidate tower locations (1-%d): ", MAX);

    if (scanf("%d", &towers) != 1 ||
        towers < 1 || towers > MAX) {
        printf("Invalid number of tower locations.\n");
        return 1;
    }

    printf("Enter required minimum coverage percentage (1-100): ");

    if (scanf("%lf", &targetCoverage) != 1 ||
        targetCoverage <= 0.0 || targetCoverage > 100.0) {
        printf("Invalid target coverage.\n");
        return 1;
    }

    /* Input tower installation costs */
    printf("\nEnter installation cost for each candidate tower:\n");

    for (t = 0; t < towers; t++) {
        printf("Tower %d cost: ", t + 1);

        if (scanf("%lf", &installCost[t]) != 1 ||
            installCost[t] <= 0.0) {
            printf("Installation costs must be positive.\n");
            return 1;
        }

        pheromone[t] = 1.0;
    }

    /* Input coverage matrix */
    printf("\nEnter coverage matrix (1 = tower covers area, 0 = does not cover).\n");

    printf("Enter %d values for each tower, in Area 1 to Area %d order.\n",
           areas, areas);

    for (t = 0; t < towers; t++) {
        printf("Tower %d: ", t + 1);

        for (a = 0; a < areas; a++) {
            if (scanf("%d", &coverage[t][a]) != 1 ||
                (coverage[t][a] != 0 && coverage[t][a] != 1)) {
                printf("Coverage values must be 0 or 1.\n");
                return 1;
            }
        }
    }

    best.coverageCount = -1;
    best.totalCost = 1e100;
    best.success = 0;

    /* Main ACO iterations */
    for (iter = 0; iter < ITERATIONS; iter++) {
        Solution solutions[ANTS];

        int ant;

        for (ant = 0; ant < ANTS; ant++) {
            solutions[ant] = constructSolution();

            if (better(&solutions[ant], &best))
                best = solutions[ant];
        }

        updatePheromone(solutions);

        if ((iter + 1) % 20 == 0) {
            printf("Iteration %3d | Best coverage = %.2f%% | Cost = %.2f\n",
                   iter + 1,
                   100.0 * best.coverageCount / areas,
                   best.totalCost);
        }
    }

    /* Display final result */
    printf("\n========== OPTIMIZED TOWER PLACEMENT ==========\n");

    if (best.success) {
        printf("Required coverage target achieved: %.2f%%\n",
               targetCoverage);
    } else {
        printf("WARNING: Required coverage target could not be achieved.\n");
    }

    printf("Selected tower locations: ");

    for (t = 0; t < towers; t++) {
        if (best.selected[t])
            printf("T%d ", t + 1);
    }

    printf("\n");

    int selectedCount = 0;

    for (t = 0; t < towers; t++)
        selectedCount += best.selected[t];

    printf("Selected tower count: %d\n", selectedCount);

    printf("Covered geographical areas: ");

    for (a = 0; a < areas; a++) {
        if (best.covered[a])
            printf("A%d ", a + 1);
    }

    printf("\n");

    printf("Coverage percentage: %.2f%%\n",
           100.0 * best.coverageCount / areas);

    printf("Total installation cost: %.2f\n", best.totalCost);

    printf("================================================\n");

    return 0;
}
