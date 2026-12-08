
/*
A cloud service provider has 10 virtual machines and 20 incoming computational tasks.
Each task has different CPU and memory requirements.
Develop a PSO-based resource allocation system to distribute tasks among virtual
machines while minimizing load imbalance and resource wastage.

Requirements:
    • Represent each particle as a task-to-VM allocation.
    • Define fitness using CPU utilization, memory utilization and load imbalance.
    • Consider VM capacity constraints.
    • Implement velocity and position updates.
    • Identify the best task allocation.
    • Compare resource utilization before and after optimization.

Expected output: Optimized VM allocation and balanced resource utilization.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_VMS 20
#define MAX_TASKS 50
#define PARTICLES 40
#define ITERATIONS 200

#define W 0.7
#define C1 1.5
#define C2 1.5

#define LARGE 1e100
#define MAX_SEARCH_NODES 2000000L

typedef struct {
    double position[MAX_TASKS];
    double velocity[MAX_TASKS];
    int assignment[MAX_TASKS];
    int pBest[MAX_TASKS];
    double fitness;
    double pBestFitness;
} Particle;

Particle swarm[PARTICLES];

double cpuCapacity[MAX_VMS];
double memCapacity[MAX_VMS];

double taskCPU[MAX_TASKS];
double taskMemory[MAX_TASKS];

int taskOrder[MAX_TASKS];
int vmCount, taskCount;

int gBest[MAX_TASKS];
double gBestFitness = LARGE;

long searchNodes;

double randomValue(void) {
    return (double)rand() / (double)RAND_MAX;
}

int getVM(double position) {
    int vm = (int)floor(position + 0.5);

    if (vm < 0)
        vm = 0;

    if (vm >= vmCount)
        vm = vmCount - 1;

    return vm;
}

double calculateFitness(const int assignment[]) {
    double cpuUsed[MAX_VMS] = {0};
    double memUsed[MAX_VMS] = {0};

    double avgCPU = 0.0;
    double avgMem = 0.0;

    double cpuImbalance = 0.0;
    double memImbalance = 0.0;
    double mismatch = 0.0;

    for (int i = 0; i < taskCount; i++) {
        int vm = assignment[i];

        if (vm < 0 || vm >= vmCount)
            return LARGE;

        cpuUsed[vm] += taskCPU[i];
        memUsed[vm] += taskMemory[i];
    }

    for (int vm = 0; vm < vmCount; vm++) {
        if (cpuUsed[vm] > cpuCapacity[vm] + 1e-9 ||
            memUsed[vm] > memCapacity[vm] + 1e-9)
            return LARGE;

        avgCPU += cpuUsed[vm] / cpuCapacity[vm];
        avgMem += memUsed[vm] / memCapacity[vm];
    }

    avgCPU /= vmCount;
    avgMem /= vmCount;

    for (int vm = 0; vm < vmCount; vm++) {
        double cpuUtil = cpuUsed[vm] / cpuCapacity[vm];
        double memUtil = memUsed[vm] / memCapacity[vm];

        double dc = cpuUtil - avgCPU;
        double dm = memUtil - avgMem;

        cpuImbalance += dc * dc;
        memImbalance += dm * dm;

        mismatch += fabs(cpuUtil - memUtil);
    }

    return 0.45 * cpuImbalance / vmCount
         + 0.45 * memImbalance / vmCount
         + 0.10 * mismatch / vmCount;
}

int compareTaskDifficulty(int a, int b) {
    int optionsA = 0;
    int optionsB = 0;

    double scoreA, scoreB;

    for (int vm = 0; vm < vmCount; vm++) {
        if (taskCPU[a] <= cpuCapacity[vm] + 1e-9 &&
            taskMemory[a] <= memCapacity[vm] + 1e-9)
            optionsA++;

        if (taskCPU[b] <= cpuCapacity[vm] + 1e-9 &&
            taskMemory[b] <= memCapacity[vm] + 1e-9)
            optionsB++;
    }

    if (optionsA != optionsB)
        return optionsA - optionsB;

    scoreA = taskCPU[a] / cpuCapacity[0]
           + taskMemory[a] / memCapacity[0];

    scoreB = taskCPU[b] / cpuCapacity[0]
           + taskMemory[b] / memCapacity[0];

    if (scoreA > scoreB)
        return -1;

    if (scoreA < scoreB)
        return 1;

    return 0;
}

int dfsAllocate(int depth, const double position[],
                int assignment[], double cpuUsed[],
                double memUsed[]) {

    if (depth == taskCount)
        return 1;

    if (++searchNodes > MAX_SEARCH_NODES)
        return 0;

    int task = taskOrder[depth];
    int preferred = getVM(position[task]);

    for (int distance = 0; distance < vmCount; distance++) {
        int candidates[2];
        int candidateCount = 0;

        int left = preferred - distance;
        int right = preferred + distance;

        if (left >= 0 && left < vmCount)
            candidates[candidateCount++] = left;

        if (distance > 0 && right >= 0 && right < vmCount)
            candidates[candidateCount++] = right;

        for (int k = 0; k < candidateCount; k++) {
            int vm = candidates[k];

            if (cpuUsed[vm] + taskCPU[task] <=
                    cpuCapacity[vm] + 1e-9 &&
                memUsed[vm] + taskMemory[task] <=
                    memCapacity[vm] + 1e-9) {

                cpuUsed[vm] += taskCPU[task];
                memUsed[vm] += taskMemory[task];

                assignment[task] = vm;

                if (dfsAllocate(depth + 1, position,
                                assignment, cpuUsed, memUsed))
                    return 1;

                cpuUsed[vm] -= taskCPU[task];
                memUsed[vm] -= taskMemory[task];

                assignment[task] = -1;
            }
        }
    }

    return 0;
}

int decodeAndRepair(const double position[],
                    int assignment[]) {

    double cpuUsed[MAX_VMS] = {0};
    double memUsed[MAX_VMS] = {0};

    for (int i = 0; i < taskCount; i++)
        assignment[i] = -1;

    searchNodes = 0;

    return dfsAllocate(0, position, assignment,
                       cpuUsed, memUsed);
}

int findFeasibleSeed(int assignment[]) {
    double position[MAX_TASKS];
    int candidate[MAX_TASKS];

    for (int attempt = 0; attempt < 100; attempt++) {
        for (int i = 0; i < taskCount; i++)
            position[i] = randomValue() * (vmCount - 1);

        if (decodeAndRepair(position, candidate)) {
            for (int i = 0; i < taskCount; i++)
                assignment[i] = candidate[i];

            return 1;
        }
    }

    return 0;
}

void initializeSwarm(const int seed[]) {
    gBestFitness = LARGE;

    for (int i = 0; i < PARTICLES; i++) {
        for (int j = 0; j < taskCount; j++) {
            swarm[i].position[j] =
                randomValue() * (vmCount - 1);

            swarm[i].velocity[j] =
                -2.0 + randomValue() * 4.0;
        }

        if (!decodeAndRepair(swarm[i].position,
                             swarm[i].assignment)) {

            for (int j = 0; j < taskCount; j++)
                swarm[i].assignment[j] = seed[j];
        }

        swarm[i].fitness =
            calculateFitness(swarm[i].assignment);

        swarm[i].pBestFitness = swarm[i].fitness;

        for (int j = 0; j < taskCount; j++)
            swarm[i].pBest[j] = swarm[i].assignment[j];

        if (swarm[i].fitness < gBestFitness) {
            gBestFitness = swarm[i].fitness;

            for (int j = 0; j < taskCount; j++)
                gBest[j] = swarm[i].assignment[j];
        }
    }
}

void updateParticle(int index) {
    double newPosition[MAX_TASKS];
    int newAssignment[MAX_TASKS];

    for (int j = 0; j < taskCount; j++) {
        double r1 = randomValue();
        double r2 = randomValue();

        swarm[index].velocity[j] =
            W * swarm[index].velocity[j]
            + C1 * r1 *
            (swarm[index].pBest[j] -
             swarm[index].position[j])
            + C2 * r2 *
            (gBest[j] -
             swarm[index].position[j]);

        if (swarm[index].velocity[j] > 4.0)
            swarm[index].velocity[j] = 4.0;

        if (swarm[index].velocity[j] < -4.0)
            swarm[index].velocity[j] = -4.0;

        newPosition[j] =
            swarm[index].position[j] +
            swarm[index].velocity[j];

        if (newPosition[j] < 0.0)
            newPosition[j] = 0.0;

        if (newPosition[j] > vmCount - 1)
            newPosition[j] = vmCount - 1;
    }

    if (!decodeAndRepair(newPosition, newAssignment))
        return;

    for (int j = 0; j < taskCount; j++) {
        swarm[index].position[j] = newPosition[j];
        swarm[index].assignment[j] = newAssignment[j];
    }

    swarm[index].fitness =
        calculateFitness(swarm[index].assignment);

    if (swarm[index].fitness <
        swarm[index].pBestFitness) {

        swarm[index].pBestFitness =
            swarm[index].fitness;

        for (int j = 0; j < taskCount; j++)
            swarm[index].pBest[j] =
                swarm[index].assignment[j];
    }

    if (swarm[index].fitness < gBestFitness) {
        gBestFitness = swarm[index].fitness;

        for (int j = 0; j < taskCount; j++)
            gBest[j] = swarm[index].assignment[j];
    }
}

void displayAllocation(const int assignment[]) {
    double cpuUsed[MAX_VMS] = {0};
    double memUsed[MAX_VMS] = {0};

    printf("\nTASK ALLOCATION\n");

    for (int i = 0; i < taskCount; i++) {
        cpuUsed[assignment[i]] += taskCPU[i];
        memUsed[assignment[i]] += taskMemory[i];
    }

    for (int vm = 0; vm < vmCount; vm++) {
        printf("\nVM %d\n", vm + 1);
        printf("Tasks: ");

        int count = 0;

        for (int i = 0; i < taskCount; i++) {
            if (assignment[i] == vm) {
                printf("T%d ", i + 1);
                count++;
            }
        }

        if (count == 0)
            printf("No tasks");

        printf("\nCPU: %.2f / %.2f",
               cpuUsed[vm], cpuCapacity[vm]);

        printf("\nMemory: %.2f / %.2f",
               memUsed[vm], memCapacity[vm]);

        printf("\nCPU Utilization: %.2f%%",
               cpuUsed[vm] / cpuCapacity[vm] * 100.0);

        printf("\nMemory Utilization: %.2f%%\n",
               memUsed[vm] / memCapacity[vm] * 100.0);
    }
}

void compareUtilization(const int assignment[]) {
    double cpuUsed[MAX_VMS] = {0};
    double memUsed[MAX_VMS] = {0};

    double totalCPUCapacity = 0.0;
    double totalMemoryCapacity = 0.0;

    double totalCPUUsed = 0.0;
    double totalMemoryUsed = 0.0;

    for (int i = 0; i < taskCount; i++) {
        cpuUsed[assignment[i]] += taskCPU[i];
        memUsed[assignment[i]] += taskMemory[i];
    }

    for (int vm = 0; vm < vmCount; vm++) {
        totalCPUCapacity += cpuCapacity[vm];
        totalMemoryCapacity += memCapacity[vm];

        totalCPUUsed += cpuUsed[vm];
        totalMemoryUsed += memUsed[vm];
    }

    printf("Overall CPU Utilization: %.2f%%\n",
           totalCPUUsed / totalCPUCapacity * 100.0);

    printf("Overall Memory Utilization: %.2f%%\n",
           totalMemoryUsed / totalMemoryCapacity * 100.0);
}

int main(void) {
    int initial[MAX_TASKS];

    double totalCPUCapacity = 0.0;
    double totalMemoryCapacity = 0.0;

    double totalCPURequired = 0.0;
    double totalMemoryRequired = 0.0;

    srand((unsigned int)time(NULL));

    printf("PSO - CLOUD RESOURCE ALLOCATION\n");

    printf("\nEnter number of VMs (1-%d): ", MAX_VMS);

    if (scanf("%d", &vmCount) != 1 ||
        vmCount < 1 || vmCount > MAX_VMS) {

        printf("Invalid number of VMs.\n");
        return 1;
    }

    printf("Enter number of tasks (1-%d): ", MAX_TASKS);

    if (scanf("%d", &taskCount) != 1 ||
        taskCount < 1 || taskCount > MAX_TASKS) {

        printf("Invalid number of tasks.\n");
        return 1;
    }

    printf("\nEnter CPU and Memory capacity of each VM:\n");

    for (int i = 0; i < vmCount; i++) {
        printf("\nVM %d CPU Capacity: ", i + 1);

        if (scanf("%lf", &cpuCapacity[i]) != 1 ||
            cpuCapacity[i] <= 0.0) {

            printf("CPU capacity must be positive.\n");
            return 1;
        }

        printf("VM %d Memory Capacity: ", i + 1);

        if (scanf("%lf", &memCapacity[i]) != 1 ||
            memCapacity[i] <= 0.0) {

            printf("Memory capacity must be positive.\n");
            return 1;
        }

        totalCPUCapacity += cpuCapacity[i];
        totalMemoryCapacity += memCapacity[i];
    }

    printf("\nEnter CPU and Memory requirements of each task:\n");

    for (int i = 0; i < taskCount; i++) {
        printf("\nTask %d CPU Requirement: ", i + 1);

        if (scanf("%lf", &taskCPU[i]) != 1 ||
            taskCPU[i] < 0.0) {

            printf("Invalid CPU requirement.\n");
            return 1;
        }

        printf("Task %d Memory Requirement: ", i + 1);

        if (scanf("%lf", &taskMemory[i]) != 1 ||
            taskMemory[i] < 0.0) {

            printf("Invalid memory requirement.\n");
            return 1;
        }

        totalCPURequired += taskCPU[i];
        totalMemoryRequired += taskMemory[i];
    }

    if (totalCPURequired > totalCPUCapacity + 1e-9 ||
        totalMemoryRequired > totalMemoryCapacity + 1e-9) {

        printf("\nInsufficient total VM resources.");
        printf("\nAll tasks cannot be allocated.\n");
        return 1;
    }

    for (int task = 0; task < taskCount; task++) {
        int canFit = 0;

        for (int vm = 0; vm < vmCount; vm++) {
            if (taskCPU[task] <= cpuCapacity[vm] + 1e-9 &&
                taskMemory[task] <= memCapacity[vm] + 1e-9) {

                canFit = 1;
                break;
            }
        }

        if (!canFit) {
            printf("\nTask %d cannot fit in any VM.\n",
                   task + 1);
            return 1;
        }

        taskOrder[task] = task;
    }

    for (int i = 0; i < taskCount - 1; i++) {
        for (int j = i + 1; j < taskCount; j++) {
            if (compareTaskDifficulty(taskOrder[i],
                                      taskOrder[j]) > 0) {

                int temp = taskOrder[i];
                taskOrder[i] = taskOrder[j];
                taskOrder[j] = temp;
            }
        }
    }

    double neutralPosition[MAX_TASKS];

    for (int i = 0; i < taskCount; i++)
        neutralPosition[i] = (vmCount - 1) / 2.0;

    if (!decodeAndRepair(neutralPosition, initial)) {
        if (!findFeasibleSeed(initial)) {
            printf("\nA feasible allocation was not found.\n");
            printf("The input may be infeasible or too difficult "
                   "for the search limit.\n");
            return 1;
        }
    }

    printf("\nINITIAL FEASIBLE ALLOCATION\n");
    displayAllocation(initial);

    printf("\nINITIAL RESOURCE UTILIZATION\n");
    compareUtilization(initial);

    double initialFitness = calculateFitness(initial);

    printf("Initial Fitness: %.6f\n", initialFitness);

    initializeSwarm(initial);

    printf("\nPSO PARAMETERS\n");
    printf("Particles: %d\n", PARTICLES);
    printf("Iterations: %d\n", ITERATIONS);

    printf("\nINITIAL GLOBAL BEST (gBest)\n");
    printf("Best Fitness: %.6f\n", gBestFitness);

    for (int iteration = 0;
         iteration < ITERATIONS; iteration++) {

        for (int i = 0; i < PARTICLES; i++)
            updateParticle(i);

        if ((iteration + 1) % 20 == 0) {
            printf("Iteration %d | Best Fitness: %.6f\n",
                   iteration + 1, gBestFitness);
        }
    }

    printf("\nOPTIMIZED TASK ALLOCATION\n");
    displayAllocation(gBest);

    printf("\nOPTIMIZED RESOURCE UTILIZATION\n");
    compareUtilization(gBest);

    printf("\nFITNESS COMPARISON\n");
    printf("Initial Fitness: %.6f\n", initialFitness);
    printf("Optimized Fitness: %.6f\n", gBestFitness);

    printf("\nAll %d tasks are assigned exactly once.\n",
           taskCount);

    printf("VM CPU and memory capacity constraints are satisfied.\n");

    return 0;
}
