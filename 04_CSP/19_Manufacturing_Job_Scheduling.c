
/*
manufacturing company has multiple machines and several jobs. Each job consists of
a sequence of operations, and each operation requires a specific machine and
processing time.
Develop and implement a CSP-based job scheduling system.

Requirements:
    • Define job operations as variables.
    • Define possible starting times as domains.
    • Ensure that two operations do not use the same machine simultaneously.
    • Maintain the precedence order of operations.
    • Generate a valid schedule.
*/
#include <stdio.h>

#define MAX 10
#define MAX_TIME 100

int jobs, machines;

int machine[MAX][2];
int processing[MAX][2];
int start[MAX][2];

int occupied[MAX][MAX_TIME];

int isSafe(int job, int op, int time)
{
    int m = machine[job][op];
    int duration = processing[job][op];

    if (time + duration > MAX_TIME)
        return 0;

    // Check machine availability
    for (int t = time; t < time + duration; t++)
    {
        if (occupied[m][t] == 1)
            return 0;
    }

    // Check operation precedence
    if (op == 1)
    {
        if (time < start[job][0] + processing[job][0])
            return 0;
    }

    return 1;
}

int solveCSP(int job, int op)
{
    if (job == jobs)
        return 1;

    int nextJob = job;
    int nextOp = op + 1;

    if (nextOp == 2)
    {
        nextJob++;
        nextOp = 0;
    }

    for (int time = 0; time < MAX_TIME; time++)
    {
        if (isSafe(job, op, time))
        {
            start[job][op] = time;

            for (int t = time;
                 t < time + processing[job][op]; t++)
            {
                occupied[machine[job][op]][t] = 1;
            }

            if (solveCSP(nextJob, nextOp))
                return 1;

            for (int t = time;
                 t < time + processing[job][op]; t++)
            {
                occupied[machine[job][op]][t] = 0;
            }

            start[job][op] = -1;
        }
    }

    return 0;
}

int main()
{
    printf("JOB SCHEDULING USING CSP\n");

    printf("\nEnter number of jobs: ");
    scanf("%d", &jobs);

    printf("Enter number of machines: ");
    scanf("%d", &machines);

    if (jobs <= 0 || jobs > MAX ||
        machines <= 0 || machines > MAX)
    {
        printf("Invalid number of jobs or machines!\n");
        return 0;
    }

    for (int i = 0; i < machines; i++)
    {
        for (int t = 0; t < MAX_TIME; t++)
            occupied[i][t] = 0;
    }

    for (int i = 0; i < jobs; i++)
    {
        printf("\nJOB %d DETAILS\n", i + 1);

        for (int j = 0; j < 2; j++)
        {
            printf("\nOperation %d\n", j + 1);

            printf("Enter machine number (1 to %d): ", machines);
            scanf("%d", &machine[i][j]);

            printf("Enter processing time: ");
            scanf("%d", &processing[i][j]);

            if (machine[i][j] < 1 ||
                machine[i][j] > machines ||
                processing[i][j] <= 0 ||
                processing[i][j] >= MAX_TIME)
            {
                printf("Invalid operation details!\n");
                return 0;
            }

            machine[i][j]--;
            start[i][j] = -1;
        }
    }

    printf("\n========== CSP CONSTRAINTS ==========\n");

    printf("C1: Two operations cannot use the same machine simultaneously.\n");
    printf("C2: Each job's second operation starts after its first operation finishes.\n");
    printf("C3: Each operation uses its specified machine.\n");
    printf("C4: Each operation must complete within the scheduling time limit.\n");

    if (solveCSP(0, 0))
    {
        printf("\n========== FINAL JOB SCHEDULE ==========\n");

        for (int i = 0; i < jobs; i++)
        {
            printf("\nJob %d:\n", i + 1);

            for (int j = 0; j < 2; j++)
            {
                printf("Operation %d | Machine %d | Start: %d | End: %d\n",
                       j + 1,
                       machine[i][j] + 1,
                       start[i][j],
                       start[i][j] + processing[i][j]);
            }
        }

        printf("\nValid job schedule generated successfully!\n");
    }
    else
    {
        printf("\nNo valid schedule found!\n");
    }

    return 0;
}
