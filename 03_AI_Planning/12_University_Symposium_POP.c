
/*
Problem Statement:

A university is organizing a technical symposium.
Several tasks must be completed, including venue booking,
speaker confirmation, invitation distribution, equipment
installation and final event preparation.

Implement Partial Order Planning to generate an execution plan.
*/

#include <stdio.h>
#include <string.h>

#define N 7

char *steps[N] = {
    "START",
    "VENUE_BOOKING",
    "SPEAKER_CONFIRMATION",
    "INVITATION_DISTRIBUTION",
    "EQUIPMENT_INSTALLATION",
    "FINAL_EVENT_PREPARATION",
    "FINISH"
};

int graph[N][N] = {0};
int indegree[N] = {0};

void addOrder(int before, int after)
{
    if (graph[before][after] == 0)
    {
        graph[before][after] = 1;
        indegree[after]++;
    }
}

void displayOrderingConstraints()
{
    printf("\n========== PARTIAL ORDER CONSTRAINTS ==========\n");

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (graph[i][j])
            {
                printf("%s  -->  %s\n", steps[i], steps[j]);
            }
        }
    }
}

void displayIndependentTasks()
{
    printf("\n========== INDEPENDENT TASKS ==========\n");

    printf("1. Venue Booking and Speaker Confirmation\n");
    printf("   These tasks can be performed independently.\n");

    printf("\n2. Invitation Distribution and Equipment Installation\n");
    printf("   These tasks can be performed independently\n");
    printf("   after venue booking and speaker confirmation.\n");
}

void generatePlan()
{
    int degree[N];
    int visited[N] = {0};
    int queue[N];
    int front = 0, rear = 0;
    int count = 0;
    int order[N];

    for (int i = 0; i < N; i++)
        degree[i] = indegree[i];

    // Find all steps with zero incoming dependencies
    for (int i = 0; i < N; i++)
    {
        if (degree[i] == 0)
            queue[rear++] = i;
    }

    // Topological sorting
    while (front < rear)
    {
        int current = queue[front++];

        if (visited[current])
            continue;

        visited[current] = 1;
        order[count++] = current;

        for (int j = 0; j < N; j++)
        {
            if (graph[current][j])
            {
                degree[j]--;

                if (degree[j] == 0)
                    queue[rear++] = j;
            }
        }
    }

    if (count != N)
    {
        printf("\nNo valid plan exists due to cyclic dependencies.\n");
        return;
    }

    printf("\n========== GENERATED PARTIAL ORDER PLAN ==========\n");

    for (int i = 0; i < count; i++)
    {
        printf("%d. %s\n", i, steps[order[i]]);
    }

    printf("\n========== FINAL EXECUTION SEQUENCE ==========\n");

    for (int i = 0; i < count; i++)
    {
        if (order[i] != 0 && order[i] != N - 1)
            printf("%d. Execute %s\n", 
                   i, steps[order[i]]);
    }

    printf("\nSYMPOSIUM PLANNING COMPLETED SUCCESSFULLY!\n");
}

int main()
{
    char eventName[50];

    printf("TECHNICAL SYMPOSIUM - PARTIAL ORDER PLANNING\n");

    printf("\nEnter symposium name: ");
    scanf(" %49[^\n]", eventName);

    printf("\nSymposium: %s\n", eventName);

    /*
       Ordering Constraints:

       START -> All tasks

       Venue Booking -> Invitation Distribution
       Speaker Confirmation -> Invitation Distribution

       Venue Booking -> Equipment Installation

       Invitation Distribution -> Final Preparation
       Equipment Installation -> Final Preparation
       Speaker Confirmation -> Final Preparation

       Final Preparation -> FINISH
    */

    // START dependencies
    for (int i = 1; i <= 5; i++)
        addOrder(0, i);

    // Task dependencies
    addOrder(1, 3);
    addOrder(2, 3);
    addOrder(1, 4);

    addOrder(2, 5);
    addOrder(3, 5);
    addOrder(4, 5);

    // FINISH dependency
    addOrder(5, 6);

    displayOrderingConstraints();

    displayIndependentTasks();

    generatePlan();

    return 0;
}
