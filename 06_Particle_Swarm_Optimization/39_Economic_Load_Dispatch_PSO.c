
/*
A power generation company operates five generators with different generation
capacities and operating costs.
The company must generate a specified amount of electricity while minimizing the total
generation cost.
Develop a PSO-based economic load dispatch optimization system.

Requirements:
    • Represent each particle as the power output of five generators.
    • Define fitness using the total generation cost.
    • Consider minimum and maximum generator capacities.
    • Ensure total generation meets the required electricity demand.
    • Implement PSO velocity and position updates.
    • Display the optimal power distribution and generation cost.

Expected output: Minimum-cost power generation schedule.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_GENERATORS 20
#define PARTICLES 40
#define ITERATIONS 300

#define W 0.7
#define C1 1.5
#define C2 1.5

#define EPSILON 0.000001

typedef struct {
    double position[MAX_GENERATORS];
    double velocity[MAX_GENERATORS];
    double pBest[MAX_GENERATORS];
    double fitness;
    double pBestFitness;
} Particle;

int N;

double minPower[MAX_GENERATORS];
double maxPower[MAX_GENERATORS];

double a[MAX_GENERATORS];
double b[MAX_GENERATORS];
double c[MAX_GENERATORS];

double demand;

double gBest[MAX_GENERATORS];
double gBestFitness = 1e100;

Particle swarm[PARTICLES];

double randomValue(void) {
    return (double)rand() / RAND_MAX;
}

double calculateCost(const double power[]) {
    double total = 0.0;

    for (int i = 0; i < N; i++) {
        total += a[i] * power[i] * power[i]
               + b[i] * power[i]
               + c[i];
    }

    return total;
}

int repairPosition(double power[]) {
    double total = 0.0;

    for (int i = 0; i < N; i++) {
        if (power[i] < minPower[i])
            power[i] = minPower[i];

        if (power[i] > maxPower[i])
            power[i] = maxPower[i];

        total += power[i];
    }

    double difference = demand - total;

    if (fabs(difference) <= EPSILON)
        return 1;

    double available = 0.0;

    if (difference > 0.0) {
        for (int i = 0; i < N; i++)
            available += maxPower[i] - power[i];

        if (available + EPSILON < difference)
            return 0;

        for (int i = 0; i < N; i++) {
            double capacity = maxPower[i] - power[i];

            if (available > 0.0)
                power[i] += difference * capacity / available;
        }
    }
    else {
        difference = -difference;

        for (int i = 0; i < N; i++)
            available += power[i] - minPower[i];

        if (available + EPSILON < difference)
            return 0;

        for (int i = 0; i < N; i++) {
            double reducible = power[i] - minPower[i];

            if (available > 0.0)
                power[i] -= difference * reducible / available;
        }
    }

    double correctedTotal = 0.0;

    for (int i = 0; i < N; i++)
        correctedTotal += power[i];

    double remaining = demand - correctedTotal;

    for (int i = 0; i < N; i++) {
        if (remaining > EPSILON) {
            double change = fmin(remaining,
                                 maxPower[i] - power[i]);

            power[i] += change;
            remaining -= change;
        }
        else if (remaining < -EPSILON) {
            double change = fmin(-remaining,
                                 power[i] - minPower[i]);

            power[i] -= change;
            remaining += change;
        }
    }

    correctedTotal = 0.0;

    for (int i = 0; i < N; i++)
        correctedTotal += power[i];

    return fabs(correctedTotal - demand) <= 0.00001;
}

void initializeParticle(Particle *p) {
    for (int i = 0; i < N; i++) {
        p->position[i] =
            minPower[i] +
            randomValue() * (maxPower[i] - minPower[i]);

        p->velocity[i] =
            -10.0 + randomValue() * 20.0;
    }

    repairPosition(p->position);

    p->fitness = calculateCost(p->position);
    p->pBestFitness = p->fitness;

    for (int i = 0; i < N; i++)
        p->pBest[i] = p->position[i];
}

void updateParticle(Particle *p) {
    for (int i = 0; i < N; i++) {
        double r1 = randomValue();
        double r2 = randomValue();

        p->velocity[i] =
            W * p->velocity[i]
            + C1 * r1 * (p->pBest[i] - p->position[i])
            + C2 * r2 * (gBest[i] - p->position[i]);

        double velocityLimit =
            fmax(1.0, (maxPower[i] - minPower[i]) * 0.2);

        if (p->velocity[i] > velocityLimit)
            p->velocity[i] = velocityLimit;

        if (p->velocity[i] < -velocityLimit)
            p->velocity[i] = -velocityLimit;

        p->position[i] += p->velocity[i];
    }

    if (!repairPosition(p->position))
        return;

    p->fitness = calculateCost(p->position);

    if (p->fitness < p->pBestFitness) {
        p->pBestFitness = p->fitness;

        for (int i = 0; i < N; i++)
            p->pBest[i] = p->position[i];
    }

    if (p->fitness < gBestFitness) {
        gBestFitness = p->fitness;

        for (int i = 0; i < N; i++)
            gBest[i] = p->position[i];
    }
}

void displaySchedule(const double power[]) {
    double totalGeneration = 0.0;

    printf("\nGENERATOR-WISE POWER GENERATION\n");

    for (int i = 0; i < N; i++) {
        printf("\nGenerator %d\n", i + 1);
        printf("Power Generated : %.2f MW\n", power[i]);
        printf("Minimum Capacity: %.2f MW\n", minPower[i]);
        printf("Maximum Capacity: %.2f MW\n", maxPower[i]);

        totalGeneration += power[i];
    }

    printf("\nTotal Generation: %.2f MW\n", totalGeneration);
    printf("Required Demand : %.2f MW\n", demand);
    printf("Total Generation Cost: %.2f\n",
           calculateCost(power));
}

int main(void) {
    double totalMin = 0.0;
    double totalMax = 0.0;

    double initialBest[MAX_GENERATORS];
    double initialCost;

    srand((unsigned int)time(NULL));

    printf("PSO - ECONOMIC LOAD DISPATCH\n");
    printf("----------------------------\n");

    printf("Enter number of generators (1-%d): ",
           MAX_GENERATORS);

    if (scanf("%d", &N) != 1 ||
        N < 1 || N > MAX_GENERATORS) {
        printf("Invalid number of generators!\n");
        return 1;
    }

    printf("Enter required electricity demand (MW): ");

    if (scanf("%lf", &demand) != 1 || demand < 0.0) {
        printf("Invalid electricity demand!\n");
        return 1;
    }

    for (int i = 0; i < N; i++) {
        printf("\nGENERATOR %d\n", i + 1);

        printf("Enter minimum and maximum power capacity (MW): ");

        if (scanf("%lf %lf",
                  &minPower[i], &maxPower[i]) != 2 ||
            minPower[i] < 0.0 ||
            maxPower[i] < minPower[i]) {
            printf("Invalid generator capacity!\n");
            return 1;
        }

        printf("Enter cost coefficients a, b and c: ");

        if (scanf("%lf %lf %lf",
                  &a[i], &b[i], &c[i]) != 3 ||
            a[i] < 0.0 || b[i] < 0.0 || c[i] < 0.0) {
            printf("Invalid cost coefficients!\n");
            return 1;
        }

        totalMin += minPower[i];
        totalMax += maxPower[i];
    }

    if (demand < totalMin - EPSILON ||
        demand > totalMax + EPSILON) {
        printf("\nDemand cannot be satisfied!\n");
        printf("Minimum possible generation: %.2f MW\n",
               totalMin);
        printf("Maximum possible generation: %.2f MW\n",
               totalMax);
        return 1;
    }

    printf("\nInitializing PSO particles...\n");

    for (int i = 0; i < PARTICLES; i++) {
        initializeParticle(&swarm[i]);

        if (swarm[i].fitness < gBestFitness) {
            gBestFitness = swarm[i].fitness;

            for (int j = 0; j < N; j++)
                gBest[j] = swarm[i].position[j];
        }
    }

    initialCost = gBestFitness;

    for (int i = 0; i < N; i++)
        initialBest[i] = gBest[i];

    printf("\nINITIAL GENERATION SCHEDULE\n");
    displaySchedule(initialBest);

    printf("\nStarting PSO Optimization...\n");

    printf("\nPSO Parameters:\n");
    printf("Particles: %d\n", PARTICLES);
    printf("Iterations: %d\n", ITERATIONS);
    printf("Inertia Weight: %.2f\n", W);
    printf("Cognitive Constant: %.2f\n", C1);
    printf("Social Constant: %.2f\n", C2);

    for (int iteration = 1;
         iteration <= ITERATIONS; iteration++) {

        for (int i = 0; i < PARTICLES; i++)
            updateParticle(&swarm[i]);

        if (iteration % 20 == 0) {
            printf("Iteration %3d | Best Cost = %.2f\n",
                   iteration, gBestFitness);
        }
    }

    printf("\n========== OPTIMAL GENERATION SCHEDULE ==========\n");
    displaySchedule(gBest);

    printf("\n========== COST COMPARISON ==========\n");
    printf("Initial Generation Cost : %.2f\n", initialCost);
    printf("Optimized Generation Cost: %.2f\n",
           gBestFitness);

    printf("\nOptimization Completed Successfully!\n");

    return 0;
}
