
/*
Problem Statement:

A hospital needs to plan the admission of a patient.
The patient must undergo registration, medical examination,
bed allocation and admission confirmation.

Design and implement a planning system using Goal Stack
Planning to generate a valid sequence of activities.
*/

#include <stdio.h>
#include <string.h>

#define MAX 100

char stack[MAX][50];
char plan[MAX][50];

int top = -1;
int planCount = 0;

char patient[30];

int registered = 0;
int examined = 0;
int bedAllocated = 0;
int admissionConfirmed = 0;

void displayStack()
{
    printf("\n---------- CURRENT GOAL STACK ----------\n");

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

int isSatisfied(char goal[])
{
    if (strcmp(goal, "REGISTERED") == 0)
        return registered;

    if (strcmp(goal, "EXAMINATION_DONE") == 0)
        return examined;

    if (strcmp(goal, "BED_ALLOCATED") == 0)
        return bedAllocated;

    if (strcmp(goal, "ADMISSION_CONFIRMED") == 0)
        return admissionConfirmed;

    return 0;
}

void addToPlan(char action[])
{
    strcpy(plan[planCount++], action);

    printf("\nACTION ADDED TO PLAN: %s\n", action);
}

int executeOperator(char op[])
{
    printf("\n========== EXECUTING OPERATOR ==========\n");

    if (strcmp(op, "REGISTER_PATIENT") == 0)
    {
        printf("Operator: Patient Registration\n");

        registered = 1;

        printf("Effect: Patient %s registered successfully.\n",
               patient);
    }

    else if (strcmp(op, "MEDICAL_EXAMINATION") == 0)
    {
        printf("Operator: Medical Examination\n");
        printf("Precondition: Patient must be registered.\n");

        if (!registered)
        {
            printf("Precondition failed!\n");
            return 0;
        }

        examined = 1;

        printf("Effect: Medical examination completed.\n");
    }

    else if (strcmp(op, "BED_ALLOCATION") == 0)
    {
        printf("Operator: Bed Allocation\n");
        printf("Precondition: Medical examination must be completed.\n");

        if (!examined)
        {
            printf("Precondition failed!\n");
            return 0;
        }

        bedAllocated = 1;

        printf("Effect: Hospital bed allocated successfully.\n");
    }

    else if (strcmp(op, "ADMISSION_CONFIRMATION") == 0)
    {
        printf("Operator: Admission Confirmation\n");
        printf("Precondition: Bed must be allocated.\n");

        if (!bedAllocated)
        {
            printf("Precondition failed!\n");
            return 0;
        }

        admissionConfirmed = 1;

        printf("Effect: Patient admission confirmed.\n");
    }

    else
    {
        printf("Unknown operator!\n");
        return 0;
    }

    addToPlan(op);
    return 1;
}

int goalStackPlanning()
{
    char item[50];

    // Push the final goal
    push("ADMISSION_CONFIRMED");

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

                // Select operator according to the goal

                if (strcmp(item, "ADMISSION_CONFIRMED") == 0)
                {
                    printf("\nSelected Operator: ADMISSION_CONFIRMATION\n");

                    push("OP_ADMISSION_CONFIRMATION");
                    push("BED_ALLOCATED");
                }

                else if (strcmp(item, "BED_ALLOCATED") == 0)
                {
                    printf("\nSelected Operator: BED_ALLOCATION\n");

                    push("OP_BED_ALLOCATION");
                    push("EXAMINATION_DONE");
                }

                else if (strcmp(item, "EXAMINATION_DONE") == 0)
                {
                    printf("\nSelected Operator: MEDICAL_EXAMINATION\n");

                    push("OP_MEDICAL_EXAMINATION");
                    push("REGISTERED");
                }

                else if (strcmp(item, "REGISTERED") == 0)
                {
                    printf("\nSelected Operator: REGISTER_PATIENT\n");

                    push("OP_REGISTER_PATIENT");
                }

                else
                {
                    printf("\nNo operator available!\n");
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

    printf("HOSPITAL PATIENT ADMISSION - GOAL STACK PLANNING\n");

    printf("\nEnter patient name: ");
    scanf("%29s", patient);

    printf("\n========== ENTER INITIAL STATE ==========\n");

    printf("Patient already registered? (Y/N): ");
    scanf(" %c", &ch);
    registered = (ch == 'Y' || ch == 'y');

    printf("Medical examination completed? (Y/N): ");
    scanf(" %c", &ch);
    examined = (ch == 'Y' || ch == 'y');

    printf("Bed already allocated? (Y/N): ");
    scanf(" %c", &ch);
    bedAllocated = (ch == 'Y' || ch == 'y');

    printf("Admission already confirmed? (Y/N): ");
    scanf(" %c", &ch);
    admissionConfirmed = (ch == 'Y' || ch == 'y');

    printf("\n========== INITIAL STATE ==========\n");

    printf("Patient: %s\n", patient);
    printf("Registration: %s\n", registered ? "DONE" : "PENDING");
    printf("Medical Examination: %s\n", examined ? "DONE" : "PENDING");
    printf("Bed Allocation: %s\n", bedAllocated ? "DONE" : "PENDING");
    printf("Admission: %s\n",
           admissionConfirmed ? "CONFIRMED" : "NOT CONFIRMED");

    printf("\n========== GOAL STATE ==========\n");
    printf("Patient admission must be confirmed.\n");

    printf("\n========== GOAL STACK PLANNING ==========\n");

    if (goalStackPlanning())
    {
        printf("\n========== FINAL PLAN ==========\n");

        if (planCount == 0)
            printf("No actions required. Goal already achieved.\n");

        for (int i = 0; i < planCount; i++)
            printf("%d. %s\n", i + 1, plan[i]);

        printf("\n========== FINAL STATE ==========\n");

        printf("Registration: %s\n",
               registered ? "DONE" : "PENDING");

        printf("Medical Examination: %s\n",
               examined ? "DONE" : "PENDING");

        printf("Bed Allocation: %s\n",
               bedAllocated ? "DONE" : "PENDING");

        printf("Admission Confirmation: %s\n",
               admissionConfirmed ? "CONFIRMED" : "PENDING");

        if (admissionConfirmed)
            printf("\nPATIENT ADMISSION COMPLETED SUCCESSFULLY!\n");
    }
    else
    {
        printf("\nGOAL NOT ACHIEVED!\n");
    }

    return 0;
}
