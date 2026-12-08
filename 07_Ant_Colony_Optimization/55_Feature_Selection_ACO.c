
/*
A machine learning dataset contains 20 features. Some features are irrelevant or
redundant and increase the complexity of the classification model.
Develop an ACO-based feature selection system to identify an optimal subset of
features.

Requirements:
    • Represent features as nodes in a feature selection process.
    • Allow each ant to construct a candidate feature subset.
    • Define fitness using classification accuracy and number of selected features.
    • Update pheromone values based on solution quality.
    • Identify the best feature subset.
    • Compare classification performance using all features and selected features.

Expected output: Optimal feature subset and classification accuracy.
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define FEATURES 20
#define MAX_SAMPLES 200
#define ANTS 30
#define ITERATIONS 100
#define K 3

#define ALPHA 1.0
#define RHO 0.3
#define Q 1.0

int samples, trainCount, testCount;

double X[MAX_SAMPLES][FEATURES];
int y[MAX_SAMPLES];

double trainX[MAX_SAMPLES][FEATURES];
double testX[MAX_SAMPLES][FEATURES];

int trainY[MAX_SAMPLES];
int testY[MAX_SAMPLES];

double pheromone[FEATURES];

int bestSubset[FEATURES];
int bestCount = 0;

double bestFitness = -1.0;

/* Generate random number between 0 and 1 */
double random01(void) {
    return (double)rand() / ((double)RAND_MAX + 1.0);
}

/* Shuffle dataset indices */
void shuffle(int a[], int n) {
    int i;

    for (i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);

        int temp = a[i];
        a[i] = a[j];
        a[j] = temp;
    }
}

/* Divide dataset into training and testing sets */
int splitDataset(void) {
    int idx0[MAX_SAMPLES], idx1[MAX_SAMPLES];
    int n0 = 0, n1 = 0, i, j;

    for (i = 0; i < samples; i++) {
        if (y[i] == 0)
            idx0[n0++] = i;
        else if (y[i] == 1)
            idx1[n1++] = i;
        else
            return 0;
    }

    if (n0 < 2 || n1 < 2)
        return 0;

    shuffle(idx0, n0);
    shuffle(idx1, n1);

    trainCount = 0;
    testCount = 0;

    /* Class 0 */
    for (i = 0; i < n0; i++) {
        int p = idx0[i];

        if (i < (int)(0.7 * n0)) {
            for (j = 0; j < FEATURES; j++)
                trainX[trainCount][j] = X[p][j];

            trainY[trainCount++] = 0;
        } else {
            for (j = 0; j < FEATURES; j++)
                testX[testCount][j] = X[p][j];

            testY[testCount++] = 0;
        }
    }

    /* Class 1 */
    for (i = 0; i < n1; i++) {
        int p = idx1[i];

        if (i < (int)(0.7 * n1)) {
            for (j = 0; j < FEATURES; j++)
                trainX[trainCount][j] = X[p][j];

            trainY[trainCount++] = 1;
        } else {
            for (j = 0; j < FEATURES; j++)
                testX[testCount][j] = X[p][j];

            testY[testCount++] = 1;
        }
    }

    return trainCount > 0 && testCount > 0;
}

/* Normalize feature values using training data */
void normalizeData(void) {
    int f, i;

    for (f = 0; f < FEATURES; f++) {
        double min = trainX[0][f];
        double max = trainX[0][f];

        for (i = 1; i < trainCount; i++) {
            if (trainX[i][f] < min)
                min = trainX[i][f];

            if (trainX[i][f] > max)
                max = trainX[i][f];
        }

        for (i = 0; i < trainCount; i++) {
            trainX[i][f] =
                (max == min) ? 0.0 :
                (trainX[i][f] - min) / (max - min);
        }

        for (i = 0; i < testCount; i++) {
            testX[i][f] =
                (max == min) ? 0.0 :
                (testX[i][f] - min) / (max - min);
        }
    }
}

/* KNN classification */
int predictKNN(const double row[FEATURES],
               const int subset[FEATURES]) {

    double bestDist[K];
    int bestLabel[K];

    int i, j, s, used = 0;
    int neighbors = trainCount < K ? trainCount : K;

    for (i = 0; i < K; i++) {
        bestDist[i] = 1e100;
        bestLabel[i] = 0;
    }

    for (i = 0; i < trainCount; i++) {
        double d2 = 0.0;

        for (j = 0; j < FEATURES; j++) {
            if (subset[j]) {
                double diff = row[j] - trainX[i][j];
                d2 += diff * diff;
            }
        }

        for (s = 0; s < neighbors; s++) {
            if (d2 < bestDist[s]) {
                int t;

                for (t = neighbors - 1; t > s; t--) {
                    bestDist[t] = bestDist[t - 1];
                    bestLabel[t] = bestLabel[t - 1];
                }

                bestDist[s] = d2;
                bestLabel[s] = trainY[i];
                break;
            }
        }
    }

    for (i = 0; i < neighbors; i++)
        used += bestLabel[i];

    return (used > neighbors / 2) ? 1 : 0;
}

/* Calculate classification accuracy */
double accuracy(const int subset[FEATURES]) {
    int correct = 0, i;

    for (i = 0; i < testCount; i++) {
        if (predictKNN(testX[i], subset) == testY[i])
            correct++;
    }

    return 100.0 * correct / testCount;
}

/* Count selected features */
int countFeatures(const int subset[FEATURES]) {
    int i, count = 0;

    for (i = 0; i < FEATURES; i++)
        count += subset[i];

    return count;
}

/* Fitness calculation */
double evaluate(const int subset[FEATURES],
                double *accOut) {

    int count = countFeatures(subset);

    double acc = accuracy(subset);

    *accOut = acc;

    return 0.90 * (acc / 100.0)
           + 0.10 * (1.0 - (double)count / FEATURES);
}

int main(void) {
    int i, j, iteration;

    int allFeatures[FEATURES];

    double allAccuracy;

    srand((unsigned int)time(NULL));

    printf("===== ACO FEATURE SELECTION =====\n");

    printf("Enter number of dataset records (10-%d): ",
           MAX_SAMPLES);

    if (scanf("%d", &samples) != 1 ||
        samples < 10 || samples > MAX_SAMPLES) {

        printf("Invalid number of records.\n");
        return 1;
    }

    printf("\nEnter 20 feature values followed by class label");
    printf(" (0 or 1) for each record.\n\n");

    /* Dataset input */
    for (i = 0; i < samples; i++) {
        printf("Record %d: ", i + 1);

        for (j = 0; j < FEATURES; j++) {
            if (scanf("%lf", &X[i][j]) != 1) {
                printf("Invalid feature value.\n");
                return 1;
            }
        }

        if (scanf("%d", &y[i]) != 1 ||
            (y[i] != 0 && y[i] != 1)) {

            printf("Class label must be 0 or 1.\n");
            return 1;
        }
    }

    if (!splitDataset()) {
        printf("Need at least two records of each class.\n");
        return 1;
    }

    normalizeData();

    /* Initialize pheromone */
    for (i = 0; i < FEATURES; i++) {
        allFeatures[i] = 1;
        pheromone[i] = 1.0;
    }

    /* Accuracy using all features */
    allAccuracy = accuracy(allFeatures);

    printf("\nTraining records: %d", trainCount);
    printf("\nTesting records: %d\n", testCount);

    printf("KNN classifier: K = %d\n", K);

    printf("\nAccuracy using all 20 features: %.2f%%\n",
           allAccuracy);

    /* ACO iterations */
    for (iteration = 0;
         iteration < ITERATIONS;
         iteration++) {

        int solutions[ANTS][FEATURES];
        double fitnesses[ANTS];

        int a;

        /* Each ant creates a feature subset */
        for (a = 0; a < ANTS; a++) {
            double acc;
            int count;

            for (j = 0; j < FEATURES; j++) {
                double probability =
                    pheromone[j] / (pheromone[j] + 1.0);

                solutions[a][j] =
                    (random01() < probability) ? 1 : 0;
            }

            count = countFeatures(solutions[a]);

            /* At least one feature must be selected */
            if (count == 0)
                solutions[a][rand() % FEATURES] = 1;

            fitnesses[a] = evaluate(solutions[a], &acc);

            /* Store best subset */
            if (fitnesses[a] > bestFitness) {
                bestFitness = fitnesses[a];

                bestCount = countFeatures(solutions[a]);

                for (j = 0; j < FEATURES; j++)
                    bestSubset[j] = solutions[a][j];
            }
        }

        /* Pheromone evaporation */
        for (j = 0; j < FEATURES; j++) {
            pheromone[j] *= (1.0 - RHO);

            if (pheromone[j] < 0.01)
                pheromone[j] = 0.01;
        }

        /* Pheromone deposition */
        for (a = 0; a < ANTS; a++) {
            double deposit =
                Q * fitnesses[a] / ANTS;

            for (j = 0; j < FEATURES; j++) {
                if (solutions[a][j])
                    pheromone[j] += deposit;
            }
        }

        if ((iteration + 1) % 20 == 0) {
            printf("Iteration %3d | Best fitness = %.4f"
                   " | Selected features = %d\n",
                   iteration + 1, bestFitness, bestCount);
        }
    }

    /* Final results */
    {
        double selectedAccuracy = accuracy(bestSubset);

        printf("\n========== FEATURE SELECTION RESULT ==========\n");

        printf("Selected feature numbers: ");

        for (i = 0; i < FEATURES; i++) {
            if (bestSubset[i])
                printf("F%d ", i + 1);
        }

        printf("\nNumber of selected features: %d out of %d\n",
               bestCount, FEATURES);

        printf("\n========== CLASSIFICATION COMPARISON =========\n");

        printf("All features (20):      %.2f%% accuracy\n",
               allAccuracy);

        printf("Selected features (%d): %.2f%% accuracy\n",
               bestCount, selectedAccuracy);

        printf("===============================================\n");
    }

    return 0;
}
