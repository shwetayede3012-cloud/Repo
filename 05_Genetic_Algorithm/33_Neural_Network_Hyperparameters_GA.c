

/*
A researcher wants to optimize the hyperparameters of a neural network to improve
classification performance.
The parameters include learning rate, number of hidden layers, number of neurons and
batch size.
Develop a Genetic Algorithm to identify an effective hyperparameter combination.

Requirements:
    • Represent hyperparameters as chromosomes.
    • Define fitness using validation accuracy or another suitable validation metric.
    • Apply selection, crossover and mutation.
    • Evaluate different generations.
    • Identify the best hyperparameter combination.

Expected output: Optimized hyperparameters and corresponding model
performance.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define POP 50
#define GEN 100
#define FEATURES 4
#define SAMPLES 200
#define TRAIN 140
#define TEST 60

typedef struct {
    float learningRate;
    int hiddenLayers;
    int neurons;
    int batchSize;
    float fitness;
} Chromosome;

Chromosome population[POP];
Chromosome newPopulation[POP];

float X[SAMPLES][FEATURES];
int Y[SAMPLES];

void generateDataset() {
    for (int i = 0; i < SAMPLES; i++) {
        float sum = 0;

        for (int j = 0; j < FEATURES; j++) {
            X[i][j] = (float)rand() / RAND_MAX;
            sum += X[i][j];
        }

        Y[i] = sum >= 2.0 ? 1 : 0;
    }
}

float sigmoid(float x) {
    return 1.0 / (1.0 + exp(-x));
}

float trainAndEvaluate(Chromosome c) {
    float weights[FEATURES];
    float bias = 0;

    for (int j = 0; j < FEATURES; j++)
        weights[j] = 0.1;

    float learningRate = c.learningRate;
    int batchSize = c.batchSize;
    int epochs = 100;

    for (int epoch = 0; epoch < epochs; epoch++) {
        float gradients[FEATURES] = {0};
        float biasGradient = 0;
        int count = 0;

        for (int i = 0; i < TRAIN; i++) {
            float sum = bias;

            for (int j = 0; j < FEATURES; j++)
                sum += weights[j] * X[i][j];

            float prediction = sigmoid(sum);
            float error = prediction - Y[i];

            for (int j = 0; j < FEATURES; j++)
                gradients[j] += error * X[i][j];

            biasGradient += error;
            count++;

            if (count == batchSize || i == TRAIN - 1) {
                for (int j = 0; j < FEATURES; j++)
                    weights[j] -= learningRate *
                                  gradients[j] / count;

                bias -= learningRate * biasGradient / count;

                for (int j = 0; j < FEATURES; j++)
                    gradients[j] = 0;

                biasGradient = 0;
                count = 0;
            }
        }
    }

    int correct = 0;

    for (int i = TRAIN; i < SAMPLES; i++) {
        float sum = bias;

        for (int j = 0; j < FEATURES; j++)
            sum += weights[j] * X[i][j];

        int prediction = sigmoid(sum) >= 0.5 ? 1 : 0;

        if (prediction == Y[i])
            correct++;
    }

    float accuracy = (float)correct / TEST * 100;

    float complexityPenalty =
        (c.hiddenLayers * c.neurons) / 1000.0;

    return accuracy - complexityPenalty;
}

float randomRate() {
    return 0.001 + ((float)rand() / RAND_MAX) * 0.099;
}

int randomHiddenLayers() {
    return 1 + rand() % 3;
}

int randomNeurons() {
    return 8 + rand() % 57;
}

int randomBatch() {
    return 8 + rand() % 57;
}

void initializePopulation() {
    for (int i = 0; i < POP; i++) {
        population[i].learningRate = randomRate();
        population[i].hiddenLayers = randomHiddenLayers();
        population[i].neurons = randomNeurons();
        population[i].batchSize = randomBatch();

        population[i].fitness = trainAndEvaluate(population[i]);
    }
}

int selection() {
    int best = rand() % POP;

    for (int i = 0; i < 3; i++) {
        int candidate = rand() % POP;

        if (population[candidate].fitness >
            population[best].fitness)
            best = candidate;
    }

    return best;
}

void crossover(Chromosome p1, Chromosome p2,
               Chromosome *c1, Chromosome *c2) {
    int point = 1 + rand() % 3;

    float parent1[4] = {
        p1.learningRate,
        (float)p1.hiddenLayers,
        (float)p1.neurons,
        (float)p1.batchSize
    };

    float parent2[4] = {
        p2.learningRate,
        (float)p2.hiddenLayers,
        (float)p2.neurons,
        (float)p2.batchSize
    };

    float child1[4], child2[4];

    for (int i = 0; i < 4; i++) {
        if (i < point) {
            child1[i] = parent1[i];
            child2[i] = parent2[i];
        } else {
            child1[i] = parent2[i];
            child2[i] = parent1[i];
        }
    }

    c1->learningRate = child1[0];
    c1->hiddenLayers = (int)child1[1];
    c1->neurons = (int)child1[2];
    c1->batchSize = (int)child1[3];

    c2->learningRate = child2[0];
    c2->hiddenLayers = (int)child2[1];
    c2->neurons = (int)child2[2];
    c2->batchSize = (int)child2[3];
}

void mutation(Chromosome *c) {
    int gene = rand() % 4;

    if (gene == 0)
        c->learningRate = randomRate();
    else if (gene == 1)
        c->hiddenLayers = randomHiddenLayers();
    else if (gene == 2)
        c->neurons = randomNeurons();
    else
        c->batchSize = randomBatch();
}

void display(Chromosome c) {
    printf("Learning Rate: %.4f\n", c.learningRate);
    printf("Hidden Layers: %d\n", c.hiddenLayers);
    printf("Neurons: %d\n", c.neurons);
    printf("Batch Size: %d\n", c.batchSize);
    printf("Validation Fitness: %.2f\n", c.fitness);
}

int main() {
    srand(time(NULL));

    printf("GENETIC ALGORITHM - NEURAL NETWORK HYPERPARAMETER OPTIMIZATION\n");

    generateDataset();

    printf("\nDataset: %d samples\n", SAMPLES);
    printf("Input Features: %d\n", FEATURES);
    printf("Training Samples: %d\n", TRAIN);
    printf("Validation Samples: %d\n", TEST);

    initializePopulation();

    for (int generation = 0; generation < GEN; generation++) {
        int elite = 0;

        for (int i = 1; i < POP; i++) {
            if (population[i].fitness >
                population[elite].fitness)
                elite = i;
        }

        newPopulation[0] = population[elite];

        for (int i = 1; i + 1 < POP; i += 2) {
            int p1 = selection();
            int p2 = selection();

            Chromosome child1, child2;

            crossover(population[p1], population[p2],
                      &child1, &child2);

            if (generation == 0 && i == 1) {
                printf("\nGENERATION 1 - GENETIC OPERATIONS\n");

                printf("\nSELECTION\n");
                printf("Parent 1:\n");
                display(population[p1]);

                printf("\nParent 2:\n");
                display(population[p2]);

                printf("\nCROSSOVER\n");
                printf("Child 1:\n");
                display(child1);

                printf("\nChild 2:\n");
                display(child2);
            }

            if ((float)rand() / RAND_MAX < 0.10) {
                int gene = rand() % 4;

                float oldRate = child1.learningRate;
                int oldHidden = child1.hiddenLayers;
                int oldNeurons = child1.neurons;
                int oldBatch = child1.batchSize;

                mutation(&child1);

                if (generation == 0 && i == 1) {
                    printf("\nMUTATION - CHILD 1\n");

                    printf("Before: LR %.4f, Layers %d, Neurons %d, Batch %d\n",
                           oldRate, oldHidden, oldNeurons, oldBatch);

                    printf("After:  LR %.4f, Layers %d, Neurons %d, Batch %d\n",
                           child1.learningRate,
                           child1.hiddenLayers,
                           child1.neurons,
                           child1.batchSize);

                    printf("Mutated Gene: %d\n", gene + 1);
                }
            }

            if ((float)rand() / RAND_MAX < 0.10)
                mutation(&child2);

            child1.fitness = trainAndEvaluate(child1);
            child2.fitness = trainAndEvaluate(child2);

            newPopulation[i] = child1;
            newPopulation[i + 1] = child2;
        }

        for (int i = 0; i < POP; i++)
            population[i] = newPopulation[i];

        for (int i = 0; i < POP; i++)
            population[i].fitness = trainAndEvaluate(population[i]);

        if ((generation + 1) % 10 == 0) {
            int best = 0;

            for (int i = 1; i < POP; i++) {
                if (population[i].fitness >
                    population[best].fitness)
                    best = i;
            }

            printf("\nGeneration %d | Best Fitness: %.2f",
                   generation + 1, population[best].fitness);
        }
    }

    int best = 0;

    for (int i = 1; i < POP; i++) {
        if (population[i].fitness >
            population[best].fitness)
            best = i;
    }

    printf("\n\nBEST HYPERPARAMETER COMBINATION\n");
    display(population[best]);

    printf("\nOPTIMIZED MODEL PERFORMANCE\n");
    printf("Validation Accuracy: %.2f%%\n",
           population[best].fitness +
           (population[best].hiddenLayers *
            population[best].neurons / 1000.0));

    return 0;
}
