
/*
A university needs to form student project groups based on students' skills and project
requirements.
Each project requires specific skills, and students can participate in only one project.
Develop a CSP-based project allocation system.

Requirements:
    • Define projects as variables.
    • Define eligible student groups as domains.
    • Ensure that every project receives the required skills.
    • Ensure that no student is assigned to multiple projects.
    • Generate a valid project allocation.
*/
#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 10
#define MAX_PROJECTS 5
#define MAX_SKILLS 5

char student[MAX_STUDENTS][30];
char project[MAX_PROJECTS][30];
char skill[MAX_SKILLS][30];

int studentSkill[MAX_STUDENTS][MAX_SKILLS];
int requiredSkill[MAX_PROJECTS][MAX_SKILLS];

int assigned[MAX_STUDENTS];
int projectGroup[MAX_PROJECTS][MAX_STUDENTS];
int groupSize[MAX_PROJECTS];

int n, p, s;

int isEligible(int proj, int stu)
{
    for (int k = 0; k < s; k++)
    {
        if (requiredSkill[proj][k] == 1 &&
            studentSkill[stu][k] == 1)
        {
            return 1;
        }
    }

    return 0;
}

int checkSkills(int proj)
{
    for (int k = 0; k < s; k++)
    {
        if (requiredSkill[proj][k] == 1)
        {
            int found = 0;

            for (int i = 0; i < groupSize[proj]; i++)
            {
                int stu = projectGroup[proj][i];

                if (studentSkill[stu][k] == 1)
                {
                    found = 1;
                    break;
                }
            }

            if (!found)
                return 0;
        }
    }

    return 1;
}

int solveCSP(int proj)
{
    if (proj == p)
        return 1;

    for (int i = 0; i < n; i++)
    {
        if (assigned[i] == 0 && isEligible(proj, i))
        {
            assigned[i] = 1;

            projectGroup[proj][groupSize[proj]++] = i;

            if (checkSkills(proj))
            {
                if (solveCSP(proj + 1))
                    return 1;
            }
            else
            {
                if (solveCSP(proj))
                    return 1;
            }

            groupSize[proj]--;
            assigned[i] = 0;
        }
    }

    return 0;
}

int main()
{
    printf("STUDENT PROJECT ALLOCATION USING CSP\n");

    printf("\nEnter number of skills: ");
    scanf("%d", &s);

    if (s <= 0 || s > MAX_SKILLS)
    {
        printf("Invalid number of skills!\n");
        return 0;
    }

    for (int i = 0; i < s; i++)
    {
        printf("Enter skill %d name: ", i + 1);
        scanf("%29s", skill[i]);
    }

    printf("\nEnter number of students: ");
    scanf("%d", &n);

    if (n <= 0 || n > MAX_STUDENTS)
    {
        printf("Invalid number of students!\n");
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        printf("\nEnter student %d name: ", i + 1);
        scanf("%29s", student[i]);

        assigned[i] = 0;

        printf("Enter skills of %s (1 = Yes, 0 = No):\n",
               student[i]);

        for (int j = 0; j < s; j++)
        {
            printf("%s: ", skill[j]);
            scanf("%d", &studentSkill[i][j]);

            if (studentSkill[i][j] != 0 &&
                studentSkill[i][j] != 1)
            {
                printf("Invalid skill input!\n");
                return 0;
            }
        }
    }

    printf("\nEnter number of projects: ");
    scanf("%d", &p);

    if (p <= 0 || p > MAX_PROJECTS || p > n)
    {
        printf("Invalid number of projects!\n");
        return 0;
    }

    for (int i = 0; i < p; i++)
    {
        printf("\nEnter project %d name: ", i + 1);
        scanf("%29s", project[i]);

        groupSize[i] = 0;

        printf("Enter required skills (1 = Required, 0 = Not Required):\n");

        for (int j = 0; j < s; j++)
        {
            printf("%s: ", skill[j]);
            scanf("%d", &requiredSkill[i][j]);

            if (requiredSkill[i][j] != 0 &&
                requiredSkill[i][j] != 1)
            {
                printf("Invalid requirement input!\n");
                return 0;
            }
        }
    }

    printf("\n========== CSP CONSTRAINTS ==========\n");

    printf("C1: Every project must receive all required skills.\n");
    printf("C2: A student can participate in only one project.\n");
    printf("C3: Every project must have at least one student.\n");

    printf("\n========== STUDENT SKILLS ==========\n");

    for (int i = 0; i < n; i++)
    {
        printf("%s: ", student[i]);

        for (int j = 0; j < s; j++)
        {
            if (studentSkill[i][j] == 1)
                printf("%s ", skill[j]);
        }

        printf("\n");
    }

    printf("\n========== PROJECT REQUIREMENTS ==========\n");

    for (int i = 0; i < p; i++)
    {
        printf("%s: ", project[i]);

        for (int j = 0; j < s; j++)
        {
            if (requiredSkill[i][j] == 1)
                printf("%s ", skill[j]);
        }

        printf("\n");
    }

    if (solveCSP(0))
    {
        printf("\n========== FINAL PROJECT ALLOCATION ==========\n");

        for (int i = 0; i < p; i++)
        {
            printf("\nProject: %s\n", project[i]);

            printf("Assigned Students:\n");

            for (int j = 0; j < groupSize[i]; j++)
            {
                printf("- %s\n",
                       student[projectGroup[i][j]]);
            }
        }

        printf("\nAll projects allocated successfully!\n");
    }
    else
    {
        printf("\nNo valid project allocation found!\n");
    }

    return 0;
}
