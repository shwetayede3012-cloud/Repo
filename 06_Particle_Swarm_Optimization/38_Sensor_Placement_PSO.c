
/*
A wireless sensor network must monitor a geographical area using a limited number of
sensors. Each sensor has a fixed sensing radius, and the objective is to maximize the
geographical area covered by the sensors.
Develop a PSO-based sensor placement system.

Requirements:
    • Represent each particle as the coordinates of sensor nodes.
    • Initialize particle positions randomly.
    • Define fitness using percentage of area covered.
    • Implement pBest and gBest.
    • Apply boundary constraints to sensor positions.
    • Display the optimized sensor positions and coverage area.

Expected output: Optimal sensor locations and maximum coverage percentage.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SENSORS 50
#define MAX_PARTICLES 50
#define MAX_ITERATIONS 500
#define MAX_GRID 100

#define W 0.7
#define C1 1.5
#define C2 1.5

typedef struct {
    double position[MAX_SENSORS][2];
    double velocity[MAX_SENSORS][2];
    double pBest[MAX_SENSORS][2];
    double fitness;
    double pBestFitness;
} Particle;

Particle swarm[MAX_PARTICLES];

double gBest[MAX_SENSORS][2];
double gBestFitness = -1.0;
double history[MAX_ITERATIONS];

int sensorCount, particleCount, iterationCount, gridSize;

double areaWidth, areaHeight, sensingRadius;

double randomValue(void) {
    return (double)rand() / (double)RAND_MAX;
}

void applyBoundary(double *x, double *y) {
    if (*x < 0.0)
        *x = 0.0;

    if (*x > areaWidth)
        *x = areaWidth;

    if (*y < 0.0)
        *y = 0.0;

    if (*y > areaHeight)
        *y = areaHeight;
}

double calculateCoverage(double position[MAX_SENSORS][2]) {
    int coveredPoints = 0;
    int totalPoints = gridSize * gridSize;

    double radiusSquared = sensingRadius * sensingRadius;

    for (int i = 0; i < gridSize; i++) {
        for (int j = 0; j < gridSize; j++) {

            double px = (i + 0.5) * areaWidth / gridSize;
            double py = (j + 0.5) * areaHeight / gridSize;

            int covered = 0;

            for (int k = 0; k < sensorCount; k++) {

                double dx = px - position[k][0];
                double dy = py - position[k][1];

                if (dx * dx + dy * dy <= radiusSquared) {
                    covered = 1;
                    break;
                }
            }

            if (covered)
                coveredPoints++;
        }
    }

    return (double)coveredPoints * 100.0 / totalPoints;
}

void copyPositions(double destination[MAX_SENSORS][2],
                   double source[MAX_SENSORS][2]) {

    for (int i = 0; i < sensorCount; i++) {
        destination[i][0] = source[i][0];
        destination[i][1] = source[i][1];
    }
}

void initializeSwarm(double *initialCoverage) {
    double bestInitial = -1.0;

    for (int i = 0; i < particleCount; i++) {

        for (int j = 0; j < sensorCount; j++) {

            swarm[i].position[j][0] =
                randomValue() * areaWidth;

            swarm[i].position[j][1] =
                randomValue() * areaHeight;

            swarm[i].velocity[j][0] =
                (randomValue() - 0.5) * areaWidth * 0.1;

            swarm[i].velocity[j][1] =
                (randomValue() - 0.5) * areaHeight * 0.1;
        }

        swarm[i].fitness =
            calculateCoverage(swarm[i].position);

        swarm[i].pBestFitness =
            swarm[i].fitness;

        copyPositions(swarm[i].pBest,
                      swarm[i].position);

        if (swarm[i].fitness > bestInitial) {

            bestInitial = swarm[i].fitness;

            copyPositions(gBest,
                          swarm[i].position);
        }
    }

    *initialCoverage = bestInitial;
}

void updateParticle(int index) {

    double maxVelocityX = areaWidth * 0.1;
    double maxVelocityY = areaHeight * 0.1;

    for (int j = 0; j < sensorCount; j++) {

        for (int d = 0; d < 2; d++) {

            double r1 = randomValue();
            double r2 = randomValue();

            double personalBest =
                swarm[index].pBest[j][d];

            double globalBest =
                gBest[j][d];

            swarm[index].velocity[j][d] =
                W * swarm[index].velocity[j][d]
                + C1 * r1 *
                (personalBest -
                 swarm[index].position[j][d])
                + C2 * r2 *
                (globalBest -
                 swarm[index].position[j][d]);

            double limit =
                (d == 0) ? maxVelocityX : maxVelocityY;

            if (swarm[index].velocity[j][d] > limit)
                swarm[index].velocity[j][d] = limit;

            if (swarm[index].velocity[j][d] < -limit)
                swarm[index].velocity[j][d] = -limit;

            swarm[index].position[j][d] +=
                swarm[index].velocity[j][d];
        }

        applyBoundary(
            &swarm[index].position[j][0],
            &swarm[index].position[j][1]
        );
    }

    swarm[index].fitness =
        calculateCoverage(swarm[index].position);

    if (swarm[index].fitness >
        swarm[index].pBestFitness) {

        swarm[index].pBestFitness =
            swarm[index].fitness;

        copyPositions(swarm[index].pBest,
                      swarm[index].position);
    }

    if (swarm[index].fitness > gBestFitness) {

        gBestFitness = swarm[index].fitness;

        copyPositions(gBest,
                      swarm[index].position);
    }
}

void displayPositions(double position[MAX_SENSORS][2]) {

    printf("\nSENSOR POSITIONS\n");

    for (int i = 0; i < sensorCount; i++) {

        printf("Sensor %d: X = %.2f, Y = %.2f\n",
               i + 1,
               position[i][0],
               position[i][1]);
    }
}

void displayGraph(void) {

    printf("\nCOVERAGE IMPROVEMENT GRAPH\n\n");

    for (int i = 0; i < iterationCount; i += 5) {

        int bars = (int)(history[i] / 2.0);

        printf("Iteration %3d | ", i + 1);

        for (int j = 0; j < bars; j++)
            printf("*");

        printf(" %.2f%%\n", history[i]);
    }

    if ((iterationCount - 1) % 5 != 0) {

        int i = iterationCount - 1;
        int bars = (int)(history[i] / 2.0);

        printf("Iteration %3d | ", i + 1);

        for (int j = 0; j < bars; j++)
            printf("*");

        printf(" %.2f%%\n", history[i]);
    }
}

int main(void) {

    double initialCoverage;

    srand((unsigned int)time(NULL));

    printf("PSO - WIRELESS SENSOR NETWORK PLACEMENT\n");

    printf("\nEnter area width: ");

    if (scanf("%lf", &areaWidth) != 1 ||
        areaWidth <= 0.0) {

        printf("Invalid area width.\n");
        return 1;
    }

    printf("Enter area height: ");

    if (scanf("%lf", &areaHeight) != 1 ||
        areaHeight <= 0.0) {

        printf("Invalid area height.\n");
        return 1;
    }

    printf("Enter number of sensors (1-%d): ", MAX_SENSORS);

    if (scanf("%d", &sensorCount) != 1 ||
        sensorCount < 1 ||
        sensorCount > MAX_SENSORS) {

        printf("Invalid number of sensors.\n");
        return 1;
    }

    printf("Enter sensing radius: ");

    if (scanf("%lf", &sensingRadius) != 1 ||
        sensingRadius <= 0.0) {

        printf("Invalid sensing radius.\n");
        return 1;
    }

    printf("Enter number of particles (1-%d): ", MAX_PARTICLES);

    if (scanf("%d", &particleCount) != 1 ||
        particleCount < 1 ||
        particleCount > MAX_PARTICLES) {

        printf("Invalid number of particles.\n");
        return 1;
    }

    printf("Enter number of iterations (1-%d): ", MAX_ITERATIONS);

    if (scanf("%d", &iterationCount) != 1 ||
        iterationCount < 1 ||
        iterationCount > MAX_ITERATIONS) {

        printf("Invalid number of iterations.\n");
        return 1;
    }

    printf("Enter grid resolution (10-%d): ", MAX_GRID);

    if (scanf("%d", &gridSize) != 1 ||
        gridSize < 10 ||
        gridSize > MAX_GRID) {

        printf("Invalid grid resolution.\n");
        return 1;
    }

    printf("\nPSO - WIRELESS SENSOR NETWORK PLACEMENT\n");

    printf("Area: %.2f x %.2f units\n",
           areaWidth, areaHeight);

    printf("Sensors: %d\n", sensorCount);

    printf("Sensing Radius: %.2f units\n",
           sensingRadius);

    printf("Particles: %d\n", particleCount);

    printf("Iterations: %d\n", iterationCount);

    printf("Grid Resolution: %d x %d\n",
           gridSize, gridSize);

    initializeSwarm(&initialCoverage);

    gBestFitness = initialCoverage;

    printf("\nINITIAL GLOBAL BEST (gBest)\n");

    displayPositions(gBest);

    printf("Initial Coverage: %.2f%%\n",
           initialCoverage);

    for (int iteration = 0;
         iteration < iterationCount;
         iteration++) {

        for (int i = 0; i < particleCount; i++)
            updateParticle(i);

        history[iteration] = gBestFitness;

        if ((iteration + 1) % 20 == 0 ||
            iteration == iterationCount - 1) {

            printf("Iteration %d | Best Coverage: %.2f%%\n",
                   iteration + 1,
                   gBestFitness);
        }
    }

    printf("\nFINAL OPTIMIZED SENSOR PLACEMENT\n");

    displayPositions(gBest);

    double coveredArea =
        gBestFitness / 100.0 * areaWidth * areaHeight;

    double totalArea = areaWidth * areaHeight;

    printf("\nFINAL COVERAGE RESULT\n");

    printf("Initial Coverage: %.2f%%\n",
           initialCoverage);

    printf("Maximum Coverage: %.2f%%\n",
           gBestFitness);

    printf("Covered Area: %.2f square units\n",
           coveredArea);

    printf("Uncovered Area: %.2f square units\n",
           totalArea - coveredArea);

    displayGraph();

    return 0;
}
