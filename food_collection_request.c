#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "food_collection_request.h"

#define MAX 20

//Structure to store details of a food collection request
struct PickupRequest{
    int requestId;
    char name[MAX];
    int foodId;
};

struct PickupRequest queue[MAX];
int front = -1,rear = -1;

//Function to add a food collection request into the queue.
void addRequest(){

    //Check whether the queue is full.
    if(rear == MAX-1){
        printf("Queue Full!\n\n");
        return;
    }

    struct PickupRequest temp;

    printf("Enter Request ID: ");
    scanf("%d",&temp.requestId);

    printf("Enter NGO Name: ");
    scanf("%s",temp.name);

    printf("Enter Food Package ID: ");
    scanf("%d",&temp.foodId);

    if(front == -1)
        front = 0;

    //Enqueue the current request at the rear of the queue.
    rear++;
    queue[rear] = temp;

    printf("Collection Request Added Successfully.\n\n");
}

//Function to process a request by removing it from the front of the queue.
void processRequest(){

    if(front == -1 || front > rear){
        printf("No Pending Requests!\n\n");
        return;
    }

    struct PickupRequest a = queue[front];

    printf("Processed:\n");
    printf("Request ID: %d\n",a.requestId);
    printf("NGO Name: %s\n",a.name);
    printf("Food ID: %d\n\n",a.foodId);

    front++;

    if(front > rear){
        front = -1;
        rear = -1;
    }
}

//Display all the pending requests
void pendingRequest(){

    if(front == -1 || front > rear){
        printf("No Pending Requests!\n\n");
        return;
    }

    printf("Request ID   %-20s Food ID\n","NGO Name");

    for(int i=front;i<=rear;i++){
        printf("%-12d %-20s %d\n",queue[i].requestId,queue[i].name,queue[i].foodId);
    }
    printf("\n");
}

void foodPickup(){

    printf("Food Collection Request!\n\n");
    int choice;

    do{
        printf("Menu:\n1:Add A Request\n2:Process Added Request\n3:Show Pending Requests\n4:Back\n\n");

        printf("Select your choice: ");
        scanf("%d",&choice);
        printf("You entered choice: %d",choice);

        switch(choice){
            case 1:
                addRequest();
                break;
            case 2:
                processRequest();
                break;
            case 3:
                pendingRequest();
                break;
            case 4:
                printf("Back to Home\n");
                return;
            default:
                printf("Invalid Choice!\n");
        }

    }while(choice!=4);
}
