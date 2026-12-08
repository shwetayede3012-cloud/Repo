
/*
A municipality supplies water to five residential areas through a network of pipelines
and pumps. Each area has a different water demand, and pumping water incurs energy
costs.
Develop a PSO-based optimization system to minimize pumping energy while satisfying
the water demand of all residential areas.

Requirements:
    • Represent particles as water flow allocations.
    • Define fitness using total pumping energy.
    • Consider pipeline capacity constraints.
    • Ensure minimum water demand is satisfied.
    • Display the optimized water distribution.

Expected output: Energy-efficient water distribution plan.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define AREAS 5
#define PARTICLES 40
#define ITERATIONS 300

#define W 0.7
#define C1 1.5
#define C2 1.5

#define EPSILON 0.000001

typedef struct {
    double position[AREAS];
    double velocity[AREAS];
    double pBest[AREAS];
    double fitness;
    double pBestFitness;
} Particle;

Particle swarm[PARTICLES];

double demand[AREAS];
double capacity[AREAS];
double energyCost[AREAS];

double gBest[AREAS];
double gBestFitness = 1e100;

double randomValue(void) {
    return (double)rand() / RAND_MAX;
}

double calculateEnergy(const double flow[]) {
    double totalEnergy = 0.0;

    for (int i = 0; i < AREAS; i++) {
        totalEnergy += flow[i] * energyCost[i];
    }

    return totalEnergy;
}

int repairPosition(double flow[]) {
    double total = 0.0;
    double minimumTotal = 0.0;
    double maximumTotal = 0.0;

    for (int i = 0; i < AREAS; i++) {
        if (flow[i] < demand[i])
            flow[i] = demand[i];

        if (flow[i] > capacity[i])
            flow[i] = capacity[i];

        total += flow[i];
        minimumTotal += demand[i];
        maximumTotal += capacity[i];
    }

    if (minimumTotal > maximumTotal + EPSILON)
        return 0;

    for (int i = 0; i < AREAS; i++) {
        if (flow[i] < demand[i] - EPSILON ||
            flow[i] > capacity[i] + EPSILON)
            return 0;
    }

    return 1;
}

void initializeParticle(Particle *p) {
    for (int i = 0; i < AREAS; i++) {
        p->position[i] =
            demand[i] +
            randomValue() * (capacity[i] - demand[i]);

        p->velocity[i] =
            -5.0 + randomValue() * 10.0;
    }

    repairPosition(p->position);

    p->fitness = calculateEnergy(p->position);
    p->pBestFitness = p->fitness;

    for (int i = 0; i < AREAS; i++)
        p->pBest[i] = p->position[i];
}

void updateParticle(Particle *p) {
    double newPosition[AREAS];

    for (int i = 0; i < AREAS; i++) {
        double r1 = randomValue();
        double r2 = randomValue();

        p->velocity[i] =
            W * p->velocity[i]
            + C1 * r1 * (p->pBest[i] - p->position[i])
            + C2 * r2 * (gBest[i] - p->position[i]);

        double velocityLimit =
            fmax(1.0, (capacity[i] - demand[i]) * 0.2);

        if (p->velocity[i] > velocityLimit)
            p->velocity[i] = velocityLimit;

        if (p->velocity[i] < -velocityLimit)
            p->velocity[i] = -velocityLimit;

        newPosition[i] =
            p->position[i] + p->velocity[i];
    }

    if (!repairPosition(newPosition))
        return;

    for (int i = 0; i < AREAS; i++)
        p->position[i] = newPosition[i];

    p->fitness = calculateEnergy(p->position);

    if (p->fitness < p->pBestFitness) {
        p->pBestFitness = p->fitness;

        for (int i = 0; i < AREAS; i++)
            p->pBest[i] = p->position[i];
    }

    if (p->fitness < gBestFitness) {
        gBestFitness = p->fitness;

        for (int i = 0; i < AREAS; i++)
            gBest[i] = p->position[i];
    }
}

void displayDistribution(const double flow[]) {
    double totalWater = 0.0;
    double totalEnergy = 0.0;

    printf("\nAREA-WISE WATER DISTRIBUTION\n");
    printf("-----------------------------------------------\n");
    printf("Area\tDemand\tFlow\tCapacity\tEnergy\n");

    for (int i = 0; i < AREAS; i++) {
        double energy = flow[i] * energyCost[i];

        printf("%d\t%.2f\t%.2f\t%.2f\t\t%.2f\n",
               i + 1,
               demand[i],
               flow[i],
               capacity[i],
               energy);

        totalWater += flow[i];
        totalEnergy += energy;
    }

    printf("-----------------------------------------------\n");
    printf("Total Water Supplied: %.2f\n", totalWater);
    printf("Total Pumping Energy: %.2f\n", totalEnergy);
}

int main(void) {
    double initialFlow[AREAS];
    double initialEnergy;

    srand((unsigned int)time(NULL));

    printf("PSO - MUNICIPAL WATER DISTRIBUTION OPTIMIZATION\n");
    printf("------------------------------------------------\n");

    printf("\nEnter water demand, pipeline capacity and energy cost for each area.\n");

    for (int i = 0; i < AREAS; i++) {
        printf("\nRESIDENTIAL AREA %d\n", i + 1);

        printf("Enter minimum water demand: ");

        if (scanf("%lf", &demand[i]) != 1 ||
            demand[i] < 0.0) {
            printf("Invalid water demand!\n");
            return 1;
        }

        printf("Enter pipeline capacity: ");

        if (scanf("%lf", &capacity[i]) != 1 ||
            capacity[i] < demand[i]) {
            printf("Capacity must be greater than or equal to demand!\n");
            return 1;
        }

        printf("Enter pumping energy cost per unit: ");

        if (scanf("%lf", &energyCost[i]) != 1 ||
            energyCost[i] < 0.0) {
            printf("Invalid energy cost!\n");
            return 1;
        }
    }

    printf("\nInitializing PSO particles...\n");

    for (int i = 0; i < PARTICLES; i++) {
        initializeParticle(&swarm[i]);

        if (swarm[i].fitness < gBestFitness) {
            gBestFitness = swarm[i].fitness;

            for (int j = 0; j < AREAS; j++)
                gBest[j] = swarm[i].position[j];
        }
    }

    for (int i = 0; i < AREAS; i++)
        initialFlow[i] = gBest[i];

    initialEnergy = gBestFitness;

    printf("\nINITIAL WATER DISTRIBUTION\n");
    displayDistribution(initialFlow);

    printf("\nStarting PSO optimization...\n");

    printf("\nParticles: %d\n", PARTICLES);
    printf("Iterations: %d\n", ITERATIONS);
    printf("Inertia Weight: %.2f\n", W);
    printf("Cognitive Constant: %.2f\n", C1);
    printf("Social Constant: %.2f\n", C2);

    for (int iteration = 1;
         iteration <= ITERATIONS; iteration++) {

        for (int i = 0; i < PARTICLES; i++)
            updateParticle(&swarm[i]);

        if (iteration % 20 == 0) {
            printf("Iteration %3d | Minimum Energy = %.2f\n",
                   iteration, gBestFitness);
        }
    }

    printf("\n========== OPTIMIZED WATER DISTRIBUTION ==========\n");

    displayDistribution(gBest);

    printf("\n========== ENERGY COMPARISON ==========\n");

    printf("Initial Pumping Energy: %.2f\n",
           initialEnergy);

    printf("Optimized Pumping Energy: %.2f\n",
           gBestFitness);

    printf("\nDEMAND SATISFACTION CHECK\n");

    for (int i = 0; i < AREAS; i++) {
        if (gBest[i] >= demand[i] - EPSILON &&
            gBest[i] <= capacity[i] + EPSILON) {
            printf("Area %d: Demand satisfied\n", i + 1);
        }
        else {
            printf("Area %d: Constraint violation\n", i + 1);
        }
    }

    printf("\nWater distribution optimization completed!\n");

    return 0;
}
