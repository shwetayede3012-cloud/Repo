
/*
A researcher wants to improve the classification accuracy of a neural network by
optimizing its hyperparameters.
The parameters include learning rate, number of hidden neurons, batch size and
number of hidden layers.
Develop a PSO-based hyperparameter optimization system.

Requirements:
    • Represent each particle as a hyperparameter combination.
    • Define fitness using validation accuracy or validation loss.
    • Initialize particle positions and velocities.
    • Update pBest and gBest.
    • Evaluate different hyperparameter combinations.
    • Compare the model performance before and after optimization.

Expected output: Optimized hyperparameter combination and corresponding
classification performance.
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_SAMPLES 200
#define MAX_FEATURES 8
#define MAX_NEURONS 12
#define MAX_LAYERS 3

#define PARTICLES 20
#define ITERATIONS 30
#define EPOCHS 30

#define W 0.7
#define C1 1.5
#define C2 1.5

typedef struct {
    double position[4];
    double velocity[4];
    double pBest[4];
    double fitness;
    double pBestFitness;
} Particle;

int samples, features;
double X[MAX_SAMPLES][MAX_FEATURES];
int Y[MAX_SAMPLES];

int trainIndex[MAX_SAMPLES];
int validationIndex[MAX_SAMPLES];

int trainCount, validationCount;

Particle swarm[PARTICLES];

double gBest[4];
double gBestFitness = -1.0;

double randomValue(void) {
    return (double)rand() / RAND_MAX;
}

double sigmoid(double x) {
    if (x < -30.0)
        return 0.0;

    if (x > 30.0)
        return 1.0;

    return 1.0 / (1.0 + exp(-x));
}

int clampInt(int value, int low, int high) {
    if (value < low)
        return low;

    if (value > high)
        return high;

    return value;
}

double clampDouble(double value, double low, double high) {
    if (value < low)
        return low;

    if (value > high)
        return high;

    return value;
}

typedef struct {
    int layers;
    int neurons;
    int batchSize;
    double learningRate;

    double weight[MAX_LAYERS + 2]
                 [MAX_NEURONS + 1]
                 [MAX_NEURONS + 1];

    double bias[MAX_LAYERS + 2][MAX_NEURONS + 1];
} NeuralNetwork;

int layerSize(const NeuralNetwork *net, int layer) {
    if (layer == 0)
        return features;

    if (layer == net->layers + 1)
        return 1;

    return net->neurons;
}

void initializeNetwork(NeuralNetwork *net,
                       double learningRate,
                       int neurons,
                       int batchSize,
                       int layers) {

    net->learningRate = learningRate;
    net->neurons = neurons;
    net->batchSize = batchSize;
    net->layers = layers;

    for (int layer = 1; layer <= layers + 1; layer++) {
        int current = layerSize(net, layer);
        int previous = layerSize(net, layer - 1);

        for (int i = 0; i < current; i++) {
            net->bias[layer][i] =
                -0.5 + randomValue();

            for (int j = 0; j < previous; j++) {
                net->weight[layer][i][j] =
                    -0.5 + randomValue();
            }
        }
    }
}

void forwardPass(const NeuralNetwork *net,
                 const double input[],
                 double activation[MAX_LAYERS + 2]
                                  [MAX_NEURONS + 1]) {

    for (int i = 0; i < features; i++)
        activation[0][i] = input[i];

    for (int layer = 1; layer <= net->layers + 1; layer++) {
        int current = layerSize(net, layer);
        int previous = layerSize(net, layer - 1);

        for (int i = 0; i < current; i++) {
            double sum = net->bias[layer][i];

            for (int j = 0; j < previous; j++) {
                sum += net->weight[layer][i][j] *
                       activation[layer - 1][j];
            }

            activation[layer][i] = sigmoid(sum);
        }
    }
}

void trainNetwork(NeuralNetwork *net) {
    double gradW[MAX_LAYERS + 2]
                [MAX_NEURONS + 1]
                [MAX_NEURONS + 1];

    double gradB[MAX_LAYERS + 2][MAX_NEURONS + 1];

    double activation[MAX_LAYERS + 2][MAX_NEURONS + 1];
    double delta[MAX_LAYERS + 2][MAX_NEURONS + 1];

    int order[MAX_SAMPLES];

    for (int i = 0; i < trainCount; i++)
        order[i] = trainIndex[i];

    for (int epoch = 0; epoch < EPOCHS; epoch++) {

        for (int i = trainCount - 1; i > 0; i--) {
            int j = rand() % (i + 1);

            int temp = order[i];
            order[i] = order[j];
            order[j] = temp;
        }

        for (int layer = 1; layer <= net->layers + 1; layer++) {
            int current = layerSize(net, layer);
            int previous = layerSize(net, layer - 1);

            for (int i = 0; i < current; i++) {
                gradB[layer][i] = 0.0;

                for (int j = 0; j < previous; j++)
                    gradW[layer][i][j] = 0.0;
            }
        }

        int batchCount = 0;

        for (int sample = 0; sample < trainCount; sample++) {
            int index = order[sample];

            forwardPass(net, X[index], activation);

            int outputLayer = net->layers + 1;

            double output = activation[outputLayer][0];

            delta[outputLayer][0] =
                (output - Y[index]) * output * (1.0 - output);

            for (int layer = net->layers; layer >= 1; layer--) {
                int current = layerSize(net, layer);
                int next = layerSize(net, layer + 1);

                for (int i = 0; i < current; i++) {
                    double sum = 0.0;

                    for (int j = 0; j < next; j++) {
                        sum += net->weight[layer + 1][j][i] *
                               delta[layer + 1][j];
                    }

                    double value = activation[layer][i];

                    delta[layer][i] =
                        sum * value * (1.0 - value);
                }
            }

            for (int layer = 1; layer <= net->layers + 1; layer++) {
                int current = layerSize(net, layer);
                int previous = layerSize(net, layer - 1);

                for (int i = 0; i < current; i++) {
                    gradB[layer][i] += delta[layer][i];

                    for (int j = 0; j < previous; j++) {
                        gradW[layer][i][j] +=
                            delta[layer][i] *
                            activation[layer - 1][j];
                    }
                }
            }

            batchCount++;

            if (batchCount == net->batchSize ||
                sample == trainCount - 1) {

                for (int layer = 1;
                     layer <= net->layers + 1; layer++) {

                    int current = layerSize(net, layer);
                    int previous = layerSize(net, layer - 1);

                    for (int i = 0; i < current; i++) {
                        net->bias[layer][i] -=
                            net->learningRate *
                            gradB[layer][i] / batchCount;

                        for (int j = 0; j < previous; j++) {
                            net->weight[layer][i][j] -=
                                net->learningRate *
                                gradW[layer][i][j] / batchCount;

                            gradW[layer][i][j] = 0.0;
                        }

                        gradB[layer][i] = 0.0;
                    }
                }

                batchCount = 0;
            }
        }
    }
}

double evaluateAccuracy(const NeuralNetwork *net) {
    double activation[MAX_LAYERS + 2][MAX_NEURONS + 1];

    int correct = 0;

    for (int i = 0; i < validationCount; i++) {
        int index = validationIndex[i];

        forwardPass(net, X[index], activation);

        double output =
            activation[net->layers + 1][0];

        int predicted = output >= 0.5 ? 1 : 0;

        if (predicted == Y[index])
            correct++;
    }

    return (double)correct / validationCount * 100.0;
}

void decodeParameters(const double position[],
                      double *learningRate,
                      int *neurons,
                      int *batchSize,
                      int *layers) {

    *learningRate = clampDouble(position[0], 0.001, 0.2);
    *neurons = clampInt((int)(position[1] + 0.5), 2, MAX_NEURONS);
    *batchSize = clampInt((int)(position[2] + 0.5), 1, trainCount);
    *layers = clampInt((int)(position[3] + 0.5), 1, MAX_LAYERS);
}

double evaluateParticle(const double position[]) {
    double learningRate;
    int neurons, batchSize, layers;

    decodeParameters(position, &learningRate,
                     &neurons, &batchSize, &layers);

    NeuralNetwork net;

    initializeNetwork(&net, learningRate,
                      neurons, batchSize, layers);

    trainNetwork(&net);

    return evaluateAccuracy(&net);
}

void initializeSwarm(void) {
    for (int i = 0; i < PARTICLES; i++) {
        swarm[i].position[0] =
            0.001 + randomValue() * 0.199;

        swarm[i].position[1] =
            2 + randomValue() * (MAX_NEURONS - 2);

        swarm[i].position[2] =
            1 + randomValue() * (trainCount - 1);

        swarm[i].position[3] =
            1 + randomValue() * (MAX_LAYERS - 1);

        for (int j = 0; j < 4; j++) {
            swarm[i].velocity[j] =
                -1.0 + randomValue() * 2.0;

            swarm[i].pBest[j] =
                swarm[i].position[j];
        }

        swarm[i].fitness =
            evaluateParticle(swarm[i].position);

        swarm[i].pBestFitness = swarm[i].fitness;

        if (swarm[i].fitness > gBestFitness) {
            gBestFitness = swarm[i].fitness;

            for (int j = 0; j < 4; j++)
                gBest[j] = swarm[i].position[j];
        }
    }
}

void updateParticle(Particle *p) {
    for (int j = 0; j < 4; j++) {
        double r1 = randomValue();
        double r2 = randomValue();

        p->velocity[j] =
            W * p->velocity[j]
            + C1 * r1 * (p->pBest[j] - p->position[j])
            + C2 * r2 * (gBest[j] - p->position[j]);

        p->velocity[j] = clampDouble(p->velocity[j], -2.0, 2.0);

        p->position[j] += p->velocity[j];
    }

    p->position[0] = clampDouble(p->position[0], 0.001, 0.2);
    p->position[1] = clampDouble(p->position[1], 2, MAX_NEURONS);
    p->position[2] = clampDouble(p->position[2], 1, trainCount);
    p->position[3] = clampDouble(p->position[3], 1, MAX_LAYERS);

    p->fitness = evaluateParticle(p->position);

    if (p->fitness > p->pBestFitness) {
        p->pBestFitness = p->fitness;

        for (int j = 0; j < 4; j++)
            p->pBest[j] = p->position[j];
    }

    if (p->fitness > gBestFitness) {
        gBestFitness = p->fitness;

        for (int j = 0; j < 4; j++)
            gBest[j] = p->position[j];
    }
}

int main(void) {
    srand((unsigned int)time(NULL));

    printf("PSO - NEURAL NETWORK HYPERPARAMETER OPTIMIZATION\n");
    printf("------------------------------------------------\n");

    printf("Enter number of dataset samples (10-%d): ",
           MAX_SAMPLES);

    if (scanf("%d", &samples) != 1 ||
        samples < 10 || samples > MAX_SAMPLES) {
        printf("Invalid number of samples!\n");
        return 1;
    }

    printf("Enter number of input features (1-%d): ",
           MAX_FEATURES);

    if (scanf("%d", &features) != 1 ||
        features < 1 || features > MAX_FEATURES) {
        printf("Invalid number of features!\n");
        return 1;
    }

    printf("\nEnter feature values between 0 and 1, followed by class label (0 or 1).\n");

    for (int i = 0; i < samples; i++) {
        printf("\nSample %d: ", i + 1);

        for (int j = 0; j < features; j++) {
            if (scanf("%lf", &X[i][j]) != 1 ||
                X[i][j] < 0.0 || X[i][j] > 1.0) {
                printf("Feature values must be between 0 and 1.\n");
                return 1;
            }
        }

        if (scanf("%d", &Y[i]) != 1 ||
            (Y[i] != 0 && Y[i] != 1)) {
            printf("Class label must be 0 or 1.\n");
            return 1;
        }
    }

    int classZero = 0;
    int classOne = 0;

    for (int i = 0; i < samples; i++) {
        if (Y[i] == 0)
            classZero++;
        else
            classOne++;
    }

    if (classZero < 2 || classOne < 2) {
        printf("\nDataset must contain at least two samples of each class.\n");
        return 1;
    }

    for (int i = 0; i < samples; i++)
        trainIndex[i] = i;

    for (int i = samples - 1; i > 0; i--) {
        int j = rand() % (i + 1);

        int temp = trainIndex[i];
        trainIndex[i] = trainIndex[j];
        trainIndex[j] = temp;
    }

    trainCount = (int)(samples * 0.8);

    if (trainCount < 2)
        trainCount = 2;

    validationCount = samples - trainCount;

    for (int i = 0; i < validationCount; i++)
        validationIndex[i] = trainIndex[trainCount + i];

    printf("\nTraining samples: %d\n", trainCount);
    printf("Validation samples: %d\n", validationCount);

    printf("\nEvaluating baseline neural network...\n");

    NeuralNetwork baseline;

    initializeNetwork(&baseline, 0.05, 6,
                      trainCount < 8 ? trainCount : 8, 1);

    trainNetwork(&baseline);

    double baselineAccuracy = evaluateAccuracy(&baseline);

    printf("Baseline Validation Accuracy: %.2f%%\n",
           baselineAccuracy);

    printf("\nInitializing PSO...\n");

    initializeSwarm();

    printf("Initial Best Validation Accuracy: %.2f%%\n",
           gBestFitness);

    printf("\nStarting PSO optimization...\n");

    for (int iteration = 1;
         iteration <= ITERATIONS; iteration++) {

        for (int i = 0; i < PARTICLES; i++)
            updateParticle(&swarm[i]);

        if (iteration % 5 == 0) {
            printf("Iteration %3d | Best Accuracy: %.2f%%\n",
                   iteration, gBestFitness);
        }
    }

    double learningRate;
    int neurons, batchSize, layers;

    decodeParameters(gBest, &learningRate,
                     &neurons, &batchSize, &layers);

    printf("\n========== OPTIMIZED HYPERPARAMETERS ==========\n");

    printf("Learning Rate       : %.4f\n", learningRate);
    printf("Hidden Neurons      : %d\n", neurons);
    printf("Batch Size          : %d\n", batchSize);
    printf("Number of Hidden Layers: %d\n", layers);

    printf("\n========== PERFORMANCE COMPARISON ==========\n");

    printf("Baseline Accuracy   : %.2f%%\n",
           baselineAccuracy);

    printf("Optimized Accuracy  : %.2f%%\n",
           gBestFitness);

    printf("Accuracy Improvement: %.2f percentage points\n",
           gBestFitness - baselineAccuracy);

    printf("\nHyperparameter optimization completed!\n");

    return 0;
}
