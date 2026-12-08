
/*
An automated warehouse robot must collect a package from Storage Area A, move it to
the loading area, and place it on a delivery vehicle.
Develop an AI planning system to determine the sequence of actions required to
achieve the goal. Implement Goal stack planning
*/
#include <stdio.h>
#include <string.h>

#define MAX 100

char stack[MAX][50];
char plan[MAX][50];

int top = -1;
int planCount = 0;

char package[30], storage[30], loading[30], vehicle[30];

int robotAtStorage = 1;
int robotAtLoading = 0;
int packageAtStorage = 1;
int handEmpty = 1;
int holding = 0;
int packageLoaded = 0;

void displayStack()
{
    printf("\n------ GOAL STACK (TOP TO BOTTOM) ------\n");

    if (top == -1)
        printf("Stack is EMPTY\n");

    for (int i = top; i >= 0; i--)
        printf("| %s |\n", stack[i]);

    printf("----------------------------------------\n");
}

void push(char item[])
{
    if (top == MAX - 1)
        return;

    strcpy(stack[++top], item);

    printf("\nPUSH: %s\n", item);
    displayStack();
}

void pop()
{
    if (top == -1)
        return;

    printf("\nPOP: %s\n", stack[top]);
    top--;

    displayStack();
}

int isSatisfied(char fact[])
{
    if (strcmp(fact, "ROBOT_AT_STORAGE") == 0)
        return robotAtStorage;

    if (strcmp(fact, "ROBOT_AT_LOADING") == 0)
        return robotAtLoading;

    if (strcmp(fact, "PACKAGE_AT_STORAGE") == 0)
        return packageAtStorage;

    if (strcmp(fact, "HAND_EMPTY") == 0)
        return handEmpty;

    if (strcmp(fact, "HOLDING_PACKAGE") == 0)
        return holding;

    if (strcmp(fact, "PACKAGE_ON_VEHICLE") == 0)
        return packageLoaded;

    return 0;
}

void addToPlan(char action[])
{
    strcpy(plan[planCount++], action);

    printf("\nACTION ADDED TO PLAN: %s\n", action);
}

int executeOperator(char op[])
{
    printf("\n========== EXECUTING %s ==========\n", op);

    if (strcmp(op, "PICK") == 0)
    {
        printf("Preconditions:\n");
        printf("Robot at storage: %s\n",
               robotAtStorage ? "TRUE" : "FALSE");
        printf("Package at storage: %s\n",
               packageAtStorage ? "TRUE" : "FALSE");
        printf("Hand empty: %s\n",
               handEmpty ? "TRUE" : "FALSE");

        if (robotAtStorage && packageAtStorage && handEmpty)
        {
            robotAtStorage = 1;
            packageAtStorage = 0;
            handEmpty = 0;
            holding = 1;

            printf("Effect: Robot picks up %s\n", package);
            addToPlan("PICK");
            return 1;
        }
    }

    else if (strcmp(op, "MOVE") == 0)
    {
        printf("Preconditions:\n");
        printf("Robot at storage: %s\n",
               robotAtStorage ? "TRUE" : "FALSE");
        printf("Holding package: %s\n",
               holding ? "TRUE" : "FALSE");

        if (robotAtStorage && holding)
        {
            robotAtStorage = 0;
            robotAtLoading = 1;

            printf("Effect: Robot moves to %s\n", loading);
            addToPlan("MOVE");
            return 1;
        }
    }

    else if (strcmp(op, "LOAD") == 0)
    {
        printf("Preconditions:\n");
        printf("Robot at loading: %s\n",
               robotAtLoading ? "TRUE" : "FALSE");
        printf("Holding package: %s\n",
               holding ? "TRUE" : "FALSE");

        if (robotAtLoading && holding)
        {
            holding = 0;
            handEmpty = 1;
            packageLoaded = 1;

            printf("Effect: %s placed on %s\n",
                   package, vehicle);

            addToPlan("LOAD");
            return 1;
        }
    }

    printf("Operator preconditions not satisfied!\n");
    return 0;
}

int goalStackPlanning()
{
    char item[50];
    char goal[50];

    push("PACKAGE_ON_VEHICLE");

    while (top >= 0)
    {
        strcpy(item, stack[top]);

        // Check whether the top element is an operator
        if (strncmp(item, "OP_", 3) == 0)
        {
            pop();

            if (!executeOperator(item + 3))
                return 0;
        }

        // Otherwise, check whether it is a condition
        else
        {
            if (isSatisfied(item))
            {
                printf("\nCONDITION SATISFIED: %s\n", item);
                pop();
            }
            else
            {
                strcpy(goal, item);

                printf("\nCONDITION NOT SATISFIED: %s\n", goal);

                pop();

                // Select operator for each unsatisfied goal

                if (strcmp(goal, "PACKAGE_ON_VEHICLE") == 0)
                {
                    printf("\nSelected Operator: LOAD\n");

                    push("OP_LOAD");
                    push("ROBOT_AT_LOADING");
                    push("HOLDING_PACKAGE");
                }

                else if (strcmp(goal, "ROBOT_AT_LOADING") == 0)
                {
                    printf("\nSelected Operator: MOVE\n");

                    push("OP_MOVE");
                    push("ROBOT_AT_STORAGE");
                    push("HOLDING_PACKAGE");
                }

                else if (strcmp(goal, "HOLDING_PACKAGE") == 0)
                {
                    printf("\nSelected Operator: PICK\n");

                    push("OP_PICK");
                    push("ROBOT_AT_STORAGE");
                    push("PACKAGE_AT_STORAGE");
                    push("HAND_EMPTY");
                }

                else
                {
                    printf("\nNo operator available for %s\n", goal);
                    return 0;
                }
            }
        }
    }

    return 1;
}

int main()
{
    char ch;

    printf("WAREHOUSE ROBOT - GOAL STACK PLANNING\n");

    printf("\nEnter package name: ");
    scanf("%29s", package);

    printf("Enter storage area: ");
    scanf("%29s", storage);

    printf("Enter loading area: ");
    scanf("%29s", loading);

    printf("Enter delivery vehicle: ");
    scanf("%29s", vehicle);

    printf("\n========== INITIAL STATE INPUT ==========\n");

    printf("Robot at storage area? (Y/N): ");
    scanf(" %c", &ch);
    robotAtStorage = (ch == 'Y' || ch == 'y');

    printf("Package at storage area? (Y/N): ");
    scanf(" %c", &ch);
    packageAtStorage = (ch == 'Y' || ch == 'y');

    printf("Robot hand empty? (Y/N): ");
    scanf(" %c", &ch);
    handEmpty = (ch == 'Y' || ch == 'y');

    printf("\n========== INITIAL STATE ==========\n");

    printf("Robot at storage: %s\n",
           robotAtStorage ? "TRUE" : "FALSE");

    printf("Package at storage: %s\n",
           packageAtStorage ? "TRUE" : "FALSE");

    printf("Hand empty: %s\n",
           handEmpty ? "TRUE" : "FALSE");

    printf("\n========== GOAL STACK PLANNING ==========\n");

    if (goalStackPlanning())
    {
        printf("\n========== FINAL PLAN ==========\n");

        for (int i = 0; i < planCount; i++)
            printf("%d. %s\n", i + 1, plan[i]);

        printf("\n========== FINAL STATE ==========\n");

        printf("Robot at loading: %s\n",
               robotAtLoading ? "TRUE" : "FALSE");

        printf("Package on vehicle: %s\n",
               packageLoaded ? "TRUE" : "FALSE");

        printf("Robot holding package: %s\n",
               holding ? "TRUE" : "FALSE");

        if (packageLoaded)
            printf("\nGOAL ACHIEVED SUCCESSFULLY!\n");
    }
    else
    {
        printf("\nGOAL NOT ACHIEVED!\n");
    }

    return 0;
}
