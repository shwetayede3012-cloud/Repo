
/*
A smart city has four interconnected traffic signals. Each signal controls traffic moving
in different directions. Traffic density varies throughout the day, resulting in different
vehicle waiting times.
Develop a PSO-based optimization system to determine the optimal green signal
duration for each traffic signal to minimize the average waiting time of vehicles.

Requirements:
    • Represent each particle as a set of green signal durations.
    • Initialize particle positions and velocities randomly.
    • Define a fitness function based on average vehicle waiting time.
    • Implement personal best (pBest) and global best (gBest).
    • Update particle velocity and position using PSO equations.
    • Apply minimum and maximum signal duration constraints.
    • Plot the fitness improvement over iterations.

Expected output: Optimized traffic signal timings and minimum average waiting time.
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SIGNALS 4
#define PARTICLES 30
#define ITERATIONS 100

#define MIN_GREEN 10.0
#define MAX_GREEN 60.0
#define TOTAL_GREEN 120.0

#define W 0.7
#define C1 1.5
#define C2 1.5

typedef struct {
    double position[SIGNALS];
    double velocity[SIGNALS];
    double pBest[SIGNALS];
    double pBestFitness;
    double fitness;
} Particle;

Particle swarm[PARTICLES];

double traffic[SIGNALS];
double gBest[SIGNALS];
double gBestFitness = -1.0;
double history[ITERATIONS];

double randomValue(void) {
    return (double)rand() / RAND_MAX;
}

double clamp(double value, double low, double high) {
    if (value < low)
        return low;

    if (value > high)
        return high;

    return value;
}

void repairPosition(double position[]) {
    double low = -200.0;
    double high = 200.0;

    for (int iteration = 0; iteration < 100; iteration++) {
        double lambda = (low + high) / 2.0;
        double sum = 0.0;

        for (int i = 0; i < SIGNALS; i++) {
            sum += clamp(position[i] + lambda,
                         MIN_GREEN, MAX_GREEN);
        }

        if (sum < TOTAL_GREEN)
            low = lambda;
        else
            high = lambda;
    }

    double lambda = (low + high) / 2.0;

    for (int i = 0; i < SIGNALS; i++)
        position[i] = clamp(position[i] + lambda,
                            MIN_GREEN, MAX_GREEN);

    double sum = 0.0;

    for (int i = 0; i < SIGNALS; i++)
        sum += position[i];

    double difference = TOTAL_GREEN - sum;

    for (int i = 0; i < SIGNALS && fabs(difference) > 1e-9; i++) {
        double room;

        if (difference > 0)
            room = MAX_GREEN - position[i];
        else
            room = position[i] - MIN_GREEN;

        double change = copysign(
            fmin(fabs(difference), room), difference
        );

        position[i] += change;
        difference -= change;
    }
}

double waitingTime(const double green[]) {
    double totalTraffic = 0.0;
    double weightedWaiting = 0.0;

    for (int i = 0; i < SIGNALS; i++) {
        double redTime = 120.0 - green[i];
        double averageWait = redTime / 2.0;

        weightedWaiting += traffic[i] * averageWait;
        totalTraffic += traffic[i];
    }

    return weightedWaiting / totalTraffic;
}

double calculateFitness(const double green[]) {
    double wait = waitingTime(green);

    return 1.0 / (1.0 + wait);
}

void initializeSwarm(void) {
    for (int i = 0; i < PARTICLES; i++) {
        for (int j = 0; j < SIGNALS; j++) {
            swarm[i].position[j] =
                MIN_GREEN + randomValue() *
                (MAX_GREEN - MIN_GREEN);

            swarm[i].velocity[j] =
                -5.0 + randomValue() * 10.0;
        }

        repairPosition(swarm[i].position);

        for (int j = 0; j < SIGNALS; j++)
            swarm[i].pBest[j] = swarm[i].position[j];

        swarm[i].fitness =
            calculateFitness(swarm[i].position);

        swarm[i].pBestFitness = swarm[i].fitness;

        if (swarm[i].fitness > gBestFitness) {
            gBestFitness = swarm[i].fitness;

            for (int j = 0; j < SIGNALS; j++)
                gBest[j] = swarm[i].position[j];
        }
    }
}

void updateParticle(int index) {
    for (int j = 0; j < SIGNALS; j++) {
        double r1 = randomValue();
        double r2 = randomValue();

        swarm[index].velocity[j] =
            W * swarm[index].velocity[j]
            + C1 * r1 *
            (swarm[index].pBest[j] -
             swarm[index].position[j])
            + C2 * r2 *
            (gBest[j] - swarm[index].position[j]);

        swarm[index].velocity[j] =
            clamp(swarm[index].velocity[j], -10.0, 10.0);

        swarm[index].position[j] +=
            swarm[index].velocity[j];
    }

    repairPosition(swarm[index].position);

    swarm[index].fitness =
        calculateFitness(swarm[index].position);

    if (swarm[index].fitness > swarm[index].pBestFitness) {
        swarm[index].pBestFitness =
            swarm[index].fitness;

        for (int j = 0; j < SIGNALS; j++)
            swarm[index].pBest[j] =
                swarm[index].position[j];
    }

    if (swarm[index].fitness > gBestFitness) {
        gBestFitness = swarm[index].fitness;

        for (int j = 0; j < SIGNALS; j++)
            gBest[j] = swarm[index].position[j];
    }
}

void displayTimings(const double green[]) {
    for (int i = 0; i < SIGNALS; i++) {
        printf("Signal %d: %.2f seconds\n",
               i + 1, green[i]);
    }
}

void displayGraph(void) {
    printf("\nFITNESS IMPROVEMENT GRAPH\n\n");

    for (int i = 0; i < ITERATIONS; i += 5) {
        int bars = (int)(history[i] * 10000);

        printf("Iteration %3d | ", i + 1);

        for (int j = 0; j < bars; j++)
            printf("*");

        printf(" %.5f\n", history[i]);
    }
}

int main(void) {
    srand(42);

    printf("PSO - TRAFFIC SIGNAL OPTIMIZATION\n");

    printf("\nEnter traffic density for four signals:\n");

    for (int i = 0; i < SIGNALS; i++) {
        printf("Signal %d (vehicles): ", i + 1);

        if (scanf("%lf", &traffic[i]) != 1 ||
            traffic[i] <= 0.0) {
            printf("Invalid traffic density.\n");
            return 1;
        }
    }

    printf("\nPSO PARAMETERS\n");
    printf("Particles: %d\n", PARTICLES);
    printf("Iterations: %d\n", ITERATIONS);
    printf("Minimum Green Time: %.0f seconds\n", MIN_GREEN);
    printf("Maximum Green Time: %.0f seconds\n", MAX_GREEN);
    printf("Total Green Time: %.0f seconds\n", TOTAL_GREEN);

    initializeSwarm();

    double initialWaiting = waitingTime(gBest);

    printf("\nINITIAL GLOBAL BEST (gBest)\n");
    displayTimings(gBest);

    printf("Average Waiting Time: %.2f seconds\n",
           initialWaiting);

    for (int iteration = 0;
         iteration < ITERATIONS; iteration++) {

        for (int i = 0; i < PARTICLES; i++)
            updateParticle(i);

        history[iteration] = gBestFitness;
    }

    printf("\nFINAL GLOBAL BEST (gBest)\n");
    displayTimings(gBest);

    printf("\nOPTIMIZATION RESULT\n");

    printf("Initial Average Waiting Time: %.2f seconds\n",
           initialWaiting);

    printf("Minimum Average Waiting Time: %.2f seconds\n",
           waitingTime(gBest));

    printf("Best Fitness: %.5f\n", gBestFitness);

    printf("\nTOTAL GREEN TIME: %.2f seconds\n",
           gBest[0] + gBest[1] + gBest[2] + gBest[3]);

    displayGraph();

    printf("\nOptimization Completed Successfully.\n");

    return 0;
}
