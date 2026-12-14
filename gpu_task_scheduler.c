// priority based gpu task scheduler 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Task
{
    int id;
    char name[50];
    int priority;
    char status[20];

    struct Task *next;
};

struct Task *head = NULL;
int taskCount = 0;

// Insert task according to priority
void addTask()
{
    struct Task *newNode, *temp;

    newNode = (struct Task *)malloc(sizeof(struct Task));

    if (newNode == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    newNode->id = ++taskCount;

    printf("Enter task name: ");
    scanf(" %49[^\n]", newNode->name);

    printf("\nSelect Priority:\n");
    printf("1. High Priority\n");
    printf("2. Medium Priority\n");
    printf("3. Low Priority\n");
    printf("Enter priority: ");
    scanf("%d", &newNode->priority);

    if (newNode->priority < 1 || newNode->priority > 3)
    {
        printf("Invalid priority! Task not added.\n");
        free(newNode);
        taskCount--;
        return;
    }

    strcpy(newNode->status, "WAITING");
    newNode->next = NULL;

    // Insert at beginning if highest priority
    if (head == NULL ||
        newNode->priority < head->priority)
    {
        newNode->next = head;
        head = newNode;
    }
    else
    {
        temp = head;

        // Keep same-priority tasks in arrival order
        while (temp->next != NULL &&
               temp->next->priority <= newNode->priority)
        {
            temp = temp->next;
        }

        newNode->next = temp->next;
        temp->next = newNode;
    }

    printf("\nTask added successfully!\n");
}

// Display all tasks
void displayTasks()
{
    struct Task *temp = head;

    if (head == NULL)
    {
        printf("\nNo tasks available.\n");
        return;
    }

    printf("\n========== TASK LIST ==========\n");

    while (temp != NULL)
    {
        printf("\nTask ID   : %d", temp->id);
        printf("\nTask Name : %s", temp->name);

        printf("\nPriority  : ");

        if (temp->priority == 1)
            printf("HIGH");
        else if (temp->priority == 2)
            printf("MEDIUM");
        else
            printf("LOW");

        printf("\nStatus    : %s\n", temp->status);

        temp = temp->next;
    }
}

// Execute the highest-priority waiting task
void executeTask()
{
    struct Task *temp = head;

    while (temp != NULL &&
           strcmp(temp->status, "WAITING") != 0)
    {
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("\nNo waiting tasks to execute!\n");
        return;
    }

    printf("\nGPU SCHEDULER SELECTED TASK:\n");
    printf("Task: %s\n", temp->name);
    printf("Priority: %d\n", temp->priority);

    strcpy(temp->status, "RUNNING");

    printf("\nTask Status: RUNNING\n");
    printf("Processing task on simulated GPU...\n");

    // Simulated completion
    strcpy(temp->status, "COMPLETED");

    printf("Task Status: COMPLETED\n");
    printf("Task executed successfully!\n");
}

// Show task summary
void showSummary()
{
    struct Task *temp = head;
    int waiting = 0, completed = 0, running = 0;

    while (temp != NULL)
    {
        if (strcmp(temp->status, "WAITING") == 0)
            waiting++;
        else if (strcmp(temp->status, "RUNNING") == 0)
            running++;
        else if (strcmp(temp->status, "COMPLETED") == 0)
            completed++;

        temp = temp->next;
    }

    printf("\n========== TASK SUMMARY ==========\n");
    printf("Total Tasks     : %d\n", taskCount);
    printf("Waiting Tasks   : %d\n", waiting);
    printf("Running Tasks   : %d\n", running);
    printf("Completed Tasks : %d\n", completed);
}

// Free allocated memory
void freeTasks()
{
    struct Task *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main()
{
    int choice;

    printf("====================================\n");
    printf(" GPU BASED PRIORITY TASK SCHEDULER\n");
    printf("====================================\n");

    do
    {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. Add New Task\n");
        printf("2. View All Tasks\n");
        printf("3. Execute Next Task\n");
        printf("4. View Task Summary\n");
        printf("5. Exit\n");

        printf("\nEnter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");
            freeTasks();
            return 0;
        }

        switch (choice)
        {
            case 1:
                addTask();
                break;

            case 2:
                displayTasks();
                break;

            case 3:
                executeTask();
                break;

            case 4:
                showSummary();
                break;

            case 5:
                printf("\nExiting Scheduler...\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 5);

    freeTasks();

    return 0;
}

