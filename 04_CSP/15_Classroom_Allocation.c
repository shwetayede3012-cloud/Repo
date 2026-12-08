
/*
A university has five classrooms and six courses that must be conducted during the
same time period. Each classroom has a different seating capacity, and each course
has a specified student strength.
Develop and implement a CSP-based classroom allocation system.

Requirements:
    • Define courses as variables.
    • Define available classrooms as domains.
    • Ensure that each course is allocated a classroom with sufficient capacity.
    • Ensure that no classroom is allocated to more than one course simultaneously.
    • Generate a valid classroom allocation.
*/
#include <stdio.h>

#define MAX_COURSES 20
#define MAX_ROOMS 20

int n, m;

char course[MAX_COURSES][30];
char classroom[MAX_ROOMS][30];

int students[MAX_COURSES];
int capacity[MAX_ROOMS];

int allocation[MAX_COURSES];
int used[MAX_ROOMS];

int isSafe(int c, int room)
{
    if (capacity[room] < students[c])
        return 0;

    if (used[room] == 1)
        return 0;

    return 1;
}

int solveCSP(int c)
{
    if (c == n)
        return 1;

    for (int room = 0; room < m; room++)
    {
        if (isSafe(c, room))
        {
            allocation[c] = room;
            used[room] = 1;

            if (solveCSP(c + 1))
                return 1;

            allocation[c] = -1;
            used[room] = 0;
        }
    }

    return 0;
}

int main()
{
    printf("CLASSROOM ALLOCATION USING CSP\n");

    printf("\nEnter number of courses: ");
    scanf("%d", &n);

    printf("Enter number of classrooms: ");
    scanf("%d", &m);

    if (n <= 0 || n > MAX_COURSES ||
        m <= 0 || m > MAX_ROOMS)
    {
        printf("Invalid number of courses or classrooms!\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        printf("\nEnter course %d name: ", i + 1);
        scanf("%29s", course[i]);

        printf("Enter student strength: ");
        scanf("%d", &students[i]);

        if (students[i] <= 0)
        {
            printf("Invalid student strength!\n");
            return 0;
        }

        allocation[i] = -1;
    }

    printf("\nEnter classroom details:\n");

    for (int i = 0; i < m; i++)
    {
        printf("\nEnter classroom %d name: ", i + 1);
        scanf("%29s", classroom[i]);

        printf("Enter seating capacity: ");
        scanf("%d", &capacity[i]);

        if (capacity[i] <= 0)
        {
            printf("Invalid classroom capacity!\n");
            return 0;
        }

        used[i] = 0;
    }

    printf("\n========== CSP CONSTRAINTS ==========\n");

    printf("C1: Classroom capacity must be >= course student strength.\n");
    printf("C2: A classroom can be allocated to only one course at a time.\n");

    printf("\n========== COURSE DETAILS ==========\n");

    for (int i = 0; i < n; i++)
    {
        printf("%s: %d students\n", course[i], students[i]);
    }

    printf("\n========== CLASSROOM DETAILS ==========\n");

    for (int i = 0; i < m; i++)
    {
        printf("%s: Capacity %d\n", classroom[i], capacity[i]);
    }

    if (n > m)
    {
        printf("\nNo valid allocation possible!\n");
        printf("More courses than available classrooms.\n");
        return 0;
    }

    if (solveCSP(0))
    {
        printf("\n========== CLASSROOM ALLOCATION ==========\n");

        for (int i = 0; i < n; i++)
        {
            int room = allocation[i];

            printf("\nCourse: %s\n", course[i]);
            printf("Students: %d\n", students[i]);
            printf("Allocated Classroom: %s\n", classroom[room]);
            printf("Classroom Capacity: %d\n", capacity[room]);
        }

        printf("\nValid classroom allocation generated successfully!\n");
    }
    else
    {
        printf("\nNo valid classroom allocation found!\n");
    }

    return 0;
}
