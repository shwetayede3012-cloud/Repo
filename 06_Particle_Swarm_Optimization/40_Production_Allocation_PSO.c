
/*
A manufacturing company produces multiple products using different machines. Each
machine has a limited operating capacity, and each product requires a specific
amount of processing time.
Develop a PSO-based optimization system to minimize the total production cost and
processing time.

Requirements:
    • Represent each particle as a production allocation.
    • Define a fitness function based on production cost and completion time.
    • Consider machine capacity constraints.
    • Update particle positions and velocities.
    • Identify the best production allocation.

Expected output: Optimized production plan.
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MACHINES 4
#define PRODUCTS 5
#define PARTICLES 30
#define ITERATIONS 200
#define DIM (MACHINES * PRODUCTS)

#define W 0.7
#define C1 1.5
#define C2 1.5

double capacity[MACHINES];
double demand[PRODUCTS];
double cost[MACHINES][PRODUCTS];
double processing[MACHINES][PRODUCTS];

typedef struct {
    double x[DIM];
    double v[DIM];
    double pbest[DIM];
    double fitness;
    double pbestFitness;
} Particle;

Particle swarm[PARTICLES];

double gbest[DIM];
double gbestFitness = 1e100;

int indexOf(int m, int p) {
    return m * PRODUCTS + p;
}

double random01(void) {
    return (double)rand() / RAND_MAX;
}

double minDouble(double a, double b) {
    return a < b ? a : b;
}

void inputData(void) {
    double totalCapacity = 0;
    double totalDemand = 0;

    printf("\nENTER MACHINE CAPACITIES\n");

    for (int m = 0; m < MACHINES; m++) {
        do {
            printf("Capacity of Machine %d: ", m + 1);
            scanf("%lf", &capacity[m]);
        } while (capacity[m] <= 0);

        totalCapacity += capacity[m];
    }

    printf("\nENTER PRODUCT DEMANDS\n");

    for (int p = 0; p < PRODUCTS; p++) {
        do {
            printf("Demand of Product %d: ", p + 1);
            scanf("%lf", &demand[p]);
        } while (demand[p] <= 0);

        totalDemand += demand[p];
    }

    if (totalCapacity < totalDemand) {
        printf("\nERROR: Total machine capacity is less than total demand.\n");
        exit(1);
    }

    printf("\nENTER PRODUCTION COST MATRIX\n");
    printf("Enter cost for each machine-product combination.\n");

    for (int m = 0; m < MACHINES; m++) {
        for (int p = 0; p < PRODUCTS; p++) {
            do {
                printf("Cost M%d P%d: ", m + 1, p + 1);
                scanf("%lf", &cost[m][p]);
            } while (cost[m][p] <= 0);
        }
    }

    printf("\nENTER PROCESSING TIME MATRIX\n");
    printf("Enter processing time per unit for each combination.\n");

    for (int m = 0; m < MACHINES; m++) {
        for (int p = 0; p < PRODUCTS; p++) {
            do {
                printf("Time M%d P%d: ", m + 1, p + 1);
                scanf("%lf", &processing[m][p]);
            } while (processing[m][p] <= 0);
        }
    }
}

void repair(double x[DIM]) {
    double load[MACHINES] = {0};

    for (int p = 0; p < PRODUCTS; p++) {
        double sum = 0;

        for (int m = 0; m < MACHINES; m++) {
            int k = indexOf(m, p);

            if (x[k] < 0)
                x[k] = 0;

            sum += x[k];
        }

        if (sum < 1e-9) {
            for (int m = 0; m < MACHINES; m++)
                x[indexOf(m, p)] = demand[p] / MACHINES;
        } else {
            for (int m = 0; m < MACHINES; m++)
                x[indexOf(m, p)] =
                    x[indexOf(m, p)] * demand[p] / sum;
        }
    }

    for (int m = 0; m < MACHINES; m++)
        for (int p = 0; p < PRODUCTS; p++)
            load[m] += x[indexOf(m, p)];

    for (int pass = 0; pass < 10000; pass++) {
        int source = -1;
        double excess = 1e-8;

        for (int m = 0; m < MACHINES; m++) {
            if (load[m] - capacity[m] > excess) {
                excess = load[m] - capacity[m];
                source = m;
            }
        }

        if (source == -1)
            break;

        int targetBest = -1;
        int productBest = -1;
        double bestScore = 1e100;

        for (int target = 0; target < MACHINES; target++) {
            double spare = capacity[target] - load[target];

            if (target == source || spare <= 1e-8)
                continue;

            for (int p = 0; p < PRODUCTS; p++) {
                if (x[indexOf(source, p)] <= 1e-8)
                    continue;

                double score =
                    cost[target][p] - cost[source][p]
                    + processing[target][p] -
                      processing[source][p];

                if (score < bestScore) {
                    bestScore = score;
                    targetBest = target;
                    productBest = p;
                }
            }
        }

        if (targetBest == -1)
            break;

        double amount = minDouble(
            excess,
            capacity[targetBest] - load[targetBest]
        );

        amount = minDouble(
            amount,
            x[indexOf(source, productBest)]
        );

        x[indexOf(source, productBest)] -= amount;
        x[indexOf(targetBest, productBest)] += amount;

        load[source] -= amount;
        load[targetBest] += amount;
    }
}

double evaluate(
    const double x[DIM],
    double *totalCost,
    double *completionTime
) {
    double machineTime[MACHINES] = {0};
    double costTotal = 0;
    double makespan = 0;

    for (int m = 0; m < MACHINES; m++) {
        for (int p = 0; p < PRODUCTS; p++) {
            double quantity = x[indexOf(m, p)];

            costTotal += quantity * cost[m][p];

            machineTime[m] +=
                quantity * processing[m][p];
        }

        if (machineTime[m] > makespan)
            makespan = machineTime[m];
    }

    *totalCost = costTotal;
    *completionTime = makespan;

    return 0.5 * (costTotal / 10000.0)
         + 0.5 * (makespan / 500.0);
}

void initialize(void) {
    for (int i = 0; i < PARTICLES; i++) {
        for (int k = 0; k < DIM; k++) {
            swarm[i].x[k] = 1 + random01() * 100;
            swarm[i].v[k] = (random01() - 0.5) * 10;
        }

        repair(swarm[i].x);

        double c, t;

        swarm[i].fitness =
            evaluate(swarm[i].x, &c, &t);

        for (int k = 0; k < DIM; k++)
            swarm[i].pbest[k] = swarm[i].x[k];

        swarm[i].pbestFitness = swarm[i].fitness;

        if (swarm[i].fitness < gbestFitness) {
            gbestFitness = swarm[i].fitness;

            for (int k = 0; k < DIM; k++)
                gbest[k] = swarm[i].x[k];
        }
    }
}

void updatePSO(void) {
    for (int i = 0; i < PARTICLES; i++) {
        for (int k = 0; k < DIM; k++) {
            double r1 = random01();
            double r2 = random01();

            swarm[i].v[k] =
                W * swarm[i].v[k]
                + C1 * r1 *
                  (swarm[i].pbest[k] - swarm[i].x[k])
                + C2 * r2 *
                  (gbest[k] - swarm[i].x[k]);

            if (swarm[i].v[k] > 20)
                swarm[i].v[k] = 20;

            if (swarm[i].v[k] < -20)
                swarm[i].v[k] = -20;

            swarm[i].x[k] += swarm[i].v[k];
        }

        repair(swarm[i].x);

        double c, t;

        swarm[i].fitness =
            evaluate(swarm[i].x, &c, &t);

        if (swarm[i].fitness < swarm[i].pbestFitness) {
            swarm[i].pbestFitness = swarm[i].fitness;

            for (int k = 0; k < DIM; k++)
                swarm[i].pbest[k] = swarm[i].x[k];
        }

        if (swarm[i].fitness < gbestFitness) {
            gbestFitness = swarm[i].fitness;

            for (int k = 0; k < DIM; k++)
                gbest[k] = swarm[i].x[k];
        }
    }
}

void displayPlan(const double x[DIM]) {
    double totalCost, completionTime;
    double load[MACHINES] = {0};
    double machineTime[MACHINES] = {0};

    double fitness =
        evaluate(x, &totalCost, &completionTime);

    printf("\nMachine  ");

    for (int p = 0; p < PRODUCTS; p++)
        printf("P%-8d", p + 1);

    printf("Total Qty  Capacity  Time\n");

    for (int m = 0; m < MACHINES; m++) {
        printf("M%-8d", m + 1);

        for (int p = 0; p < PRODUCTS; p++) {
            double q = x[indexOf(m, p)];

            printf("%-9.1f", q);

            load[m] += q;
            machineTime[m] +=
                q * processing[m][p];
        }

        printf("%-10.1f%-10.1f%.2f\n",
               load[m], capacity[m], machineTime[m]);
    }

    printf("\nPRODUCT DEMAND CHECK\n");

    for (int p = 0; p < PRODUCTS; p++) {
        double sum = 0;

        for (int m = 0; m < MACHINES; m++)
            sum += x[indexOf(m, p)];

        printf("Product %d: Produced = %.2f | Required = %.2f\n",
               p + 1, sum, demand[p]);
    }

    printf("\nTotal Production Cost: %.2f\n", totalCost);
    printf("Maximum Completion Time: %.2f hours\n",
           completionTime);
    printf("Fitness: %.6f\n", fitness);
}

int main(void) {
    srand(42);

    printf("PSO-BASED PRODUCTION PLANNING OPTIMIZATION\n");

    printf("\nNumber of Machines: %d\n", MACHINES);
    printf("Number of Products: %d\n", PRODUCTS);
    printf("Particles: %d\n", PARTICLES);
    printf("Iterations: %d\n", ITERATIONS);

    inputData();

    initialize();

    printf("\n========== INITIAL PRODUCTION PLAN ==========\n");
    displayPlan(gbest);

    for (int iter = 1; iter <= ITERATIONS; iter++) {
        updatePSO();

        if (iter % 20 == 0) {
            double c, t;

            evaluate(gbest, &c, &t);

            printf("\nIteration %d | Cost: %.2f | Time: %.2f | Fitness: %.6f\n",
                   iter, c, t, gbestFitness);
        }
    }

    printf("\n========== OPTIMIZED PRODUCTION PLAN ==========\n");
    displayPlan(gbest);

    printf("\nProduction Planning Optimization Completed.\n");

    return 0;
}

