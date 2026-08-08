#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ngo_management.h"

#define MAX 20

//Structure to store NGO details
struct NGODetails{
    int ngoId;
    char ngoName[MAX];
    int contact;
    char address[MAX];
    struct NGODetails *next;
};

struct NGODetails *start = NULL,*end = NULL;

//Function to register a new NGO.
void registerNGO(){
    struct NGODetails *nn,*p;
    nn = (struct NGODetails *)malloc(sizeof(struct NGODetails));

    //malloc returns a NULL value if allocation failed.
    if(nn == NULL){
        printf("Memory Allocation Failed!\n\n");
        return;
    }
    nn->next = NULL;

    printf("Enter NGO ID: ");
    scanf("%d",&nn->ngoId);

    if(nn->ngoId <= 0){
        printf("Invalid NGO ID!\n\n");
        free(nn);
        return;
    }
    p = start;

    while(p!=NULL){
        if(p->ngoId == nn->ngoId){
            printf("NGO ID Already Exists!\n\n");
            free(nn);
            return;
        }
        p = p->next;
    }

    printf("Enter NGO Name: ");
    scanf("%s",nn->ngoName);

    printf("Enter Contact Number: ");
    scanf("%d",&nn->contact);

    printf("Enter Address: ");
    scanf("%s",nn->address);

    if(start == NULL){
        start = nn;
        end = nn;
    }
    else{
        end->next = nn;
        end = nn;
    }

    printf("NGO Registered Successfully!\n\n");
}

//Function to remove an NGO.
void removeNGO(){
    int id,found = 0;
    struct NGODetails *p = start,*prev = NULL;

    if(start == NULL){
        printf("No NGOs Registered!\n\n");
        return;
    }

    printf("Enter NGO ID: ");
    scanf("%d",&id);

    if(id <= 0){
        printf("Invalid NGO ID!\n\n");
        return;
    }

    //This while loop searches for the key.
    while(p!=NULL){
        if(p->ngoId == id){
            found = 1;

            if(start == end){
                start = NULL;
                end = NULL;
            }
            else if(p == start){
                start = start->next;
            }
            else if(p == end){
                end = prev;
                prev->next = NULL;
            }
            else{
                prev->next = p->next;
            }

            printf("\nNGO Removed Successfully!\n");
            printf("NGO ID: %d\n",p->ngoId);
            printf("NGO Name: %s\n",p->ngoName);
            printf("Contact No: %d\n",p->contact);
            printf("Address: %s\n\n",p->address);
            free(p);
            return;
        }

        prev = p;
        p = p->next;
    }

    if(!found)
        printf("NGO Not Found!\n\n");
}

//Function to search an NGO.
void searchNGO(){
    int id;
    struct NGODetails *p = start;

    if(start == NULL){
        printf("No NGOs Registered!\n\n");
        return;
    }

    printf("Enter NGO ID: ");
    scanf("%d",&id);

    if(id <= 0){
        printf("Invalid NGO ID!\n\n");
        return;
    }

    while(p!=NULL){
        if(p->ngoId == id){
            printf("\nNGO Found!\n\n");
            printf("%-10s %-20s %-15s %-20s\n","NGO ID","NGO Name","Contact","Address");

            printf("%-10d %-20s %-15d %-20s\n\n",p->ngoId,p->ngoName,p->contact,p->address);
            return;
        }
        p = p->next;
    }

    printf("NGO Not Found!\n\n");
}

//Function to display all NGOs.
void displayNGOs(){
    struct NGODetails *p = start;

    if(start == NULL){
        printf("No NGOs Registered!\n\n");
        return;
    }

    //%-10s or %-10d indicates the statement to occupy 10 spaces and maintain a left alignment.
    printf("\n");
    printf("%-10s %-20s %-15s %-20s\n","NGO ID","NGO Name","Contact","Address");

    while(p!=NULL){
        printf("%-10d %-20s %-15d %-20s\n",p->ngoId,p->ngoName,p->contact,p->address);
        p = p->next;
    }

    printf("\n");
}

void manageNGOs(){
    printf("NGO Management Dashboard!\n\n");
    int choice;

    do{
        printf("Menu:\n");
        printf("1:Register NGO\n");
        printf("2:Remove NGO\n");
        printf("3:Search NGO\n");
        printf("4:Display NGOs\n");
        printf("5:Back\n\n");

        printf("Select your choice: ");
        scanf("%d",&choice);

        switch(choice){
            case 1:
                registerNGO();
                break;
            case 2:
                removeNGO();
                break;
            case 3:
                searchNGO();
                break;
            case 4:
                displayNGOs();
                break;
            case 5:
                printf("Back to Home\n");
                return;
            default:
                printf("Invalid Choice!\n\n");
        }

    }while(choice!=5);
}
