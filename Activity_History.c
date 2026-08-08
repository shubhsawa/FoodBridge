#include <stdio.h>
#include <string.h>

#define MAX 20

struct Activity
{
    char activity[100];
};

struct Activity stack[MAX];

int top = -1;

// Push Activity
void recordActivity()
{
    if(top == MAX-1)
    {
        printf("Activity History is Full!\n\n");
        return;
    }

    top++;

    printf("Enter Activity: ");
    scanf(" %[^\n]", stack[top].activity);

    printf("Activity Recorded Successfully.\n\n");
}

// Undo Last Activity (Pop)
void undoLastActivity()
{
    if(top == -1)
    {
        printf("No Activity to Undo!\n\n");
        return;
    }

    printf("Last Activity Undone: %s\n\n", stack[top].activity);

    top--;
}

// Display Activity History
void displayActivity()
{
    if(top == -1)
    {
        printf("No Activity Found!\n\n");
        return;
    }

    printf("\n========== Activity History ==========\n\n");

    for(int i=top;i>=0;i--)
    {
        printf("%d. %s\n", top-i+1, stack[i].activity);
    }

    printf("\n");
}

// Activity Menu
void activityHistory()
{
    int choice;

    do
    {
        printf("\n===== Activity History =====\n\n");

        printf("1. Record Activity\n");
        printf("2. Undo Last Activity\n");
        printf("3. Display Activity History\n");
        printf("4. Back\n\n");

        printf("Select your choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                recordActivity();
                break;

            case 2:
                undoLastActivity();
                break;

            case 3:
                displayActivity();
                break;

            case 4:
                printf("Back to Home\n\n");
                return;

            default:
                printf("Invalid Choice!\n\n");
        }

    }while(choice!=4);
}
