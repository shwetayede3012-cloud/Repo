
/*
A delivery company operates 10 electric vehicles to deliver packages to 30 customers.
Each vehicle has a limited battery capacity, and the delivery locations have different
energy requirements.
Develop a Genetic Algorithm to minimize the total energy consumption while satisfying
delivery requirements.

Requirements:
    • Represent vehicle routes as chromosomes.
    • Define fitness based on total energy consumption.
    • Include vehicle capacity and battery constraints.
    • Apply crossover and mutation.
    • Ensure all customers are assigned to vehicles.
    • Display the optimized delivery routes and energy consumption.

Expected output: Energy-efficient vehicle allocation and delivery routes.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define VEHICLES 10
#define CUSTOMERS 30
#define POP 101
#define GEN 500
#define MUTATION_RATE 0.10
#define PENALTY 1000000.0

double battery[VEHICLES];
double energy[CUSTOMERS];
double distance[VEHICLES][CUSTOMERS];

typedef struct {
    int route[CUSTOMERS];
    int vehicle[CUSTOMERS];
    double totalEnergy;
    double fitness;
    int valid;
} Individual;

void evaluate(Individual *p) {
    int i, v;
    double used[VEHICLES] = {0};
    double total = 0;
    int assigned[CUSTOMERS] = {0};

    p->valid = 1;

    for (i = 0; i < CUSTOMERS; i++) {
        int customer = p->route[i];
        v = p->vehicle[i];

        if (customer < 0 || customer >= CUSTOMERS ||
            v < 0 || v >= VEHICLES ||
            assigned[customer]) {
            p->valid = 0;
            p->fitness = 0;
            p->totalEnergy = PENALTY;
            return;
        }

        assigned[customer] = 1;
        used[v] += energy[customer];
        total += distance[v][customer];
    }

    for (i = 0; i < VEHICLES; i++) {
        if (used[i] > battery[i]) {
            p->valid = 0;
            p->fitness = 0;
            p->totalEnergy = PENALTY;
            return;
        }
    }

    p->totalEnergy = total;

    if (total == 0) {
        p->fitness = 1;
    } else {
        p->fitness = 1.0 / (1.0 + total);
    }
}

void initialize(Individual population[]) {
    int i, j, k, temp;

    for (i = 0; i < POP; i++) {
        for (j = 0; j < CUSTOMERS; j++) {
            population[i].route[j] = j;
            population[i].vehicle[j] = rand() % VEHICLES;
        }

        for (j = CUSTOMERS - 1; j > 0; j--) {
            k = rand() % (j + 1);

            temp = population[i].route[j];
            population[i].route[j] = population[i].route[k];
            population[i].route[k] = temp;
        }

        evaluate(&population[i]);
    }
}

int selectParent(Individual population[]) {
    int i, best, candidate;

    best = rand() % POP;

    for (i = 1; i < 3; i++) {
        candidate = rand() % POP;

        if (population[candidate].fitness >
            population[best].fitness) {
            best = candidate;
        }
    }

    return best;
}

void crossover(Individual *p1, Individual *p2,
               Individual *c1, Individual *c2) {
    int start, end, i, pos;
    int used1[CUSTOMERS] = {0};
    int used2[CUSTOMERS] = {0};

    start = rand() % CUSTOMERS;
    end = rand() % CUSTOMERS;

    if (start > end) {
        int temp = start;
        start = end;
        end = temp;
    }

    for (i = 0; i < CUSTOMERS; i++) {
        c1->route[i] = -1;
        c2->route[i] = -1;
    }

    for (i = start; i <= end; i++) {
        c1->route[i] = p1->route[i];
        c2->route[i] = p2->route[i];

        used1[p1->route[i]] = 1;
        used2[p2->route[i]] = 1;
    }

    pos = (end + 1) % CUSTOMERS;

    for (i = 0; i < CUSTOMERS; i++) {
        int gene = p2->route[(end + 1 + i) % CUSTOMERS];

        if (!used1[gene]) {
            c1->route[pos] = gene;
            used1[gene] = 1;
            pos = (pos + 1) % CUSTOMERS;
        }
    }

    pos = (end + 1) % CUSTOMERS;

    for (i = 0; i < CUSTOMERS; i++) {
        int gene = p1->route[(end + 1 + i) % CUSTOMERS];

        if (!used2[gene]) {
            c2->route[pos] = gene;
            used2[gene] = 1;
            pos = (pos + 1) % CUSTOMERS;
        }
    }

    for (i = 0; i < CUSTOMERS; i++) {
        if (rand() % 2) {
            c1->vehicle[i] = p1->vehicle[i];
            c2->vehicle[i] = p2->vehicle[i];
        } else {
            c1->vehicle[i] = p2->vehicle[i];
            c2->vehicle[i] = p1->vehicle[i];
        }
    }
}

void mutation(Individual *p, int force) {
    int a, b, temp;

    if (force || (double)rand() / RAND_MAX < MUTATION_RATE) {
        a = rand() % CUSTOMERS;
        b = rand() % CUSTOMERS;

        while (a == b) {
            b = rand() % CUSTOMERS;
        }

        temp = p->route[a];
        p->route[a] = p->route[b];
        p->route[b] = temp;
    }

    if (force || (double)rand() / RAND_MAX < MUTATION_RATE) {
        a = rand() % CUSTOMERS;
        p->vehicle[a] = rand() % VEHICLES;
    }
}

void displayIndividual(Individual p) {
    int i;

    for (i = 0; i < CUSTOMERS; i++) {
        printf("C%d ", p.route[i] + 1);
    }

    printf("\n");
}

void displayRoutes(Individual best) {
    int v, i, found;

    for (v = 0; v < VEHICLES; v++) {
        double used = 0;
        found = 0;

        printf("\nVehicle %d: ", v + 1);
        printf("Warehouse");

        for (i = 0; i < CUSTOMERS; i++) {
            if (best.vehicle[i] == v) {
                printf(" -> C%d", best.route[i] + 1);
                used += energy[best.route[i]];
                found = 1;
            }
        }

        if (!found) {
            printf(" -> No deliveries");
        }

        printf(" -> Warehouse\n");
        printf("Energy Required: %.2f / Battery Capacity: %.2f\n",
               used, battery[v]);
    }
}

int main() {
    Individual population[POP], newPopulation[POP];
    Individual best;
    int i, j, generation;
    int p1, p2;

    srand((unsigned int)time(NULL));

    printf("ELECTRIC VEHICLE ROUTE OPTIMIZATION USING GA\n");

    printf("\nEnter battery capacity of 10 vehicles:\n");

    for (i = 0; i < VEHICLES; i++) {
        printf("Vehicle %d: ", i + 1);
        scanf("%lf", &battery[i]);
    }

    printf("\nEnter energy requirement of 30 customers:\n");

    for (i = 0; i < CUSTOMERS; i++) {
        printf("Customer C%d: ", i + 1);
        scanf("%lf", &energy[i]);
    }

    printf("\nEnter energy consumption from each vehicle to each customer:\n");

    for (i = 0; i < VEHICLES; i++) {
        printf("\nVehicle %d:\n", i + 1);

        for (j = 0; j < CUSTOMERS; j++) {
            printf("Energy to C%d: ", j + 1);
            scanf("%lf", &distance[i][j]);
        }
    }

    initialize(population);

    best = population[0];

    for (i = 1; i < POP; i++) {
        if (population[i].fitness > best.fitness) {
            best = population[i];
        }
    }

    printf("\n========== INITIAL POPULATION ==========\n");

    for (i = 0; i < 5; i++) {
        printf("\nChromosome %d: ", i + 1);
        displayIndividual(population[i]);

        printf("Energy: %.2f\n", population[i].totalEnergy);
        printf("Fitness: %.6f\n", population[i].fitness);
    }

    for (generation = 0; generation < GEN; generation++) {
        int elite = 0;

        for (i = 1; i < POP; i++) {
            if (population[i].fitness >
                population[elite].fitness) {
                elite = i;
            }
        }

        newPopulation[0] = population[elite];

        for (i = 1; i + 1 < POP; i += 2) {
            p1 = selectParent(population);
            p2 = selectParent(population);

            if (generation == 0 && i == 1) {
                printf("\n========== SELECTION ==========\n");

                printf("Parent 1: ");
                displayIndividual(population[p1]);

                printf("Parent 2: ");
                displayIndividual(population[p2]);
            }

            crossover(
                &population[p1],
                &population[p2],
                &newPopulation[i],
                &newPopulation[i + 1]
            );

            if (generation == 0 && i == 1) {
                printf("\n========== CROSSOVER ==========\n");

                printf("Child 1: ");
                displayIndividual(newPopulation[i]);

                printf("Child 2: ");
                displayIndividual(newPopulation[i + 1]);

                printf("\n========== MUTATION ==========\n");

                printf("Before Mutation: ");
                displayIndividual(newPopulation[i]);
            }

            mutation(&newPopulation[i], generation == 0 && i == 1);
            mutation(&newPopulation[i + 1], 0);

            evaluate(&newPopulation[i]);
            evaluate(&newPopulation[i + 1]);

            if (generation == 0 && i == 1) {
                printf("After Mutation: ");
                displayIndividual(newPopulation[i]);
            }

            if (newPopulation[i].fitness > best.fitness) {
                best = newPopulation[i];
            }

            if (newPopulation[i + 1].fitness > best.fitness) {
                best = newPopulation[i + 1];
            }
        }

        newPopulation[POP - 1] = population[elite];

        for (i = 0; i < POP; i++) {
            population[i] = newPopulation[i];
        }

        if ((generation + 1) % 50 == 0) {
            printf("\nGeneration %d - Best Energy: %.2f\n",
                   generation + 1, best.totalEnergy);
        }
    }

    printf("\n========== OPTIMIZED VEHICLE ROUTES ==========\n");

    if (best.valid) {
        displayRoutes(best);

        printf("\nTotal Energy Consumption: %.2f\n",
               best.totalEnergy);

        printf("Fitness Score: %.6f\n", best.fitness);
    } else {
        printf("\nNo feasible solution found.\n");
        printf("Increase vehicle battery capacities or check input data.\n");
    }

    return 0;
}
