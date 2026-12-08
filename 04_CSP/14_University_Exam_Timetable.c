/*
A university needs to prepare an examination timetable for five subjects: Artificial
Intelligence, Computer Networks, DBMS, Operating Systems and Machine Learning.
The examinations must be scheduled across three days with four available time slots
per day.
Some students have enrolled in multiple subjects, and therefore examinations for
those subjects must not be scheduled simultaneously.
Implement the CSP problem.
*/


#include <stdio.h>

#define MAX 20

char subject[MAX][30];
int conflict[MAX][MAX];
int assign[MAX];

int n, days, slots, total;

int isSafe(int sub, int slot)
{
    for (int i = 0; i < n; i++)
    {
        if (conflict[sub][i] == 1 && assign[i] == slot)
            return 0;
    }

    return 1;
}

int solveCSP(int sub)
{
    if (sub == n)
        return 1;

    for (int slot = 0; slot < total; slot++)
    {
        if (isSafe(sub, slot))
        {
            assign[sub] = slot;

            if (solveCSP(sub + 1))
                return 1;

            assign[sub] = -1;
        }
    }

    return 0;
}

int main()
{
    int m, a, b;

    printf("EXAMINATION TIMETABLE USING CSP\n");

    printf("\nEnter number of subjects: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX)
    {
        printf("Invalid number of subjects!\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        printf("Enter subject %d name: ", i + 1);
        scanf("%29s", subject[i]);
        assign[i] = -1;
    }

    printf("\nEnter number of days: ");
    scanf("%d", &days);

    printf("Enter slots per day: ");
    scanf("%d", &slots);

    if (days <= 0 || slots <= 0 || days * slots > MAX * MAX)
    {
        printf("Invalid days or slots!\n");
        return 0;
    }

    total = days * slots;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            conflict[i][j] = 0;
    }

    printf("\nEnter number of conflict pairs: ");
    scanf("%d", &m);

    printf("\nEnter conflicting subject numbers (1 to %d):\n", n);

    for (int i = 0; i < m; i++)
    {
        scanf("%d %d", &a, &b);

        if (a < 1 || a > n || b < 1 || b > n || a == b)
        {
            printf("Invalid pair! Enter again: ");
            i--;
            continue;
        }

        conflict[a - 1][b - 1] = 1;
        conflict[b - 1][a - 1] = 1;
    }

    printf("\n========== CSP CONSTRAINTS ==========\n");

    printf("1. Conflicting subjects cannot have the same time slot.\n");
    printf("2. Each subject must be assigned one available time slot.\n");
    printf("3. Available slots = Days x Slots per day = %d\n", total);

    printf("\n========== CONFLICT PAIRS ==========\n");

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (conflict[i][j] == 1)
                printf("%s - %s\n", subject[i], subject[j]);
        }
    }

    if (solveCSP(0))
    {
        printf("\n========== EXAMINATION TIMETABLE ==========\n");

        for (int d = 0; d < days; d++)
        {
            printf("\nDay %d:\n", d + 1);

            for (int s = 0; s < slots; s++)
            {
                int current = d * slots + s;
                int found = 0;

                printf("Slot %d: ", s + 1);

                for (int i = 0; i < n; i++)
                {
                    if (assign[i] == current)
                    {
                        printf("%s ", subject[i]);
                        found = 1;
                    }
                }

                if (!found)
                    printf("No Exam");

                printf("\n");
            }
        }

        printf("\nTimetable generated successfully!\n");
    }
    else
    {
        printf("\nNo valid timetable found!\n");
    }

    return 0;
}
