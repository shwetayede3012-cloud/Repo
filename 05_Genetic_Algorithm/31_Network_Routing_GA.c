
/*
A communication network consists of 10 routers interconnected through multiple
links. Each link has a different transmission cost, and the objective is to identify a low-
cost path between a source and destination.
Implement a Genetic Algorithm to optimize network routing.

Requirements:
    • Represent a candidate route as a chromosome.
    • Define fitness using total routing cost.
    • Ensure that routes contain valid connected links.
    • Apply selection, crossover and mutation.
    • Identify the route with minimum cost.

Expected output: Optimized network path and total routing cost.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define POP 100
#define GEN 300
#define MAX_PATH 10

#define INF 999999

int graph[N][N];

typedef struct {
    int path[MAX_PATH];
    int length;
    float fitness;
    int cost;
} Chromosome;

Chromosome population[POP];
Chromosome newPopulation[POP];

int source = 0;
int destination = 9;

int visited[N];

int calculateCost(Chromosome *c) {
    int cost = 0;

    for (int i = 0; i < c->length - 1; i++) {
        int u = c->path[i];
        int v = c->path[i + 1];

        if (graph[u][v] == 0)
            return INF;

        cost += graph[u][v];
    }

    return cost;
}

void evaluate(Chromosome *c) {
    c->cost = calculateCost(c);

    if (c->cost == INF)
        c->fitness = 0;
    else
        c->fitness = 1.0f / (1.0f + c->cost);
}

int contains(Chromosome *c, int router) {
    for (int i = 0; i < c->length; i++) {
        if (c->path[i] == router)
            return 1;
    }

    return 0;
}

int createRandomRoute(Chromosome *c) {
    c->length = 1;
    c->path[0] = source;

    for (int i = 0; i < N; i++)
        visited[i] = 0;

    visited[source] = 1;

    for (int step = 0; step < N; step++) {
        int current = c->path[c->length - 1];

        if (current == destination) {
            evaluate(c);
            return 1;
        }

        int neighbors[N];
        int count = 0;

        for (int i = 0; i < N; i++) {
            if (graph[current][i] > 0 && !visited[i])
                neighbors[count++] = i;
        }

        if (count == 0)
            return 0;

        int next = neighbors[rand() % count];

        c->path[c->length++] = next;
        visited[next] = 1;
    }

    return 0;
}

void initializePopulation() {
    for (int i = 0; i < POP; i++) {
        int attempts = 0;

        while (attempts < 1000) {
            if (createRandomRoute(&population[i]))
                break;

            attempts++;
        }

        if (attempts == 1000) {
            printf("Unable to generate enough valid routes.\n");
            exit(1);
        }
    }
}

void printRoute(Chromosome c) {
    for (int i = 0; i < c.length; i++) {
        printf("R%d", c.path[i] + 1);

        if (i < c.length - 1)
            printf(" -> ");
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

int findCommonRouter(Chromosome *p1, Chromosome *p2) {
    int common[MAX_PATH];
    int count = 0;

    for (int i = 1; i < p1->length - 1; i++) {
        for (int j = 1; j < p2->length - 1; j++) {
            if (p1->path[i] == p2->path[j]) {
                common[count++] = p1->path[i];
                break;
            }
        }
    }

    if (count == 0)
        return -1;

    return common[rand() % count];
}

int crossover(Chromosome p1, Chromosome p2,
              Chromosome *child) {
    int common = findCommonRouter(&p1, &p2);

    if (common == -1)
        return 0;

    int index1 = 0, index2 = 0;

    for (int i = 0; i < p1.length; i++) {
        if (p1.path[i] == common)
            index1 = i;
    }

    for (int i = 0; i < p2.length; i++) {
        if (p2.path[i] == common)
            index2 = i;
    }

    child->length = 0;

    for (int i = 0; i <= index1; i++)
        child->path[child->length++] = p1.path[i];

    for (int i = index2 + 1; i < p2.length; i++) {
        if (contains(child, p2.path[i]))
            return 0;

        child->path[child->length++] = p2.path[i];
    }

    if (child->path[child->length - 1] != destination)
        return 0;

    evaluate(child);

    return child->cost != INF;
}

void mutation(Chromosome *c) {
    if (c->length <= 2)
        return;

    int position = 1 + rand() % (c->length - 2);
    int current = c->path[position];

    int neighbors[N];
    int count = 0;

    for (int i = 0; i < N; i++) {
        if (graph[c->path[position - 1]][i] > 0 &&
            graph[i][c->path[position + 1]] > 0 &&
            !contains(c, i) &&
            i != source && i != destination) {
            neighbors[count++] = i;
        }
    }

    if (count > 0)
        c->path[position] = neighbors[rand() % count];

    evaluate(c);
}

void copyChromosome(Chromosome *destination,
                    Chromosome source) {
    *destination = source;
}

int main() {
    srand(time(NULL));

    printf("GENETIC ALGORITHM - NETWORK ROUTING\n");

    int edges;

    printf("\nEnter number of routers: %d\n", N);
    printf("Enter number of network links: ");
    scanf("%d", &edges);

    if (edges <= 0 || edges > N * (N - 1) / 2) {
        printf("Invalid number of links.\n");
        return 1;
    }

    printf("\nEnter links (Router1 Router2 Cost):\n");

    for (int i = 0; i < edges; i++) {
        int u, v, cost;

        scanf("%d %d %d", &u, &v, &cost);

        if (u < 1 || u > N || v < 1 || v > N ||
            u == v || cost <= 0) {
            printf("Invalid link details.\n");
            return 1;
        }

        graph[u - 1][v - 1] = cost;
        graph[v - 1][u - 1] = cost;
    }

    printf("\nSource Router: R1");
    printf("\nDestination Router: R10\n");

    initializePopulation();

    printf("\nINITIAL POPULATION\n");

    for (int i = 0; i < 5; i++) {
        printf("Route %d: ", i + 1);
        printRoute(population[i]);
        printf(" | Cost: %d\n", population[i].cost);
    }

    for (int generation = 0; generation < GEN; generation++) {
        int elite = 0;

        for (int i = 1; i < POP; i++) {
            if (population[i].fitness >
                population[elite].fitness)
                elite = i;
        }

        copyChromosome(&newPopulation[0], population[elite]);

        for (int i = 1; i + 1 < POP; i += 2) {
            int p1 = selection();
            int p2 = selection();

            Chromosome child1, child2;

            int valid1 = crossover(population[p1],
                                   population[p2], &child1);

            int valid2 = crossover(population[p2],
                                   population[p1], &child2);

            if (!valid1)
                copyChromosome(&child1, population[p1]);

            if (!valid2)
                copyChromosome(&child2, population[p2]);

            if (generation == 0 && i == 1) {
                printf("\nGENERATION 1 - GENETIC OPERATIONS\n");

                printf("\nSELECTION\n");
                printf("Parent 1: ");
                printRoute(population[p1]);
                printf(" | Cost: %d\n", population[p1].cost);

                printf("Parent 2: ");
                printRoute(population[p2]);
                printf(" | Cost: %d\n", population[p2].cost);

                printf("\nCROSSOVER\n");
                printf("Child 1: ");
                printRoute(child1);
                printf(" | Cost: %d\n", child1.cost);

                printf("Child 2: ");
                printRoute(child2);
                printf(" | Cost: %d\n", child2.cost);
            }

            if ((float)rand() / RAND_MAX < 0.15) {
                Chromosome before = child1;
                mutation(&child1);

                if (generation == 0 && i == 1) {
                    printf("\nMUTATION\n");
                    printf("Before: ");
                    printRoute(before);
                    printf("\nAfter:  ");
                    printRoute(child1);
                    printf("\nNew Cost: %d\n", child1.cost);
                }
            }

            if ((float)rand() / RAND_MAX < 0.15)
                mutation(&child2);

            newPopulation[i] = child1;
            newPopulation[i + 1] = child2;
        }

        for (int i = 0; i < POP; i++)
            population[i] = newPopulation[i];

        if ((generation + 1) % 50 == 0) {
            int best = 0;

            for (int i = 1; i < POP; i++) {
                if (population[i].fitness >
                    population[best].fitness)
                    best = i;
            }

            printf("\nGeneration %d | Minimum Cost: %d",
                   generation + 1, population[best].cost);
        }
    }

    int best = 0;

    for (int i = 1; i < POP; i++) {
        if (population[i].fitness >
            population[best].fitness)
            best = i;
    }

    printf("\n\nOPTIMIZED NETWORK ROUTE\n");

    printRoute(population[best]);

    printf("\nTotal Routing Cost: %d\n",
           population[best].cost);

    return 0;
}
