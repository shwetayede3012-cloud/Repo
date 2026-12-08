
/*
A hospital needs to assign employees to morning, afternoon and night shifts for a
particular day.
Each employee has availability constraints, and every shift requires a minimum
number of employees.
Develop and implement a CSP-based employee scheduling system.

Requirements:
    • Define employees as variables.
    • Define available shifts as domains.
    • Ensure that employees are assigned only to available shifts.
    • Ensure minimum staffing requirements are satisfied.
    • Generate a valid shift schedule.
*/
#include <stdio.h>

#define MAX 20
#define SHIFTS 3

char *shiftName[SHIFTS] = {
    "Morning", "Afternoon", "Night"
};

char employee[MAX][30];
int availability[MAX][SHIFTS];
int assignment[MAX];
int minimum[SHIFTS];
int count[SHIFTS];

int n;

int isSafe(int emp, int shift)
{
    if (availability[emp][shift] == 0)
        return 0;

    return 1;
}

int solveCSP(int emp)
{
    if (emp == n)
    {
        for (int i = 0; i < SHIFTS; i++)
        {
            if (count[i] < minimum[i])
                return 0;
        }

        return 1;
    }

    for (int shift = 0; shift < SHIFTS; shift++)
    {
        if (isSafe(emp, shift))
        {
            assignment[emp] = shift;
            count[shift]++;

            if (solveCSP(emp + 1))
                return 1;

            count[shift]--;
            assignment[emp] = -1;
        }
    }

    return 0;
}

int main()
{
    printf("HOSPITAL EMPLOYEE SCHEDULING USING CSP\n");

    printf("\nEnter number of employees: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX)
    {
        printf("Invalid number of employees!\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        printf("\nEnter employee %d name: ", i + 1);
        scanf("%29s", employee[i]);

        assignment[i] = -1;
    }

    printf("\nEnter minimum employees required for each shift:\n");

    for (int i = 0; i < SHIFTS; i++)
    {
        printf("%s shift: ", shiftName[i]);
        scanf("%d", &minimum[i]);

        if (minimum[i] < 0)
        {
            printf("Invalid minimum staffing requirement!\n");
            return 0;
        }

        count[i] = 0;
    }

    printf("\nEnter employee availability (1 = Available, 0 = Not Available)\n");

    for (int i = 0; i < n; i++)
    {
        printf("\nAvailability of %s:\n", employee[i]);

        for (int j = 0; j < SHIFTS; j++)
        {
            printf("%s: ", shiftName[j]);
            scanf("%d", &availability[i][j]);

            if (availability[i][j] != 0 &&
                availability[i][j] != 1)
            {
                printf("Invalid input! Enter 0 or 1.\n");
                return 0;
            }
        }
    }

    printf("\n========== CSP CONSTRAINTS ==========\n");

    printf("C1: Employees can work only in available shifts.\n");
    printf("C2: Every employee must be assigned exactly one shift.\n");
    printf("C3: Each shift must satisfy minimum staffing requirements.\n");

    printf("\n========== MINIMUM STAFFING ==========\n");

    for (int i = 0; i < SHIFTS; i++)
    {
        printf("%s: Minimum %d employees\n",
               shiftName[i], minimum[i]);
    }

    printf("\n========== EMPLOYEE AVAILABILITY ==========\n");

    for (int i = 0; i < n; i++)
    {
        printf("%s: ", employee[i]);

        for (int j = 0; j < SHIFTS; j++)
        {
            if (availability[i][j] == 1)
                printf("%s ", shiftName[j]);
        }

        printf("\n");
    }

    int required = minimum[0] + minimum[1] + minimum[2];

    if (required > n)
    {
        printf("\nNo valid schedule! Not enough employees.\n");
        return 0;
    }

    if (solveCSP(0))
    {
        printf("\n========== FINAL SHIFT SCHEDULE ==========\n");

        for (int i = 0; i < SHIFTS; i++)
        {
            printf("\n%s Shift:\n", shiftName[i]);

            for (int j = 0; j < n; j++)
            {
                if (assignment[j] == i)
                    printf("- %s\n", employee[j]);
            }

            printf("Total Employees: %d\n", count[i]);
        }

        printf("\nValid employee schedule generated successfully!\n");
    }
    else
    {
        printf("\nNo valid employee schedule found!\n");
    }

    return 0;
}
