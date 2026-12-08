
/*
A solar power plant wants to maximize electricity generation by selecting suitable tilt
angles for its solar panels.
Develop a PSO-based optimization system to determine the optimal tilt angle under
specified sunlight conditions.

Requirements:
    • Represent each particle as a candidate tilt angle.
    • Define fitness using estimated solar energy generation.
    • Set minimum and maximum tilt angle constraints.
    • Implement PSO.
    • Compare energy generation at the initial and optimized angles.

Expected output: Optimal solar panel tilt angle and maximum estimated energy
generation.
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PARTICLES 30
#define ITERATIONS 200
#define W 0.7
#define C1 1.5
#define C2 1.5
#define PI 3.14159265358979323846

typedef struct {
    double position;
    double velocity;
    double bestPosition;
    double bestFitness;
} Particle;

double random01() {
    return (double)rand() / RAND_MAX;
}

double clamp(double value, double minimum, double maximum) {
    if (value < minimum) return minimum;
    if (value > maximum) return maximum;
    return value;
}

double calculateEnergy(double tilt, double irradiance,
                       double area, double efficiency,
                       double sunElevation, double hours) {

    double sunZenith = 90.0 - sunElevation;
    double incidence = fabs(tilt - sunZenith);
    double factor = cos(incidence * PI / 180.0);

    if (factor < 0)
        factor = 0;

    return irradiance * area * efficiency * hours * factor;
}

int main() {
    Particle particles[PARTICLES];

    double irradiance, area, efficiency;
    double sunElevation, hours;
    double minTilt, maxTilt, initialTilt;

    double globalBestPosition;
    double globalBestFitness = -1.0;

    double initialEnergy, optimizedEnergy;

    int i, iteration;

    srand((unsigned int)time(NULL));

    printf("===== SOLAR PANEL TILT OPTIMIZATION USING PSO =====\n");

    printf("Enter direct sunlight intensity (W/m^2): ");
    scanf("%lf", &irradiance);

    printf("Enter solar panel area (m^2): ");
    scanf("%lf", &area);

    printf("Enter panel efficiency (percentage): ");
    scanf("%lf", &efficiency);

    printf("Enter sun elevation angle (0 to 90 degrees): ");
    scanf("%lf", &sunElevation);

    printf("Enter sunlight duration (hours): ");
    scanf("%lf", &hours);

    printf("Enter minimum allowed tilt angle: ");
    scanf("%lf", &minTilt);

    printf("Enter maximum allowed tilt angle: ");
    scanf("%lf", &maxTilt);

    printf("Enter initial panel tilt angle: ");
    scanf("%lf", &initialTilt);

    if (irradiance <= 0 || area <= 0 ||
        efficiency <= 0 || efficiency > 100 ||
        sunElevation < 0 || sunElevation > 90 ||
        hours <= 0 || minTilt < 0 ||
        maxTilt > 90 || maxTilt < minTilt ||
        initialTilt < minTilt || initialTilt > maxTilt) {

        printf("Invalid input values or angle limits.\n");
        return 1;
    }

    efficiency = efficiency / 100.0;

    initialEnergy = calculateEnergy(
        initialTilt, irradiance, area,
        efficiency, sunElevation, hours
    );

    for (i = 0; i < PARTICLES; i++) {

        particles[i].position =
            minTilt + random01() * (maxTilt - minTilt);

        particles[i].velocity =
            (random01() - 0.5) * (maxTilt - minTilt) * 0.2;

        particles[i].bestPosition = particles[i].position;

        particles[i].bestFitness = calculateEnergy(
            particles[i].position, irradiance,
            area, efficiency, sunElevation, hours
        );

        if (particles[i].bestFitness > globalBestFitness) {
            globalBestFitness = particles[i].bestFitness;
            globalBestPosition = particles[i].position;
        }
    }

    for (iteration = 0; iteration < ITERATIONS; iteration++) {

        for (i = 0; i < PARTICLES; i++) {

            double r1 = random01();
            double r2 = random01();

            particles[i].velocity =
                W * particles[i].velocity
                + C1 * r1 *
                (particles[i].bestPosition - particles[i].position)
                + C2 * r2 *
                (globalBestPosition - particles[i].position);

            particles[i].position += particles[i].velocity;

            particles[i].position = clamp(
                particles[i].position, minTilt, maxTilt
            );

            double fitness = calculateEnergy(
                particles[i].position, irradiance,
                area, efficiency, sunElevation, hours
            );

            if (fitness > particles[i].bestFitness) {
                particles[i].bestFitness = fitness;
                particles[i].bestPosition = particles[i].position;
            }

            if (fitness > globalBestFitness) {
                globalBestFitness = fitness;
                globalBestPosition = particles[i].position;
            }
        }
    }

    optimizedEnergy = calculateEnergy(
        globalBestPosition, irradiance,
        area, efficiency, sunElevation, hours
    );

    printf("\n========== OPTIMIZATION RESULT ==========\n");

    printf("Initial tilt angle        : %.2f degrees\n", initialTilt);
    printf("Initial energy generation: %.2f Wh\n", initialEnergy);

    printf("Optimal tilt angle        : %.2f degrees\n",
           globalBestPosition);

    printf("Maximum estimated energy : %.2f Wh\n",
           optimizedEnergy);

    printf("Energy improvement       : %.2f Wh\n",
           optimizedEnergy - initialEnergy);

    printf("=========================================\n");

    printf("Note: Assumes direct sunlight aligned with the panel's tilt direction and constant sunlight during the entered duration.\n");

    return 0;
}
