
/*
A logistics company operates 10 electric vehicles to deliver packages to 30 customers.
Each vehicle has a limited battery capacity, and different routes consume different
amounts of energy.
Develop a PSO-based optimization system to minimize the total energy consumption of
the delivery fleet.

Requirements:
    • Represent each particle as a candidate delivery solution.
    • Define a fitness function based on total energy consumption.
    • Consider vehicle battery capacity and delivery constraints.
    • Implement pBest and gBest updates.
    • Identify the optimal delivery solution.
    • Compare energy consumption before and after optimization.

Expected output: Energy-efficient delivery solution and total energy consumption.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_VEHICLES 10
#define MAX_CUSTOMERS 30
#define PARTICLES 50
#define ITERATIONS 200
#define ATTEMPTS 1000

#define W 0.7
#define C1 1.5
#define C2 1.5

int VEHICLES, CUSTOMERS;

double battery[MAX_VEHICLES];
double energy[MAX_VEHICLES][MAX_CUSTOMERS];

typedef struct {
    double position[MAX_CUSTOMERS];
    double velocity[MAX_CUSTOMERS];
    int pBest[MAX_CUSTOMERS];
    int assignment[MAX_CUSTOMERS];
    double fitness;
    double pBestFitness;
} Particle;

Particle swarm[PARTICLES];

int gBest[MAX_CUSTOMERS];
double gBestFitness = 1e100;

double randomValue(void) {
    return (double)rand() / RAND_MAX;
}

int getVehicle(double position) {
    int v = (int)round(position);

    if (v < 0)
        v = 0;

    if (v >= VEHICLES)
        v = VEHICLES - 1;

    return v;
}

double evaluate(int assignment[], double *totalEnergy,
                int *feasible) {
    double used[MAX_VEHICLES] = {0};
    double total = 0.0;

    *feasible = 1;

    for (int i = 0; i < CUSTOMERS; i++) {
        int v = assignment[i];

        if (v < 0 || v >= VEHICLES) {
            *feasible = 0;
            *totalEnergy = 0;
            return 1e100;
        }

        used[v] += energy[v][i];
        total += energy[v][i];
    }

    for (int v = 0; v < VEHICLES; v++) {
        if (used[v] > battery[v] + 1e-8) {
            *feasible = 0;
            *totalEnergy = total;
            return 1e100;
        }
    }

    *totalEnergy = total;
    return total;
}

int decode(double position[], int assignment[]) {
    double used[MAX_VEHICLES] = {0};
    int order[MAX_CUSTOMERS];
    double priority[MAX_CUSTOMERS];

    for (int i = 0; i < CUSTOMERS; i++) {
        order[i] = i;

        double minRatio = 1e100;

        for (int v = 0; v < VEHICLES; v++) {
            double ratio = energy[v][i] / battery[v];

            if (ratio < minRatio)
                minRatio = ratio;
        }

        priority[i] = minRatio;
    }

    for (int i = 0; i < CUSTOMERS - 1; i++) {
        for (int j = i + 1; j < CUSTOMERS; j++) {
            if (priority[order[j]] > priority[order[i]]) {
                int temp = order[i];
                order[i] = order[j];
                order[j] = temp;
            }
        }
    }

    for (int i = 0; i < CUSTOMERS; i++) {
        int customer = order[i];
        int bestVehicle = -1;
        double bestScore = 1e100;

        for (int v = 0; v < VEHICLES; v++) {
            if (used[v] + energy[v][customer] <=
                battery[v] + 1e-8) {

                double preference =
                    fabs(position[customer] - v);

                double score =
                    energy[v][customer] +
                    preference * 0.01;

                if (score < bestScore) {
                    bestScore = score;
                    bestVehicle = v;
                }
            }
        }

        if (bestVehicle == -1)
            return 0;

        assignment[customer] = bestVehicle;
        used[bestVehicle] += energy[bestVehicle][customer];
    }

    return 1;
}

void initializeSwarm(void) {
    int found = 0;
    int bestAssignment[MAX_CUSTOMERS];
    double bestFitness = 1e100;

    for (int attempt = 0; attempt < ATTEMPTS; attempt++) {
        double position[MAX_CUSTOMERS];
        int assignment[MAX_CUSTOMERS];

        for (int j = 0; j < CUSTOMERS; j++)
            position[j] = randomValue() * (VEHICLES - 1);

        if (decode(position, assignment)) {
            double total;
            int feasible;

            double fitness =
                evaluate(assignment, &total, &feasible);

            if (feasible && fitness < bestFitness) {
                bestFitness = fitness;

                for (int j = 0; j < CUSTOMERS; j++)
                    bestAssignment[j] = assignment[j];

                found = 1;
            }
        }

        if (found && attempt >= 100)
            break;
    }

    if (!found) {
        printf("\nNo feasible assignment found by the initialization search.\n");
        printf("Please check battery capacities and energy values.\n");
        exit(1);
    }

    for (int i = 0; i < PARTICLES; i++) {
        for (int j = 0; j < CUSTOMERS; j++) {
            swarm[i].assignment[j] = bestAssignment[j];
            swarm[i].pBest[j] = bestAssignment[j];

            swarm[i].position[j] = bestAssignment[j];

            swarm[i].velocity[j] =
                -1.0 + randomValue() * 2.0;
        }

        double total;
        int feasible;

        swarm[i].fitness =
            evaluate(swarm[i].assignment, &total, &feasible);

        swarm[i].pBestFitness = swarm[i].fitness;
    }

    gBestFitness = bestFitness;

    for (int j = 0; j < CUSTOMERS; j++)
        gBest[j] = bestAssignment[j];
}

void updateParticle(int index) {
    double newPosition[MAX_CUSTOMERS];
    int newAssignment[MAX_CUSTOMERS];

    for (int j = 0; j < CUSTOMERS; j++) {
        double r1 = randomValue();
        double r2 = randomValue();

        swarm[index].velocity[j] =
            W * swarm[index].velocity[j]
            + C1 * r1 *
              (swarm[index].pBest[j] -
               swarm[index].position[j])
            + C2 * r2 *
              (gBest[j] - swarm[index].position[j]);

        if (swarm[index].velocity[j] > 4.0)
            swarm[index].velocity[j] = 4.0;

        if (swarm[index].velocity[j] < -4.0)
            swarm[index].velocity[j] = -4.0;

        newPosition[j] =
            swarm[index].position[j] +
            swarm[index].velocity[j];

        if (newPosition[j] < 0)
            newPosition[j] = 0;

        if (newPosition[j] > VEHICLES - 1)
            newPosition[j] = VEHICLES - 1;
    }

    if (!decode(newPosition, newAssignment))
        return;

    double total;
    int feasible;

    double fitness =
        evaluate(newAssignment, &total, &feasible);

    if (!feasible)
        return;

    for (int j = 0; j < CUSTOMERS; j++) {
        swarm[index].position[j] = newPosition[j];
        swarm[index].assignment[j] = newAssignment[j];
    }

    swarm[index].fitness = fitness;

    if (fitness < swarm[index].pBestFitness) {
        swarm[index].pBestFitness = fitness;

        for (int j = 0; j < CUSTOMERS; j++)
            swarm[index].pBest[j] = newAssignment[j];
    }

    if (fitness < gBestFitness) {
        gBestFitness = fitness;

        for (int j = 0; j < CUSTOMERS; j++)
            gBest[j] = newAssignment[j];
    }
}

void displaySolution(int assignment[]) {
    double used[MAX_VEHICLES] = {0};
    double total = 0;

    printf("\n========== DELIVERY ASSIGNMENT ==========\n");

    for (int v = 0; v < VEHICLES; v++) {
        printf("\nVehicle %d\n", v + 1);
        printf("Customers: ");

        int count = 0;

        for (int j = 0; j < CUSTOMERS; j++) {
            if (assignment[j] == v) {
                printf("C%d ", j + 1);
                used[v] += energy[v][j];
                count++;
            }
        }

        if (count == 0)
            printf("No customers assigned");

        total += used[v];

        printf("\nEnergy Used: %.2f units", used[v]);
        printf("\nBattery Capacity: %.2f units", battery[v]);

        printf("\nStatus: %s\n",
               used[v] <= battery[v] + 1e-8 ?
               "WITHIN BATTERY CAPACITY" :
               "BATTERY EXCEEDED");
    }

    printf("\nTotal Energy Consumption: %.2f units\n", total);
    printf("Delivery Constraint: SATISFIED\n");
}

void inputData(void) {
    printf("\nEnter number of vehicles (1-%d): ",
           MAX_VEHICLES);

    if (scanf("%d", &VEHICLES) != 1 ||
        VEHICLES < 1 || VEHICLES > MAX_VEHICLES) {
        printf("Invalid number of vehicles.\n");
        exit(1);
    }

    printf("Enter number of customers (1-%d): ",
           MAX_CUSTOMERS);

    if (scanf("%d", &CUSTOMERS) != 1 ||
        CUSTOMERS < 1 || CUSTOMERS > MAX_CUSTOMERS) {
        printf("Invalid number of customers.\n");
        exit(1);
    }

    printf("\nEnter battery capacity of vehicles:\n");

    for (int i = 0; i < VEHICLES; i++) {
        printf("Vehicle %d: ", i + 1);

        if (scanf("%lf", &battery[i]) != 1 ||
            battery[i] <= 0) {
            printf("Invalid battery capacity.\n");
            exit(1);
        }
    }

    printf("\nEnter energy consumption matrix:\n");
    printf("Enter energy needed by each vehicle for each customer.\n");

    for (int i = 0; i < VEHICLES; i++) {
        printf("\nVehicle %d:\n", i + 1);

        for (int j = 0; j < CUSTOMERS; j++) {
            if (scanf("%lf", &energy[i][j]) != 1 ||
                energy[i][j] < 0) {
                printf("Invalid energy value.\n");
                exit(1);
            }
        }
    }

    for (int j = 0; j < CUSTOMERS; j++) {
        int possible = 0;

        for (int i = 0; i < VEHICLES; i++) {
            if (energy[i][j] <= battery[i])
                possible = 1;
        }

        if (!possible) {
            printf("\nCustomer %d cannot be served by any vehicle.\n",
                   j + 1);
            exit(1);
        }
    }
}

int main(void) {
    srand((unsigned int)time(NULL));

    printf("PSO - ELECTRIC VEHICLE DELIVERY OPTIMIZATION\n");

    inputData();

    int initial[MAX_CUSTOMERS];

    for (int i = 0; i < CUSTOMERS; i++)
        initial[i] = -1;

    printf("\nPSO PARAMETERS\n");
    printf("Particles: %d\n", PARTICLES);
    printf("Iterations: %d\n", ITERATIONS);

    initializeSwarm();

    double initialEnergy = gBestFitness;

    printf("\nINITIAL FEASIBLE SOLUTION\n");
    displaySolution(gBest);

    printf("\nINITIAL BEST FITNESS: %.2f\n",
           gBestFitness);

    for (int iteration = 1;
         iteration <= ITERATIONS; iteration++) {

        for (int i = 0; i < PARTICLES; i++)
            updateParticle(i);

        if (iteration % 20 == 0) {
            printf("Iteration %d | Best Energy: %.2f\n",
                   iteration, gBestFitness);
        }
    }

    printf("\n========== OPTIMIZED GLOBAL BEST ==========\n");

    displaySolution(gBest);

    printf("\n========== ENERGY COMPARISON ==========\n");

    printf("Before Optimization: %.2f units\n",
           initialEnergy);

    printf("After Optimization: %.2f units\n",
           gBestFitness);

    if (initialEnergy > 0) {
        double saving =
            ((initialEnergy - gBestFitness) /
             initialEnergy) * 100.0;

        printf("Energy Saving: %.2f%%\n", saving);
    }

    printf("\nOptimization Completed Successfully.\n");

    return 0;
}
