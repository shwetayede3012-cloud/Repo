
/*
A logistics company has five delivery vehicles and ten delivery locations. Each vehicle
has a limited carrying capacity, and certain delivery locations have time restrictions.
Develop and implement CSP-based delivery assignment system.

Requirements:
    • Define delivery locations as variables.
    • Define vehicles as domains.
    • Ensure vehicle capacity constraints are satisfied.
    • Ensure delivery time restrictions are followed.
    • Generate a valid vehicle-to-delivery assignment.
*/
#include <stdio.h>

#define MAX_VEHICLES 5
#define MAX_DELIVERIES 10

int vehicles = MAX_VEHICLES;
int deliveries = MAX_DELIVERIES;

int capacity[MAX_VEHICLES];
int usedCapacity[MAX_VEHICLES];

int weight[MAX_DELIVERIES];
int deliveryTime[MAX_DELIVERIES];

int vehicleStart[MAX_VEHICLES];
int vehicleEnd[MAX_VEHICLES];

int assignment[MAX_DELIVERIES];

int isSafe(int delivery, int vehicle)
{
    // Check vehicle capacity
    if (usedCapacity[vehicle] + weight[delivery] >
        capacity[vehicle])
        return 0;

    // Check delivery time restriction
    if (deliveryTime[delivery] < vehicleStart[vehicle] ||
        deliveryTime[delivery] > vehicleEnd[vehicle])
        return 0;

    return 1;
}

int solveCSP(int delivery)
{
    if (delivery == deliveries)
        return 1;

    for (int v = 0; v < vehicles; v++)
    {
        if (isSafe(delivery, v))
        {
            assignment[delivery] = v;
            usedCapacity[v] += weight[delivery];

            if (solveCSP(delivery + 1))
                return 1;

            usedCapacity[v] -= weight[delivery];
            assignment[delivery] = -1;
        }
    }

    return 0;
}

int main()
{
    printf("DELIVERY ASSIGNMENT USING CSP\n");

    printf("\nEnter vehicle capacities:\n");

    for (int i = 0; i < vehicles; i++)
    {
        printf("Vehicle V%d capacity: ", i + 1);
        scanf("%d", &capacity[i]);

        if (capacity[i] <= 0)
        {
            printf("Invalid vehicle capacity!\n");
            return 0;
        }

        usedCapacity[i] = 0;
    }

    printf("\nEnter vehicle delivery time windows (24-hour format):\n");

    for (int i = 0; i < vehicles; i++)
    {
        printf("\nVehicle V%d start time: ", i + 1);
        scanf("%d", &vehicleStart[i]);

        printf("Vehicle V%d end time: ", i + 1);
        scanf("%d", &vehicleEnd[i]);

        if (vehicleStart[i] < 0 || vehicleEnd[i] > 23 ||
            vehicleStart[i] > vehicleEnd[i])
        {
            printf("Invalid time window!\n");
            return 0;
        }
    }

    printf("\nEnter delivery details:\n");

    for (int i = 0; i < deliveries; i++)
    {
        printf("\nDelivery D%d\n", i + 1);

        printf("Enter delivery weight: ");
        scanf("%d", &weight[i]);

        printf("Enter required delivery time (0-23): ");
        scanf("%d", &deliveryTime[i]);

        if (weight[i] <= 0 ||
            deliveryTime[i] < 0 || deliveryTime[i] > 23)
        {
            printf("Invalid delivery details!\n");
            return 0;
        }

        assignment[i] = -1;
    }

    printf("\n========== CSP CONSTRAINTS ==========\n");

    printf("C1: Vehicle load must not exceed its carrying capacity.\n");
    printf("C2: Delivery must follow its specified time restriction.\n");
    printf("C3: Each delivery must be assigned to exactly one vehicle.\n");
    printf("C4: Vehicle must be available during the delivery time.\n");

    printf("\n========== VEHICLE DETAILS ==========\n");

    for (int i = 0; i < vehicles; i++)
    {
        printf("V%d: Capacity = %d, Time = %02d:00 to %02d:00\n",
               i + 1, capacity[i],
               vehicleStart[i], vehicleEnd[i]);
    }

    printf("\n========== DELIVERY DETAILS ==========\n");

    for (int i = 0; i < deliveries; i++)
    {
        printf("D%d: Weight = %d, Delivery Time = %02d:00\n",
               i + 1, weight[i], deliveryTime[i]);
    }

    if (solveCSP(0))
    {
        printf("\n========== FINAL DELIVERY ASSIGNMENT ==========\n");

        for (int i = 0; i < deliveries; i++)
        {
            printf("Delivery D%d -> Vehicle V%d\n",
                   i + 1, assignment[i] + 1);
        }

        printf("\n========== VEHICLE LOAD DETAILS ==========\n");

        for (int i = 0; i < vehicles; i++)
        {
            printf("Vehicle V%d: %d / %d capacity used\n",
                   i + 1, usedCapacity[i], capacity[i]);
        }

        printf("\nValid delivery assignment generated successfully!\n");
    }
    else
    {
        printf("\nNo valid delivery assignment found!\n");
    }

    return 0;
}
