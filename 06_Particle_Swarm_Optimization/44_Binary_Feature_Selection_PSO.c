
/*
A machine learning dataset contains 20 features. Some features are irrelevant or
redundant, which can reduce model efficiency.
Develop a PSO-based feature selection system to identify the most useful subset of
features.

Requirements:
    • Represent each particle using a binary vector of length 20.
    • 1 indicates selected feature and 0 indicates excluded feature.
    • Define fitness using classification accuracy and number of selected features.
    • Implement Binary PSO.
    • Compare classification performance using all features and selected features.

Expected output: Optimal feature subset and classification accuracy.
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define FEATURES 20
#define MAX 1000
#define PARTICLES 25
#define ITERATIONS 100
#define K 3

#define W 0.7
#define C1 1.5
#define C2 1.5

typedef struct {
    int position[FEATURES];
    int bestPosition[FEATURES];
    double velocity[FEATURES];
    double bestFitness;
} Particle;

double x[MAX][FEATURES];
int y[MAX];

int train[MAX], validation[MAX], test[MAX];
int trainCount, valCount, testCount;

double randomValue() {
    return (double)rand() / RAND_MAX;
}

int countFeatures(int mask[]) {
    int count = 0;
    for (int i = 0; i < FEATURES; i++)
        count += mask[i];
    return count;
}

void generateDataset(int n) {
    for (int i = 0; i < n; i++) {
        double sum = 0;

        for (int j = 0; j < FEATURES; j++) {
            x[i][j] = randomValue();

            if (j < 5)
                sum += x[i][j];
        }

        y[i] = (sum >= 2.5) ? 1 : 0;
    }
}

void splitDataset(int n) {
    int order[MAX];

    for (int i = 0; i < n; i++)
        order[i] = i;

    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = order[i];
        order[i] = order[j];
        order[j] = temp;
    }

    trainCount = (int)(n * 0.60);
    valCount = (int)(n * 0.20);
    testCount = n - trainCount - valCount;

    for (int i = 0; i < trainCount; i++)
        train[i] = order[i];

    for (int i = 0; i < valCount; i++)
        validation[i] = order[trainCount + i];

    for (int i = 0; i < testCount; i++)
        test[i] = order[trainCount + valCount + i];
}

double distance(int a, int b, int mask[]) {
    double sum = 0;
    int count = 0;

    for (int j = 0; j < FEATURES; j++) {
        if (mask[j] == 1) {
            double d = x[a][j] - x[b][j];
            sum += d * d;
            count++;
        }
    }

    if (count == 0)
        return 1e9;

    return sqrt(sum / count);
}

int predict(int sample, int mask[]) {
    double bestDist[K];
    int bestLabel[K];

    for (int i = 0; i < K; i++) {
        bestDist[i] = 1e9;
        bestLabel[i] = 0;
    }

    for (int i = 0; i < trainCount; i++) {
        int candidate = train[i];
        double d = distance(sample, candidate, mask);

        for (int j = 0; j < K; j++) {
            if (d < bestDist[j]) {
                for (int t = K - 1; t > j; t--) {
                    bestDist[t] = bestDist[t - 1];
                    bestLabel[t] = bestLabel[t - 1];
                }

                bestDist[j] = d;
                bestLabel[j] = y[candidate];
                break;
            }
        }
    }

    int votes0 = 0, votes1 = 0;

    for (int i = 0; i < K; i++) {
        if (bestLabel[i] == 1)
            votes1++;
        else
            votes0++;
    }

    return votes1 > votes0 ? 1 : 0;
}

double accuracy(int indices[], int count, int mask[]) {
    int correct = 0;

    for (int i = 0; i < count; i++) {
        int prediction = predict(indices[i], mask);

        if (prediction == y[indices[i]])
            correct++;
    }

    return (double)correct * 100 / count;
}

double fitness(int mask[]) {
    int selected = countFeatures(mask);

    if (selected == 0)
        return -1;

    double acc = accuracy(validation, valCount, mask);

    return (acc / 100.0)
           - 0.02 * ((double)selected / FEATURES);
}

double sigmoid(double value) {
    return 1.0 / (1.0 + exp(-value));
}

void initializeParticle(Particle *p) {
    for (int j = 0; j < FEATURES; j++) {
        p->position[j] = rand() % 2;
        p->velocity[j] = randomValue() - 0.5;
        p->bestPosition[j] = p->position[j];
    }

    if (countFeatures(p->position) == 0)
        p->position[rand() % FEATURES] = 1;

    for (int j = 0; j < FEATURES; j++)
        p->bestPosition[j] = p->position[j];

    p->bestFitness = fitness(p->position);
}

int main() {
    int n;
    int allFeatures[FEATURES];
    int globalBest[FEATURES];

    Particle swarm[PARTICLES];

    double globalBestFitness = -1e9;

    srand(42);

    printf("===== BINARY PSO FEATURE SELECTION =====\n");

    printf("Enter number of samples (30 to 1000): ");
    if (scanf("%d", &n) != 1 || n < 30 || n > MAX) {
        printf("Invalid number of samples.\n");
        return 1;
    }

    generateDataset(n);
    splitDataset(n);

    for (int j = 0; j < FEATURES; j++)
        allFeatures[j] = 1;

    double allAccuracy = accuracy(test, testCount, allFeatures);

    for (int i = 0; i < PARTICLES; i++) {
        initializeParticle(&swarm[i]);

        if (swarm[i].bestFitness > globalBestFitness) {
            globalBestFitness = swarm[i].bestFitness;

            for (int j = 0; j < FEATURES; j++)
                globalBest[j] = swarm[i].bestPosition[j];
        }
    }

    for (int iteration = 0; iteration < ITERATIONS; iteration++) {
        for (int i = 0; i < PARTICLES; i++) {

            for (int j = 0; j < FEATURES; j++) {
                double r1 = randomValue();
                double r2 = randomValue();

                swarm[i].velocity[j] =
                    W * swarm[i].velocity[j]
                    + C1 * r1 *
                    (swarm[i].bestPosition[j] - swarm[i].position[j])
                    + C2 * r2 *
                    (globalBest[j] - swarm[i].position[j]);

                if (swarm[i].velocity[j] > 6)
                    swarm[i].velocity[j] = 6;

                if (swarm[i].velocity[j] < -6)
                    swarm[i].velocity[j] = -6;

                double probability = sigmoid(swarm[i].velocity[j]);

                swarm[i].position[j] =
                    (randomValue() < probability) ? 1 : 0;
            }

            if (countFeatures(swarm[i].position) == 0)
                swarm[i].position[rand() % FEATURES] = 1;

            double currentFitness = fitness(swarm[i].position);

            if (currentFitness > swarm[i].bestFitness) {
                swarm[i].bestFitness = currentFitness;

                for (int j = 0; j < FEATURES; j++)
                    swarm[i].bestPosition[j] = swarm[i].position[j];
            }

            if (currentFitness > globalBestFitness) {
                globalBestFitness = currentFitness;

                for (int j = 0; j < FEATURES; j++)
                    globalBest[j] = swarm[i].position[j];
            }
        }
    }

    double selectedAccuracy = accuracy(test, testCount, globalBest);

    printf("\n========== OPTIMIZATION RESULT ==========\n");

    printf("Total samples             : %d\n", n);
    printf("Training samples          : %d\n", trainCount);
    printf("Validation samples        : %d\n", valCount);
    printf("Testing samples           : %d\n", testCount);

    printf("\nSelected Feature Subset:\n");

    for (int j = 0; j < FEATURES; j++) {
        if (globalBest[j] == 1)
            printf("F%d ", j + 1);
    }

    printf("\nNumber of selected features: %d / 20\n",
           countFeatures(globalBest));

    printf("\nAccuracy using all features      : %.2f%%\n",
           allAccuracy);

    printf("Accuracy using selected features: %.2f%%\n",
           selectedAccuracy);

    printf("Best fitness                     : %.4f\n",
           globalBestFitness);

    printf("\n=========================================\n");

    printf("Dataset generated automatically.\n");
    printf("F1-F5 contain class information.\n");
    printf("F6-F20 contain random irrelevant features.\n");

    return 0;
}
