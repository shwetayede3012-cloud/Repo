
/*
A manufacturing company has five machines and ten production jobs. Each job
requires processing on specific machines, and the objective is to minimize the total
production time.
Develop an ACO-based scheduling system to identify an efficient sequence of jobs.

Requirements:
    • Represent jobs as nodes.
    • Define processing times and job dependencies.
    • Initialize pheromone values.
    • Define heuristic information based on processing time.
    • Implement ant-based job sequence construction.
    • Apply pheromone updating.
    • Identify the sequence with minimum completion time.

Expected output: Optimized job sequence and minimum production time.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define JOBS 10
#define MACHINES 5
#define ANTS 40
#define ITERATIONS 200
#define START JOBS
#define ALPHA 1.0
#define BETA 2.0
#define RHO 0.5
#define Q 100.0

double processing[JOBS][MACHINES];
int dependency[JOBS][JOBS];
double pheromone[JOBS + 1][JOBS];

int bestSequence[JOBS];
double bestTime = 1e100;

double randomValue(void) {
    return (double)rand() / ((double)RAND_MAX + 1.0);
}

int validateDependencies(void) {
    int indegree[JOBS] = {0};
    int queue[JOBS], front = 0, rear = 0, count = 0;
    int i, j;

    for (i = 0; i < JOBS; i++)
        for (j = 0; j < JOBS; j++)
            if (dependency[i][j])
                indegree[j]++;

    for (i = 0; i < JOBS; i++)
        if (indegree[i] == 0)
            queue[rear++] = i;

    while (front < rear) {
        int u = queue[front++];
        count++;

        for (j = 0; j < JOBS; j++) {
            if (dependency[u][j]) {
                indegree[j]--;

                if (indegree[j] == 0)
                    queue[rear++] = j;
            }
        }
    }

    return count == JOBS;
}

void initializePheromone(void) {
    int i, j;

    for (i = 0; i <= JOBS; i++)
        for (j = 0; j < JOBS; j++)
            pheromone[i][j] = 1.0;
}

int constructSequence(int sequence[JOBS]) {
    int visited[JOBS] = {0};
    int remainingPred[JOBS] = {0};
    int previous = START;
    int step, i, j;

    for (i = 0; i < JOBS; i++)
        for (j = 0; j < JOBS; j++)
            if (dependency[j][i])
                remainingPred[i]++;

    for (step = 0; step < JOBS; step++) {
        double weights[JOBS] = {0.0};
        double total = 0.0;
        double pick, cumulative = 0.0;
        int selected = -1;

        for (i = 0; i < JOBS; i++) {
            if (!visited[i] && remainingPred[i] == 0) {
                double totalProcessing = 0.0;

                for (j = 0; j < MACHINES; j++)
                    totalProcessing += processing[i][j];

                weights[i] =
                    pow(pheromone[previous][i], ALPHA) *
                    pow(1.0 / totalProcessing, BETA);

                total += weights[i];
            }
        }

        if (total <= 0.0 || !isfinite(total))
            return 0;

        pick = randomValue() * total;

        for (i = 0; i < JOBS; i++) {
            if (weights[i] > 0.0) {
                cumulative += weights[i];

                if (pick <= cumulative) {
                    selected = i;
                    break;
                }
            }
        }

        if (selected < 0) {
            for (i = JOBS - 1; i >= 0; i--) {
                if (weights[i] > 0.0) {
                    selected = i;
                    break;
                }
            }
        }

        if (selected < 0)
            return 0;

        sequence[step] = selected;
        visited[selected] = 1;
        previous = selected;

        for (j = 0; j < JOBS; j++)
            if (dependency[selected][j])
                remainingPred[j]--;
    }

    return 1;
}

double calculateMakespan(const int sequence[JOBS]) {
    double machineAvailable[MACHINES] = {0.0};
    double jobCompletion[JOBS] = {0.0};
    int position, m, p;

    for (position = 0; position < JOBS; position++) {
        int job = sequence[position];
        double jobReady = 0.0;
        double operationFinish;

        for (p = 0; p < JOBS; p++) {
            if (dependency[p][job] &&
                jobCompletion[p] > jobReady)
                jobReady = jobCompletion[p];
        }

        operationFinish = jobReady;

        for (m = 0; m < MACHINES; m++) {
            if (processing[job][m] > 0.0) {
                double start = machineAvailable[m];

                if (operationFinish > start)
                    start = operationFinish;

                operationFinish = start + processing[job][m];
                machineAvailable[m] = operationFinish;
            }
        }

        jobCompletion[job] = operationFinish;
    }

    {
        double makespan = 0.0;

        for (p = 0; p < JOBS; p++)
            if (jobCompletion[p] > makespan)
                makespan = jobCompletion[p];

        return makespan;
    }
}

void updatePheromone(int sequences[ANTS][JOBS],
                     double times[ANTS],
                     int valid[ANTS]) {
    int i, j, k;

    for (i = 0; i <= JOBS; i++) {
        for (j = 0; j < JOBS; j++) {
            pheromone[i][j] *= (1.0 - RHO);

            if (pheromone[i][j] < 1e-8)
                pheromone[i][j] = 1e-8;
        }
    }

    for (k = 0; k < ANTS; k++) {
        if (!valid[k] || times[k] <= 0.0)
            continue;

        double deposit = Q / times[k];
        int previous = START;

        for (i = 0; i < JOBS; i++) {
            int current = sequences[k][i];

            pheromone[previous][current] += deposit;
            previous = current;
        }
    }
}

int main(void) {
    int i, j, iteration;

    srand((unsigned int)time(NULL));

    printf("===== ACO PRODUCTION JOB SCHEDULING =====\n");

    printf("\nEnter processing time for each job on each machine.\n");
    printf("Enter 0 if a job does not require that machine.\n\n");

    for (i = 0; i < JOBS; i++) {
        printf("Job %d (M1 M2 M3 M4 M5): ", i + 1);

        double sum = 0.0;

        for (j = 0; j < MACHINES; j++) {
            if (scanf("%lf", &processing[i][j]) != 1 ||
                processing[i][j] < 0.0) {
                printf("Invalid processing time.\n");
                return 1;
            }

            sum += processing[i][j];
        }

        if (sum <= 0.0) {
            printf("Each job must require at least one machine.\n");
            return 1;
        }
    }

    printf("\nEnter the 10 x 10 job dependency matrix.\n");
    printf("1 means row job must finish before column job.\n");
    printf("Otherwise enter 0. Enter 0 on the diagonal.\n\n");

    for (i = 0; i < JOBS; i++) {
        printf("Dependencies for Job %d: ", i + 1);

        for (j = 0; j < JOBS; j++) {
            if (scanf("%d", &dependency[i][j]) != 1 ||
                (dependency[i][j] != 0 &&
                 dependency[i][j] != 1)) {
                printf("Invalid dependency value.\n");
                return 1;
            }

            if (i == j && dependency[i][j] != 0) {
                printf("A job cannot depend on itself.\n");
                return 1;
            }
        }
    }

    if (!validateDependencies()) {
        printf("Invalid dependencies: a cycle exists.\n");
        return 1;
    }

    initializePheromone();

    for (iteration = 0; iteration < ITERATIONS; iteration++) {
        int sequences[ANTS][JOBS];
        int valid[ANTS] = {0};
        double times[ANTS] = {0.0};

        for (i = 0; i < ANTS; i++) {
            if (constructSequence(sequences[i])) {
                valid[i] = 1;
                times[i] = calculateMakespan(sequences[i]);

                if (times[i] < bestTime) {
                    bestTime = times[i];

                    for (j = 0; j < JOBS; j++)
                        bestSequence[j] = sequences[i][j];
                }
            }
        }

        updatePheromone(sequences, times, valid);

        if ((iteration + 1) % 20 == 0) {
            printf("Iteration %3d | Best completion time = %.2f\n",
                   iteration + 1, bestTime);
        }
    }

    printf("\n========== OPTIMIZED JOB SCHEDULE ==========\n");

    if (bestTime >= 1e100) {
        printf("No valid schedule found.\n");
    } else {
        printf("Optimized Job Sequence: ");

        for (i = 0; i < JOBS; i++) {
            printf("J%d", bestSequence[i] + 1);

            if (i < JOBS - 1)
                printf(" -> ");
        }

        printf("\nMinimum Production Completion Time: %.2f\n",
               bestTime);
    }

    printf("============================================\n");

    return 0;
}
