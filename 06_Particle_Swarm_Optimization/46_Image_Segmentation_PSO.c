/*
A medical imaging application needs to segment an image into different regions based
on pixel intensity.
Develop a PSO-based image segmentation system to identify optimal intensity
thresholds.

Requirements:
    • Represent each particle as a set of image segmentation thresholds.
    • Define fitness using Otsu's between-class variance or another suitable
        segmentation objective.
    • Implement particle position and velocity updates.
    • Identify optimal thresholds.
    • Compare the original image and segmented image.

Expected output: Segmented image and optimal threshold values.
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define PARTICLES 30
#define ITERATIONS 100
#define MAX_PIXELS 1000000

#define W 0.7
#define C1 1.5
#define C2 1.5

typedef struct {
    double position[2];
    double velocity[2];
    double pBest[2];
    double bestFitness;
} Particle;

unsigned char image[MAX_PIXELS];
int histogram[256];
double probability[256];
double totalMean = 0;

double randomValue() {
    return (double)rand() / RAND_MAX;
}

void sortThresholds(double *a, double *b) {
    if (*a > *b) {
        double temp = *a;
        *a = *b;
        *b = temp;
    }
}

double calculateFitness(int t1, int t2) {
    if (t1 < 1 || t2 > 254 || t1 >= t2)
        return -1;

    double weight[3] = {0};
    double mean[3] = {0};
    double variance = 0;

    for (int i = 0; i <= t1; i++) {
        weight[0] += probability[i];
        mean[0] += probability[i] * i;
    }

    for (int i = t1 + 1; i <= t2; i++) {
        weight[1] += probability[i];
        mean[1] += probability[i] * i;
    }

    for (int i = t2 + 1; i < 256; i++) {
        weight[2] += probability[i];
        mean[2] += probability[i] * i;
    }

    for (int i = 0; i < 3; i++) {
        if (weight[i] > 0.0000000001) {
            double difference = mean[i] / weight[i] - totalMean;
            variance += weight[i] * difference * difference;
        }
    }

    return variance;
}

double sigmoid(double velocity) {
    return 1.0 / (1.0 + exp(-velocity));
}

int main() {
    Particle particles[PARTICLES];

    char filename[256];
    char output[512];
    char magic[3];

    int width, height, maxValue;
    int ch, totalPixels;

    double gBest[2];
    double gBestFitness = -1;

    printf("===== PSO IMAGE SEGMENTATION =====\n");

    printf("Enter PGM image filename (P2/P5): ");

    if (scanf("%255s", filename) != 1)
        return 1;

    FILE *file = fopen(filename, "rb");

    if (file == NULL) {
        printf("Unable to open image file.\n");
        return 1;
    }

    if (fscanf(file, "%2s", magic) != 1 ||
        (strcmp(magic, "P2") != 0 &&
         strcmp(magic, "P5") != 0)) {
        printf("Only PGM P2 and P5 images are supported.\n");
        fclose(file);
        return 1;
    }

    ch = fgetc(file);

    while (ch == '#') {
        while (ch != '\n' && ch != EOF)
            ch = fgetc(file);
        ch = fgetc(file);
    }

    if (ch != EOF)
        ungetc(ch, file);

    if (fscanf(file, "%d%d%d",
               &width, &height, &maxValue) != 3 ||
        width <= 0 || height <= 0 ||
        maxValue != 255 ||
        (long long)width * height > MAX_PIXELS) {

        printf("Invalid image. Use 8-bit PGM with max value 255.\n");
        fclose(file);
        return 1;
    }

    ch = fgetc(file);

    if (ch == EOF) {
        printf("Invalid image data.\n");
        fclose(file);
        return 1;
    }

    totalPixels = width * height;

    if (strcmp(magic, "P2") == 0) {
        for (int i = 0; i < totalPixels; i++) {
            int value;

            if (fscanf(file, "%d", &value) != 1 ||
                value < 0 || value > 255) {
                printf("Invalid pixel data.\n");
                fclose(file);
                return 1;
            }

            image[i] = (unsigned char)value;
        }
    } else {
        if (fread(image, 1, totalPixels, file)
            != (size_t)totalPixels) {
            printf("Incomplete image data.\n");
            fclose(file);
            return 1;
        }
    }

    fclose(file);

    for (int i = 0; i < totalPixels; i++)
        histogram[image[i]]++;

    for (int i = 0; i < 256; i++) {
        probability[i] =
            (double)histogram[i] / totalPixels;

        totalMean += i * probability[i];
    }

    srand(42);

    for (int i = 0; i < PARTICLES; i++) {
        particles[i].position[0] =
            20 + rand() % 200;

        particles[i].position[1] =
            particles[i].position[0] + 1 +
            rand() % (255 - (int)particles[i].position[0]);

        sortThresholds(
            &particles[i].position[0],
            &particles[i].position[1]
        );

        for (int j = 0; j < 2; j++) {
            particles[i].velocity[j] = 0;
            particles[i].pBest[j] =
                particles[i].position[j];
        }

        particles[i].bestFitness = calculateFitness(
            (int)particles[i].position[0],
            (int)particles[i].position[1]
        );

        if (particles[i].bestFitness > gBestFitness) {
            gBestFitness = particles[i].bestFitness;

            gBest[0] = particles[i].position[0];
            gBest[1] = particles[i].position[1];
        }
    }

    for (int iteration = 0;
         iteration < ITERATIONS; iteration++) {

        for (int i = 0; i < PARTICLES; i++) {

            for (int j = 0; j < 2; j++) {
                double r1 = randomValue();
                double r2 = randomValue();

                particles[i].velocity[j] =
                    W * particles[i].velocity[j]
                    + C1 * r1 *
                    (particles[i].pBest[j] -
                     particles[i].position[j])
                    + C2 * r2 *
                    (gBest[j] - particles[i].position[j]);

                particles[i].position[j] +=
                    particles[i].velocity[j];

                if (particles[i].position[j] < 1)
                    particles[i].position[j] = 1;

                if (particles[i].position[j] > 254)
                    particles[i].position[j] = 254;
            }

            sortThresholds(
                &particles[i].position[0],
                &particles[i].position[1]
            );

            if (particles[i].position[1] -
                particles[i].position[0] < 1) {

                if (particles[i].position[0] < 254)
                    particles[i].position[1] =
                        particles[i].position[0] + 1;
                else
                    particles[i].position[0] =
                        particles[i].position[1] - 1;
            }

            double currentFitness = calculateFitness(
                (int)particles[i].position[0],
                (int)particles[i].position[1]
            );

            if (currentFitness >
                particles[i].bestFitness) {

                particles[i].bestFitness = currentFitness;

                particles[i].pBest[0] =
                    particles[i].position[0];

                particles[i].pBest[1] =
                    particles[i].position[1];
            }

            if (currentFitness > gBestFitness) {
                gBestFitness = currentFitness;

                gBest[0] = particles[i].position[0];
                gBest[1] = particles[i].position[1];
            }
        }
    }

    int threshold1 = (int)gBest[0];
    int threshold2 = (int)gBest[1];

    snprintf(output, sizeof(output),
             "%s_segmented.pgm", filename);

    FILE *outFile = fopen(output, "wb");

    if (outFile == NULL) {
        printf("Unable to save segmented image.\n");
        return 1;
    }

    fprintf(outFile, "P5\n%d %d\n255\n",
            width, height);

    for (int i = 0; i < totalPixels; i++) {
        unsigned char pixel;

        if (image[i] <= threshold1)
            pixel = 0;
        else if (image[i] <= threshold2)
            pixel = 127;
        else
            pixel = 255;

        fputc(pixel, outFile);
    }

    fclose(outFile);

    printf("\n========== SEGMENTATION RESULT ==========\n");

    printf("Image dimensions       : %d x %d\n",
           width, height);

    printf("Optimal threshold 1    : %d\n", threshold1);

    printf("Optimal threshold 2    : %d\n", threshold2);

    printf("Otsu fitness           : %.6f\n",
           gBestFitness);

    printf("Segmented image saved  : %s\n", output);

    printf("\nOriginal image : %s\n", filename);
    printf("Segmented image: %s\n", output);

    printf("=========================================\n");

    return 0;
}
