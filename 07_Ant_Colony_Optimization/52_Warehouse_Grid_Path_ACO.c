
/*
An automated robot operates in a warehouse and must transport packages between
storage locations while avoiding obstacles.
Develop an ACO-based pathfinding system to identify an efficient collision-free path.

Requirements:
    • Represent the warehouse as a 2D grid.
    • Define free cells and blocked cells.
    • Initialize pheromone values on possible movements.
    • Use distance to destination as heuristic information.
    • Implement ant movement and pheromone updating.
    • Identify the shortest feasible path.
    • Display the path on the warehouse grid.

Expected output: Optimized robot navigation path.
*/
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX 20
#define ANTS 50
#define ITERATIONS 200
#define MAX_STEPS 400
#define ALPHA 1.0
#define BETA 3.0
#define RHO 0.5
#define Q 100.0

int rows, cols;
int grid[MAX][MAX];

double pheromone[MAX][MAX][4];

int dr[4] = {-1, 1, 0, 0};
int dc[4] = {0, 0, -1, 1};

char *directions[] = {"UP", "DOWN", "LEFT", "RIGHT"};

int startR, startC, goalR, goalC;

int bestPathR[MAX_STEPS];
int bestPathC[MAX_STEPS];
int bestLength = 0;
double bestDistance = 1e100;

double randomValue(void) {
    return (double)rand() / ((double)RAND_MAX + 1.0);
}

int validCell(int r, int c) {
    return r >= 0 && r < rows &&
           c >= 0 && c < cols &&
           grid[r][c] == 0;
}

double heuristic(int r, int c, int nr, int nc) {
    return 1.0 / (1.0 +
        abs(goalR - nr) + abs(goalC - nc));
}

void initializePheromone(void) {
    int r, c, d;

    for (r = 0; r < rows; r++) {
        for (c = 0; c < cols; c++) {
            for (d = 0; d < 4; d++) {
                pheromone[r][c][d] = 1.0;
            }
        }
    }
}

int constructPath(int pathR[], int pathC[], double *pathLength) {
    int visited[MAX][MAX] = {0};
    int currentR = startR;
    int currentC = startC;
    int count = 0;
    int step;

    pathR[count] = currentR;
    pathC[count] = currentC;
    count++;

    visited[currentR][currentC] = 1;
    *pathLength = 0.0;

    for (step = 0; step < MAX_STEPS; step++) {
        double probability[4] = {0};
        double total = 0.0;
        double pick, cumulative = 0.0;
        int nextDirection = -1;
        int d;

        if (currentR == goalR && currentC == goalC)
            break;

        for (d = 0; d < 4; d++) {
            int nr = currentR + dr[d];
            int nc = currentC + dc[d];

            if (validCell(nr, nc) && !visited[nr][nc]) {
                double tau = pheromone[currentR][currentC][d];
                double eta = heuristic(currentR, currentC, nr, nc);

                probability[d] =
                    pow(tau, ALPHA) * pow(eta, BETA);

                total += probability[d];
            }
        }

        if (total <= 0.0 || !isfinite(total))
            return 0;

        pick = randomValue() * total;

        for (d = 0; d < 4; d++) {
            cumulative += probability[d];

            if (probability[d] > 0.0 && pick <= cumulative) {
                nextDirection = d;
                break;
            }
        }

        if (nextDirection == -1) {
            for (d = 3; d >= 0; d--) {
                if (probability[d] > 0.0) {
                    nextDirection = d;
                    break;
                }
            }
        }

        if (nextDirection == -1)
            return 0;

        currentR += dr[nextDirection];
        currentC += dc[nextDirection];

        visited[currentR][currentC] = 1;

        *pathLength += 1.0;

        pathR[count] = currentR;
        pathC[count] = currentC;
        count++;
    }

    if (currentR != goalR || currentC != goalC)
        return 0;

    return count;
}

void updatePheromone(int pathsR[ANTS][MAX_STEPS],
                     int pathsC[ANTS][MAX_STEPS],
                     int lengths[ANTS],
                     double distances[ANTS]) {
    int r, c, d, k, i;

    for (r = 0; r < rows; r++) {
        for (c = 0; c < cols; c++) {
            for (d = 0; d < 4; d++) {
                pheromone[r][c][d] *= (1.0 - RHO);

                if (pheromone[r][c][d] < 0.000001)
                    pheromone[r][c][d] = 0.000001;
            }
        }
    }

    for (k = 0; k < ANTS; k++) {
        if (lengths[k] == 0)
            continue;

        double deposit = Q / distances[k];

        for (i = 0; i < lengths[k] - 1; i++) {
            int r1 = pathsR[k][i];
            int c1 = pathsC[k][i];
            int r2 = pathsR[k][i + 1];
            int c2 = pathsC[k][i + 1];

            for (d = 0; d < 4; d++) {
                if (r1 + dr[d] == r2 &&
                    c1 + dc[d] == c2) {
                    pheromone[r1][c1][d] += deposit;
                    break;
                }
            }
        }
    }
}

void displayGrid(void) {
    int display[MAX][MAX] = {0};
    int r, c, i;

    for (i = 0; i < bestLength; i++)
        display[bestPathR[i]][bestPathC[i]] = 2;

    printf("\n========== WAREHOUSE PATH ==========\n\n");

    for (r = 0; r < rows; r++) {
        for (c = 0; c < cols; c++) {
            if (r == startR && c == startC)
                printf(" S ");
            else if (r == goalR && c == goalC)
                printf(" G ");
            else if (grid[r][c] == 1)
                printf(" # ");
            else if (display[r][c] == 2)
                printf(" * ");
            else
                printf(" . ");
        }
        printf("\n");
    }

    printf("\nS = Start | G = Goal | # = Obstacle\n");
    printf("* = Optimized Path | . = Free Cell\n");
}

int main(void) {
    int i, j, iteration;

    srand((unsigned int)time(NULL));

    printf("===== ACO WAREHOUSE ROBOT PATHFINDING =====\n");

    printf("\nEnter number of rows (2-%d): ", MAX);
    scanf("%d", &rows);

    printf("Enter number of columns (2-%d): ", MAX);
    scanf("%d", &cols);

    if (rows < 2 || rows > MAX || cols < 2 || cols > MAX) {
        printf("Invalid grid size.\n");
        return 1;
    }

    printf("\nEnter warehouse grid:\n");
    printf("0 = Free cell, 1 = Obstacle\n\n");

    for (i = 0; i < rows; i++) {
        printf("Row %d: ", i);

        for (j = 0; j < cols; j++) {
            scanf("%d", &grid[i][j]);

            if (grid[i][j] != 0 && grid[i][j] != 1) {
                printf("Invalid cell value.\n");
                return 1;
            }
        }
    }

    printf("\nEnter robot starting row and column: ");
    scanf("%d %d", &startR, &startC);

    printf("Enter package destination row and column: ");
    scanf("%d %d", &goalR, &goalC);

    if (!validCell(startR, startC) ||
        !validCell(goalR, goalC) ||
        (startR == goalR && startC == goalC)) {
        printf("Invalid start or destination position.\n");
        return 1;
    }

    initializePheromone();

    for (iteration = 0; iteration < ITERATIONS; iteration++) {
        int pathsR[ANTS][MAX_STEPS];
        int pathsC[ANTS][MAX_STEPS];
        int lengths[ANTS] = {0};
        double distances[ANTS] = {0};

        for (i = 0; i < ANTS; i++) {
            int pathR[MAX_STEPS];
            int pathC[MAX_STEPS];
            double pathLength;

            int count = constructPath(pathR, pathC, &pathLength);

            if (count > 0) {
                lengths[i] = count;
                distances[i] = pathLength;

                for (j = 0; j < count; j++) {
                    pathsR[i][j] = pathR[j];
                    pathsC[i][j] = pathC[j];
                }

                if (pathLength < bestDistance) {
                    bestDistance = pathLength;
                    bestLength = count;

                    for (j = 0; j < count; j++) {
                        bestPathR[j] = pathR[j];
                        bestPathC[j] = pathC[j];
                    }
                }
            }
        }

        updatePheromone(pathsR, pathsC, lengths, distances);

        if ((iteration + 1) % 20 == 0) {
            if (bestLength > 0)
                printf("Iteration %3d | Best Path Length = %.0f\n",
                       iteration + 1, bestDistance);
            else
                printf("Iteration %3d | No path found yet.\n",
                       iteration + 1);
        }
    }

    if (bestLength == 0) {
        printf("\nNo collision-free path found.\n");
    } else {
        printf("\n========== OPTIMIZED ROBOT PATH ==========\n");

        printf("Robot Path:\n");

        for (i = 0; i < bestLength; i++) {
            printf("(%d,%d)", bestPathR[i], bestPathC[i]);

            if (i < bestLength - 1)
                printf(" -> ");
        }

        printf("\nTotal Path Distance: %.0f steps\n", bestDistance);

        displayGrid();
    }

    printf("\n===========================================\n");

    return 0;
}
