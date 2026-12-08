
/*
A smart home assistant must prepare a house for a resident's arrival. The required
conditions are:
    • Lights must be switched ON.
    • Air conditioning must be switched ON.
    • Main door must be unlocked.
    • Curtains must be opened.
Design and implement a planning system using Goal Stack Planning.
*/
#include <stdio.h>
#include <string.h>

#define MAX 50

char stack[MAX][50];
char plan[MAX][50];

int top = -1;
int planCount = 0;

int lights, ac, door, curtains;

void displayStack()
{
    printf("\n---------- CURRENT STACK ----------\n");

    if (top == -1)
        printf("Stack is EMPTY\n");

    for (int i = top; i >= 0; i--)
        printf("| %s |\n", stack[i]);

    printf("-----------------------------------\n");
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

int isSatisfied(char goal[])
{
    if (strcmp(goal, "LIGHTS_ON") == 0)
        return lights;

    if (strcmp(goal, "AC_ON") == 0)
        return ac;

    if (strcmp(goal, "DOOR_UNLOCKED") == 0)
        return door;

    if (strcmp(goal, "CURTAINS_OPEN") == 0)
        return curtains;

    return 0;
}

void addToPlan(char action[])
{
    strcpy(plan[planCount++], action);

    printf("\nACTION ADDED TO PLAN: %s\n", action);
}

void executeOperator(char op[])
{
    printf("\n========== EXECUTING OPERATOR ==========\n");

    if (strcmp(op, "SWITCH_ON_LIGHTS") == 0)
    {
        printf("Effect: Lights switched ON\n");
        lights = 1;
    }
    else if (strcmp(op, "SWITCH_ON_AC") == 0)
    {
        printf("Effect: Air conditioning switched ON\n");
        ac = 1;
    }
    else if (strcmp(op, "UNLOCK_DOOR") == 0)
    {
        printf("Effect: Main door unlocked\n");
        door = 1;
    }
    else if (strcmp(op, "OPEN_CURTAINS") == 0)
    {
        printf("Effect: Curtains opened\n");
        curtains = 1;
    }

    addToPlan(op);
}

void goalStackPlanning()
{
    char item[50];

    // Push goals in reverse order
    push("CURTAINS_OPEN");
    push("DOOR_UNLOCKED");
    push("AC_ON");
    push("LIGHTS_ON");

    printf("\n========== GOAL STACK PROCESSING ==========\n");

    while (top >= 0)
    {
        strcpy(item, stack[top]);

        // Check whether top element is an operator
        if (strncmp(item, "OP_", 3) == 0)
        {
            pop();

            executeOperator(item + 3);
        }
        else
        {
            // Check whether the condition is satisfied
            if (isSatisfied(item))
            {
                printf("\nCONDITION ALREADY SATISFIED: %s\n", item);
                pop();
            }
            else
            {
                printf("\nCONDITION NOT SATISFIED: %s\n", item);

                pop();

                if (strcmp(item, "LIGHTS_ON") == 0)
                    push("OP_SWITCH_ON_LIGHTS");

                else if (strcmp(item, "AC_ON") == 0)
                    push("OP_SWITCH_ON_AC");

                else if (strcmp(item, "DOOR_UNLOCKED") == 0)
                    push("OP_UNLOCK_DOOR");

                else if (strcmp(item, "CURTAINS_OPEN") == 0)
                    push("OP_OPEN_CURTAINS");
            }
        }
    }
}

int main()
{
    char ch;

    printf("SMART HOME ASSISTANT - GOAL STACK PLANNING\n");

    printf("\n========== ENTER INITIAL STATE ==========\n");

    printf("Are lights ON? (Y/N): ");
    scanf(" %c", &ch);
    lights = (ch == 'Y' || ch == 'y');

    printf("Is AC ON? (Y/N): ");
    scanf(" %c", &ch);
    ac = (ch == 'Y' || ch == 'y');

    printf("Is main door unlocked? (Y/N): ");
    scanf(" %c", &ch);
    door = (ch == 'Y' || ch == 'y');

    printf("Are curtains OPEN? (Y/N): ");
    scanf(" %c", &ch);
    curtains = (ch == 'Y' || ch == 'y');

    printf("\n========== INITIAL STATE ==========\n");

    printf("Lights: %s\n", lights ? "ON" : "OFF");
    printf("Air Conditioning: %s\n", ac ? "ON" : "OFF");
    printf("Main Door: %s\n", door ? "UNLOCKED" : "LOCKED");
    printf("Curtains: %s\n", curtains ? "OPEN" : "CLOSED");

    printf("\n========== GOAL STATE ==========\n");

    printf("Lights must be ON\n");
    printf("Air Conditioning must be ON\n");
    printf("Main Door must be UNLOCKED\n");
    printf("Curtains must be OPEN\n");

    printf("\n========== GOAL STACK PLANNING ==========\n");

    goalStackPlanning();

    printf("\n========== FINAL PLAN ==========\n");

    if (planCount == 0)
        printf("No actions required. All goals already satisfied.\n");

    for (int i = 0; i < planCount; i++)
        printf("%d. %s\n", i + 1, plan[i]);

    printf("\n========== FINAL STATE ==========\n");

    printf("Lights: %s\n", lights ? "ON" : "OFF");
    printf("Air Conditioning: %s\n", ac ? "ON" : "OFF");
    printf("Main Door: %s\n", door ? "UNLOCKED" : "LOCKED");
    printf("Curtains: %s\n", curtains ? "OPEN" : "CLOSED");

    if (lights && ac && door && curtains)
        printf("\nALL GOALS ACHIEVED SUCCESSFULLY!\n");
    else
        printf("\nGOALS NOT ACHIEVED!\n");

    return 0;
}
