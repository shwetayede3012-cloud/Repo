
/*
A machine learning dataset contains 20 input features. Some features are irrelevant or
redundant, and using all features may increase computational complexity.
Develop a Genetic Algorithm to identify an optimal subset of features that maximizes
classification accuracy while minimizing the number of selected features.

Requirements:
    • Represent each chromosome using a binary string of length 20.
    • 1 indicates selected feature and 0 indicates excluded feature.
    • Define fitness using classification accuracy and feature count.
    • Apply selection, crossover and mutation.
    • Compare model performance using all features and selected features.

Expected output: Optimal feature subset and classification performance.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FEATURES 20
#define SAMPLES 200
#define POP 100
#define GEN 100

#define TRAIN 140
#define TEST 60

#define CLASSES 2

int data[SAMPLES][FEATURES];
int labels[SAMPLES];

int population[POP][FEATURES];
int newPopulation[POP][FEATURES];

float fitness[POP];

void generateDataset() {
    for (int i = 0; i < SAMPLES; i++) {
        int score = 0;

        for (int j = 0; j < FEATURES; j++) {
            data[i][j] = rand() % 2;

            if (j < 5)
                score += data[i][j];
        }

        labels[i] = score >= 3 ? 1 : 0;
    }
}

int predict(int sample, int chromosome) {
    int score = 0;

    for (int j = 0; j < FEATURES; j++) {
        if (population[chromosome][j] == 1 &&
            j < 5 && data[sample][j] == 1)
            score++;
    }

    int selectedUseful = 0;

    for (int j = 0; j < 5; j++) {
        if (population[chromosome][j] == 1)
            selectedUseful++;
    }

    if (selectedUseful == 0)
        return 0;

    return score * 2 >= selectedUseful ? 1 : 0;
}

float accuracy(int chromosome) {
    int correct = 0;

    for (int i = TRAIN; i < SAMPLES; i++) {
        if (predict(i, chromosome) == labels[i])
            correct++;
    }

    return (float)correct / TEST * 100;
}

int featureCount(int chromosome[]) {
    int count = 0;

    for (int i = 0; i < FEATURES; i++)
        count += chromosome[i];

    return count;
}

float evaluate(int chromosome[]) {
    int count = featureCount(chromosome);

    if (count == 0)
        return 0;

    int correct = 0;

    for (int i = TRAIN; i < SAMPLES; i++) {
        int score = 0;
        int useful = 0;

        for (int j = 0; j < 5; j++) {
            if (chromosome[j] == 1) {
                useful++;

                if (data[i][j] == 1)
                    score++;
            }
        }

        int prediction = 0;

        if (useful > 0 && score * 2 >= useful)
            prediction = 1;

        if (prediction == labels[i])
            correct++;
    }

    float acc = (float)correct / TEST * 100;
    float featurePenalty = (float)count / FEATURES;

    return 0.8 * (acc / 100.0) +
           0.2 * (1.0 - featurePenalty);
}

int selection() {
    int best = rand() % POP;

    for (int i = 0; i < 3; i++) {
        int candidate = rand() % POP;

        if (fitness[candidate] > fitness[best])
            best = candidate;
    }

    return best;
}

void crossover(int p1[], int p2[], int c1[], int c2[]) {
    int point = 1 + rand() % (FEATURES - 1);

    for (int i = 0; i < FEATURES; i++) {
        if (i < point) {
            c1[i] = p1[i];
            c2[i] = p2[i];
        } else {
            c1[i] = p2[i];
            c2[i] = p1[i];
        }
    }
}

void mutation(int chromosome[]) {
    int position = rand() % FEATURES;
    chromosome[position] = 1 - chromosome[position];
}

void printChromosome(int chromosome[]) {
    for (int i = 0; i < FEATURES; i++)
        printf("%d", chromosome[i]);

    printf("\n");
}

float allFeatureAccuracy() {
    int correct = 0;

    for (int i = TRAIN; i < SAMPLES; i++) {
        int score = 0;

        for (int j = 0; j < 5; j++)
            score += data[i][j];

        int prediction = score >= 3 ? 1 : 0;

        if (prediction == labels[i])
            correct++;
    }

    return (float)correct / TEST * 100;
}

int main() {
    srand(time(NULL));

    printf("GENETIC ALGORITHM - FEATURE SELECTION\n");

    generateDataset();

    printf("\nDataset: %d samples, %d features\n",
           SAMPLES, FEATURES);

    printf("Training samples: %d\n", TRAIN);
    printf("Testing samples: %d\n", TEST);

    for (int i = 0; i < POP; i++) {
        for (int j = 0; j < FEATURES; j++)
            population[i][j] = rand() % 2;

        if (featureCount(population[i]) == 0)
            population[i][rand() % FEATURES] = 1;

        fitness[i] = evaluate(population[i]);
    }

    printf("\nALL FEATURES MODEL ACCURACY: %.2f%%\n",
           allFeatureAccuracy());

    for (int generation = 0; generation < GEN; generation++) {
        int elite = 0;

        for (int i = 1; i < POP; i++) {
            if (fitness[i] > fitness[elite])
                elite = i;
        }

        for (int j = 0; j < FEATURES; j++)
            newPopulation[0][j] = population[elite][j];

        for (int i = 1; i + 1 < POP; i += 2) {
            int p1 = selection();
            int p2 = selection();

            int child1[FEATURES], child2[FEATURES];

            crossover(population[p1], population[p2],
                      child1, child2);

            if (generation == 0 && i == 1) {
                printf("\nGENERATION 1 - GENETIC OPERATIONS\n");

                printf("\nSELECTION\n");
                printf("Parent 1: ");
                printChromosome(population[p1]);

                printf("Parent 2: ");
                printChromosome(population[p2]);

                printf("\nCROSSOVER\n");
                printf("Child 1: ");
                printChromosome(child1);

                printf("Child 2: ");
                printChromosome(child2);
            }

            if ((float)rand() / RAND_MAX < 0.10) {
                int position = rand() % FEATURES;
                int oldValue = child1[position];

                mutation(child1);

                if (generation == 0 && i == 1) {
                    printf("\nMUTATION - CHILD 1\n");
                    printf("Feature changed: %d\n", position + 1);
                    printf("Old value: %d\n", oldValue);
                    printf("New value: %d\n", child1[position]);

                    printf("After mutation: ");
                    printChromosome(child1);
                }
            }

            if ((float)rand() / RAND_MAX < 0.10)
                mutation(child2);

            if (featureCount(child1) == 0)
                child1[rand() % FEATURES] = 1;

            if (featureCount(child2) == 0)
                child2[rand() % FEATURES] = 1;

            for (int j = 0; j < FEATURES; j++) {
                newPopulation[i][j] = child1[j];
                newPopulation[i + 1][j] = child2[j];
            }
        }

        for (int i = 0; i < POP; i++) {
            for (int j = 0; j < FEATURES; j++)
                population[i][j] = newPopulation[i][j];

            fitness[i] = evaluate(population[i]);
        }

        if ((generation + 1) % 20 == 0) {
            int best = 0;

            for (int i = 1; i < POP; i++) {
                if (fitness[i] > fitness[best])
                    best = i;
            }

            printf("\nGeneration %d | Fitness: %.4f | Features: %d",
                   generation + 1, fitness[best],
                   featureCount(population[best]));
        }
    }

    int best = 0;

    for (int i = 1; i < POP; i++) {
        if (fitness[i] > fitness[best])
            best = i;
    }

    printf("\n\nOPTIMAL FEATURE SUBSET\n");

    printf("Chromosome: ");
    printChromosome(population[best]);

    printf("\nSelected Features:\n");

    for (int i = 0; i < FEATURES; i++) {
        if (population[best][i] == 1)
            printf("Feature %d\n", i + 1);
    }

    printf("\nTotal Selected Features: %d / %d\n",
           featureCount(population[best]), FEATURES);

    printf("\nMODEL PERFORMANCE COMPARISON\n");

    printf("All Features Accuracy: %.2f%%\n",
           allFeatureAccuracy());

    printf("Selected Features Accuracy: %.2f%%\n",
           accuracy(best));

    printf("Features Before Selection: %d\n", FEATURES);

    printf("Features After Selection: %d\n",
           featureCount(population[best]));

    printf("Feature Reduction: %.2f%%\n",
           (1.0 - (float)featureCount(population[best]) /
            FEATURES) * 100);

    return 0;
}
