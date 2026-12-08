/*
Real-world scenario: A college timetable generator must assign courses to available
time slots without violating scheduling constraints.

Problem statement
A department must schedule five courses:
 Course Faculty Student group
 AI      Faculty A Group 1
 CN      Faculty B Group 1
 DBMS Faculty A Group 2
 OS      Faculty C Group 2
 ML      Faculty B Group 3

There are four available time slots and three classrooms.
The same faculty member or student group cannot attend two courses simultaneously.

Tasks
 Implement a CSP algorithm to generate a valid timetable.
*/

#include <stdio.h>
#include <string.h>

#define MAX_COURSES 10
#define MAX_SLOTS 10
#define MAX_ROOMS 10

char course[MAX_COURSES][30];
char faculty[MAX_COURSES][30];
int group[MAX_COURSES];

int slot[MAX_COURSES];
int room[MAX_COURSES];

int n, slots, rooms;

int isSafe(int c, int s, int r)
{
    for (int i = 0; i < c; i++)
    {
        if (slot[i] == s)
        {
            if (strcmp(faculty[i], faculty[c]) == 0)
                return 0;

            if (group[i] == group[c])
                return 0;

            if (room[i] == r)
                return 0;
        }
    }

    return 1;
}

int solveCSP(int c)
{
    if (c == n)
        return 1;

    for (int s = 1; s <= slots; s++)
    {
        for (int r = 1; r <= rooms; r++)
        {
            if (isSafe(c, s, r))
            {
                slot[c] = s;
                room[c] = r;

                if (solveCSP(c + 1))
                    return 1;

                slot[c] = 0;
                room[c] = 0;
            }
        }
    }

    return 0;
}

int main()
{
    printf("COLLEGE TIMETABLE GENERATOR USING CSP\n");

    printf("\nEnter number of courses: ");
    scanf("%d", &n);

    printf("Enter number of time slots: ");
    scanf("%d", &slots);

    printf("Enter number of classrooms: ");
    scanf("%d", &rooms);

    if (n <= 0 || n > MAX_COURSES ||
        slots <= 0 || slots > MAX_SLOTS ||
        rooms <= 0 || rooms > MAX_ROOMS)
    {
        printf("\nInvalid input!\n");
        return 0;
    }

    printf("\nEnter course details:\n");

    for (int i = 0; i < n; i++)
    {
        printf("\nCourse %d name: ", i + 1);
        scanf("%29s", course[i]);

        printf("Faculty name: ");
        scanf("%29s", faculty[i]);

        printf("Student group number: ");
        scanf("%d", &group[i]);
    }

    printf("\n========== CSP CONSTRAINTS ==========\n");
    printf("C1: Same faculty cannot teach two courses simultaneously.\n");
    printf("C2: Same student group cannot attend two courses simultaneously.\n");
    printf("C3: One classroom can host only one course per time slot.\n");
    printf("C4: Every course must receive one time slot and classroom.\n");

    if (solveCSP(0))
    {
        printf("\n========== GENERATED TIMETABLE ==========\n");

        printf("\n%-12s %-15s %-12s %-12s %-10s\n",
               "Course", "Faculty", "Group", "Time Slot", "Room");

        for (int i = 0; i < n; i++)
        {
            printf("%-12s %-15s %-12d %-12d %-10d\n",
                   course[i], faculty[i], group[i],
                   slot[i], room[i]);
        }

        printf("\nTimetable generated successfully!\n");
    }
    else
    {
        printf("\nNo valid timetable found!\n");
    }

    return 0;
}
