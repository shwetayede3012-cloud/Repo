
/*
A medical imaging application needs to segment an image into multiple regions based
on pixel intensity.
Develop an ACO-based image segmentation system to identify suitable intensity
thresholds.

Requirements:
    • Represent candidate threshold combinations as solutions.
    • Define fitness using segmentation quality.
    • Allow ants to construct threshold combinations.
    • Update pheromone values based on segmentation performance.
    • Display the original and segmented images.
    • Compare segmentation results.

Expected output: Segmented image with optimized threshold values.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define BINS 256
#define ANTS 30
#define ITERATIONS 100

#define ALPHA 1.0
#define BETA 1.0
#define RHO 0.4
#define Q 1.0

double pheromone1[BINS], pheromone2[BINS];
unsigned long long hist[BINS];

unsigned char *pixels;

int width, height, maxValue;

int bestT1 = -1, bestT2 = -1;
double bestFitness = -1.0;

double random01(void) {
    return (double)rand() / ((double)RAND_MAX + 1.0);
}

/* Read PGM tokens and skip comments */
int readToken(FILE *fp, char *buf, size_t size) {
    int ch;
    size_t i = 0;

    do {
        ch = fgetc(fp);

        if (ch == '#') {
            while (ch != '\n' && ch != EOF)
                ch = fgetc(fp);
        }

    } while (ch != EOF &&
             (ch == ' ' || ch == '\t' ||
              ch == '\n' || ch == '\r' || ch == '\f'));

    if (ch == EOF)
        return 0;

    do {
        if (i + 1 < size)
            buf[i++] = (char)ch;

        ch = fgetc(fp);

    } while (ch != EOF && ch != '#' &&
             ch != ' ' && ch != '\t' &&
             ch != '\n' && ch != '\r' && ch != '\f');

    if (ch == '#') {
        while (ch != '\n' && ch != EOF)
            ch = fgetc(fp);
    }

    buf[i] = '\0';

    return 1;
}

/* Load ASCII PGM image */
int loadPGM(const char *filename) {
    FILE *fp = fopen(filename, "r");
    char tok[128];
    long count;
    int i;

    if (!fp) {
        printf("Cannot open image file.\n");
        return 0;
    }

    if (!readToken(fp, tok, sizeof(tok)) ||
        strcmp(tok, "P2") != 0) {

        printf("Please use ASCII PGM format (P2).\n");
        fclose(fp);
        return 0;
    }

    if (!readToken(fp, tok, sizeof(tok))) {
        fclose(fp);
        return 0;
    }

    width = atoi(tok);

    if (!readToken(fp, tok, sizeof(tok))) {
        fclose(fp);
        return 0;
    }

    height = atoi(tok);

    if (!readToken(fp, tok, sizeof(tok))) {
        fclose(fp);
        return 0;
    }

    maxValue = atoi(tok);

    if (width <= 0 || height <= 0 ||
        maxValue <= 0 || maxValue > 255 ||
        (long)width * height > 10000000L) {

        printf("Invalid image dimensions or intensity range.\n");
        fclose(fp);
        return 0;
    }

    count = (long)width * height;

    pixels = (unsigned char *)malloc((size_t)count);

    if (!pixels) {
        printf("Memory allocation failed.\n");
        fclose(fp);
        return 0;
    }

    memset(hist, 0, sizeof(hist));

    for (i = 0; i < count; i++) {
        int v;

        if (!readToken(fp, tok, sizeof(tok))) {
            printf("Not enough pixel values in image.\n");
            free(pixels);
            pixels = NULL;
            fclose(fp);
            return 0;
        }

        v = atoi(tok);

        if (v < 0 || v > maxValue) {
            printf("Invalid pixel intensity.\n");
            free(pixels);
            pixels = NULL;
            fclose(fp);
            return 0;
        }

        pixels[i] =
            (unsigned char)((v * 255 + maxValue / 2) / maxValue);

        hist[pixels[i]]++;
    }

    fclose(fp);

    return 1;
}

/* Calculate normalized multi-level Otsu fitness */
double evaluateThresholds(int t1, int t2) {
    unsigned long long count[3] = {0, 0, 0};

    long double sum[3] = {0.0L, 0.0L, 0.0L};

    long double totalSum = 0.0L;
    long double totalPixels = (long double)width * height;

    long double globalMean;
    long double between = 0.0L;
    long double totalVariance = 0.0L;

    int i, k;

    for (i = 0; i < BINS; i++) {
        int region = (i <= t1) ? 0 :
                     (i <= t2 ? 1 : 2);

        count[region] += hist[i];

        sum[region] += (long double)i * hist[i];

        totalSum += (long double)i * hist[i];
    }

    if (count[0] == 0 ||
        count[1] == 0 ||
        count[2] == 0)
        return 0.0;

    globalMean = totalSum / totalPixels;

    for (k = 0; k < 3; k++) {
        long double mean = sum[k] / count[k];

        long double diff = mean - globalMean;

        between += (long double)count[k] * diff * diff;
    }

    for (i = 0; i < BINS; i++) {
        long double diff = (long double)i - globalMean;

        totalVariance += (long double)hist[i] * diff * diff;
    }

    if (totalVariance <= 0.0L)
        return 0.0;

    return (double)(between / totalVariance);
}

/* Roulette wheel threshold selection */
int rouletteSelect(double weights[], int start, int end) {
    double total = 0.0;
    double pick, cumulative = 0.0;

    int i;

    for (i = start; i <= end; i++)
        total += weights[i];

    if (total <= 0.0)
        return start + rand() % (end - start + 1);

    pick = random01() * total;

    for (i = start; i <= end; i++) {
        cumulative += weights[i];

        if (pick <= cumulative)
            return i;
    }

    return end;
}

/* Save segmented PGM image */
void saveSegmented(const char *filename, int t1, int t2) {
    FILE *fp = fopen(filename, "w");

    unsigned long long count[3] = {0, 0, 0};

    long double sum[3] = {0.0L, 0.0L, 0.0L};

    double mean[3];

    int i, k;
    long total = (long)width * height;

    if (!fp) {
        printf("Could not create output image.\n");
        return;
    }

    /* Calculate mean intensity of each region */
    for (i = 0; i < total; i++) {
        int v = pixels[i];

        int region = (v <= t1) ? 0 :
                     (v <= t2 ? 1 : 2);

        count[region]++;
        sum[region] += v;
    }

    for (k = 0; k < 3; k++) {
        mean[k] = count[k] ?
            (double)(sum[k] / count[k]) : 0.0;
    }

    fprintf(fp, "P2\n");
    fprintf(fp, "# ACO segmented image\n");
    fprintf(fp, "%d %d\n", width, height);
    fprintf(fp, "255\n");

    /* Write segmented pixels */
    for (i = 0; i < total; i++) {
        int v = pixels[i];

        int region = (v <= t1) ? 0 :
                     (v <= t2 ? 1 : 2);

        fprintf(fp, "%d", (int)(mean[region] + 0.5));

        if ((i + 1) % width == 0)
            fprintf(fp, "\n");
        else
            fprintf(fp, " ");
    }

    fclose(fp);

    printf("\nSegmented image saved as: %s\n", filename);

    printf("Region pixel counts:\n");
    printf("Region 1: %llu\n", count[0]);
    printf("Region 2: %llu\n", count[1]);
    printf("Region 3: %llu\n", count[2]);

    printf("\nRegion mean intensities:\n");
    printf("Region 1: %.1f\n", mean[0]);
    printf("Region 2: %.1f\n", mean[1]);
    printf("Region 3: %.1f\n", mean[2]);
}

int main(void) {
    char inputFile[256];
    char outputFile[256];

    int iteration, ant, i;

    double referenceFitness;

    srand((unsigned int)time(NULL));

    printf("===== ACO MEDICAL IMAGE SEGMENTATION =====\n");

    printf("Enter input PGM image filename: ");

    if (scanf("%255s", inputFile) != 1)
        return 1;

    printf("Enter output image filename: ");

    if (scanf("%255s", outputFile) != 1)
        return 1;

    if (!loadPGM(inputFile))
        return 1;

    printf("\nImage loaded: %d x %d pixels\n",
           width, height);

    printf("Number of regions: 3\n");

    /* Initialize pheromone */
    for (i = 0; i < BINS; i++) {
        pheromone1[i] = 1.0;
        pheromone2[i] = 1.0;
    }

    /* Main ACO algorithm */
    for (iteration = 0;
         iteration < ITERATIONS;
         iteration++) {

        int antT1[ANTS];
        int antT2[ANTS];

        double antFitness[ANTS];

        double weights1[BINS] = {0};
        double weights2[BINS] = {0};

        /* Calculate selection weights */
        for (i = 1; i < 255; i++) {
            weights1[i] =
                pow(pheromone1[i], ALPHA) * pow(1.0, BETA);

            weights2[i] =
                pow(pheromone2[i], ALPHA) * pow(1.0, BETA);
        }

        /* Each ant selects two thresholds */
        for (ant = 0; ant < ANTS; ant++) {
            int t1, t2;

            t1 = rouletteSelect(weights1, 1, 253);

            t2 = rouletteSelect(weights2, t1 + 1, 254);

            antT1[ant] = t1;
            antT2[ant] = t2;

            antFitness[ant] =
                evaluateThresholds(t1, t2);

            if (antFitness[ant] > bestFitness) {
                bestFitness = antFitness[ant];

                bestT1 = t1;
                bestT2 = t2;
            }
        }

        /* Pheromone evaporation */
        for (i = 1; i < 255; i++) {
            pheromone1[i] *= (1.0 - RHO);
            pheromone2[i] *= (1.0 - RHO);

            if (pheromone1[i] < 0.000001)
                pheromone1[i] = 0.000001;

            if (pheromone2[i] < 0.000001)
                pheromone2[i] = 0.000001;
        }

        /* Pheromone deposition */
        for (ant = 0; ant < ANTS; ant++) {
            double deposit = Q * antFitness[ant];

            pheromone1[antT1[ant]] += deposit;
            pheromone2[antT2[ant]] += deposit;
        }

        if ((iteration + 1) % 20 == 0) {
            printf("Iteration %3d | Best quality = %.4f\n",
                   iteration + 1, bestFitness);
        }
    }

    if (bestT1 < 0 || bestFitness <= 0.0) {
        printf("\nCould not find valid thresholds.\n");
        free(pixels);
        return 0;
    }

    /* Compare with fixed reference thresholds */
    referenceFitness = evaluateThresholds(85, 170);

    printf("\n========== SEGMENTATION RESULTS ==========\n");

    printf("Optimized Threshold T1: %d\n", bestT1);
    printf("Optimized Threshold T2: %d\n", bestT2);

    printf("Optimized Otsu Quality: %.4f (%.2f%%)\n",
           bestFitness, bestFitness * 100.0);

    printf("Reference Thresholds (85,170) Quality: %.4f (%.2f%%)\n",
           referenceFitness, referenceFitness * 100.0);

    saveSegmented(outputFile, bestT1, bestT2);

    printf("\nOriginal image: %s\n", inputFile);

    printf("Segmented image: %s\n", outputFile);

    printf("\nOpen both PGM files in an image viewer to compare.\n");

    printf("==========================================\n");

    free(pixels);

    return 0;
}
