
/*
Problem 6: Airline Crew Assignment

An airline needs to assign pilots and cabin crew members to different flights. Each crew
member has specific qualifications, availability and duty-hour restrictions.
Develop and implement a CSP-based crew assignment system.

Requirements:
    • Define flights as variables.
    • Define eligible crew combinations as domains.
    • Ensure that crew members are qualified for assigned flights.
    • Prevent assignment of the same crew member to overlapping flights.
    • Satisfy crew availability and duty-hour constraints.
*/
#include <stdio.h>
#include <string.h>

#define MAX_FLIGHTS 10
#define MAX_CREW 20

typedef struct
{
    char name[30];
    char role;
    int maxDuty;
    int availability[MAX_FLIGHTS];
    int totalDuty;
} Crew;

typedef struct
{
    char name[30];
    int start;
    int end;
} Flight;

Flight flight[MAX_FLIGHTS];
Crew crew[MAX_CREW];

int pilot[MAX_FLIGHTS];
int cabin[MAX_FLIGHTS];

int n, c;

int isSafe(int f, int member)
{
    int duration = flight[f].end - flight[f].start;

    if (crew[member].availability[f] == 0)
        return 0;

    if (crew[member].totalDuty + duration > crew[member].maxDuty)
        return 0;

    for (int i = 0; i < f; i++)
    {
        if (pilot[i] == member || cabin[i] == member)
        {
            if (flight[f].start < flight[i].end &&
                flight[i].start < flight[f].end)
            {
                return 0;
            }
        }
    }

    return 1;
}

int solveCSP(int f)
{
    if (f == n)
        return 1;

    int duration = flight[f].end - flight[f].start;

    for (int p = 0; p < c; p++)
    {
        if (crew[p].role != 'P' || !isSafe(f, p))
            continue;

        pilot[f] = p;
        crew[p].totalDuty += duration;

        for (int k = 0; k < c; k++)
        {
            if (crew[k].role != 'C' || !isSafe(f, k))
                continue;

            cabin[f] = k;
            crew[k].totalDuty += duration;

            if (solveCSP(f + 1))
                return 1;

            crew[k].totalDuty -= duration;
            cabin[f] = -1;
        }

        crew[p].totalDuty -= duration;
        pilot[f] = -1;
    }

    return 0;
}

int main()
{
    printf("AIRLINE CREW ASSIGNMENT USING CSP\n");

    printf("\nEnter number of flights: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX_FLIGHTS)
    {
        printf("Invalid number of flights!\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        printf("\nEnter flight %d name: ", i + 1);
        scanf("%29s", flight[i].name);

        printf("Enter start time (0-23): ");
        scanf("%d", &flight[i].start);

        printf("Enter end time (1-24): ");
        scanf("%d", &flight[i].end);

        if (flight[i].start < 0 || flight[i].end > 24 ||
            flight[i].start >= flight[i].end)
        {
            printf("Invalid flight timings!\n");
            return 0;
        }

        pilot[i] = -1;
        cabin[i] = -1;
    }

    printf("\nEnter total number of crew members: ");
    scanf("%d", &c);

    if (c <= 0 || c > MAX_CREW)
    {
        printf("Invalid number of crew members!\n");
        return 0;
    }

    for (int i = 0; i < c; i++)
    {
        printf("\nEnter crew member %d name: ", i + 1);
        scanf("%29s", crew[i].name);

        printf("Enter role (P = Pilot, C = Cabin Crew): ");
        scanf(" %c", &crew[i].role);

        if (crew[i].role != 'P' && crew[i].role != 'C')
        {
            printf("Invalid crew role!\n");
            return 0;
        }

        printf("Enter maximum duty hours: ");
        scanf("%d", &crew[i].maxDuty);

        if (crew[i].maxDuty <= 0)
        {
            printf("Invalid duty hours!\n");
            return 0;
        }

        crew[i].totalDuty = 0;

        printf("Enter availability for each flight (1 = Yes, 0 = No):\n");

        for (int j = 0; j < n; j++)
        {
            printf("%s: ", flight[j].name);
            scanf("%d", &crew[i].availability[j]);

            if (crew[i].availability[j] != 0 &&
                crew[i].availability[j] != 1)
            {
                printf("Invalid availability!\n");
                return 0;
            }
        }
    }

    printf("\n========== CSP CONSTRAINTS ==========\n");

    printf("C1: Crew members must have the required qualification.\n");
    printf("C2: Crew members must be available for assigned flights.\n");
    printf("C3: A crew member cannot work on overlapping flights.\n");
    printf("C4: Total duty hours must not exceed maximum duty hours.\n");
    printf("C5: Each flight requires one pilot and one cabin crew member.\n");

    printf("\n========== FLIGHT DETAILS ==========\n");

    for (int i = 0; i < n; i++)
    {
        printf("%s: %02d:00 to %02d:00\n",
               flight[i].name, flight[i].start, flight[i].end);
    }

    printf("\n========== CREW DETAILS ==========\n");

    for (int i = 0; i < c; i++)
    {
        printf("%s - %s, Maximum Duty: %d hours\n",
               crew[i].name,
               crew[i].role == 'P' ? "Pilot" : "Cabin Crew",
               crew[i].maxDuty);
    }

    if (solveCSP(0))
    {
        printf("\n========== FINAL CREW ASSIGNMENT ==========\n");

        for (int i = 0; i < n; i++)
        {
            printf("\nFlight: %s\n", flight[i].name);

            printf("Pilot: %s\n", crew[pilot[i]].name);
            printf("Cabin Crew: %s\n", crew[cabin[i]].name);

            printf("Flight Duty: %d hours\n",
                   flight[i].end - flight[i].start);
        }

        printf("\n========== TOTAL DUTY HOURS ==========\n");

        for (int i = 0; i < c; i++)
        {
            printf("%s: %d / %d hours\n",
                   crew[i].name,
                   crew[i].totalDuty,
                   crew[i].maxDuty);
        }

        printf("\nValid crew assignment generated successfully!\n");
    }
    else
    {
        printf("\nNo valid crew assignment found!\n");
    }

    return 0;
}
