#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "food_inventory.h"

#define MAX 20

//Structure to store Food details. This structure represents a node having 3 fields: Data, Left and Right Pointers.
struct FoodNode{
    int foodId;
    char foodName[MAX];
    int quantity;
    char expiryDate[MAX];
    struct FoodNode *left;
    struct FoodNode *right;
};

struct FoodNode *root = NULL;

//Function to add food package into BST
void insertFood(){
    struct FoodNode *nn;
    nn = (struct FoodNode *)malloc(sizeof(struct FoodNode));

    if(nn == NULL){
        printf("Memory Allocation Failed!\n\n");
        return;
    }

    nn->left = NULL;
    nn->right = NULL;

    printf("Enter Food Id: ");
    scanf("%d",&nn->foodId);

    if(nn->foodId <= 0){
        printf("Invalid Food ID!\n\n");
        free(nn);
        return;
    }

    printf("Enter Food Name: ");
    scanf("%s",nn->foodName);

    printf("Quantity: ");
    scanf("%d",&nn->quantity);

    printf("Enter Expiry Date: ");
    scanf("%s",nn->expiryDate);

    if(root == NULL){
        root = nn;
    }
    else{
        struct FoodNode *p = root,*prev = NULL;

        while(p != NULL){
            prev = p;

            //This conditions ensure that the properties of BST are followed.
            if(nn->foodId > p->foodId)
                p = p->right;
            else if(nn->foodId < p->foodId)
                p = p->left;
            else{
                printf("Food ID Already Exists!\n\n");
                free(nn);
                return;
            }
        }

        //Finally compare with the prev pointer whether the data is greater or smaller.
        if(nn->foodId > prev->foodId)
            prev->right = nn;
        else
            prev->left = nn;
    }

    printf("Food Package Added Successfully!\n\n");
}


//Function to search food package
void searchFood(int id){
    struct FoodNode *p = root;

    while(p != NULL){
        if(p->foodId == id){
            printf("\nFood Package Found!\n\n");

            printf("%-10s %-15s %-10s %-15s\n","Food ID","Food Name","Quantity","Expiry");
            printf("%-10d %-15s %-10d %-15s\n\n",p->foodId,p->foodName,p->quantity,p->expiryDate);
            return;
        }
        else if(id > p->foodId)
            p = p->right;
        else
            p = p->left;
    }

    printf("Food Package Not Found!\n\n");
}


//Function to display inventory
void displayInventory(struct FoodNode *p){
    if(p!= NULL){
        displayInventory(p->left);

        printf("%-10d %-15s %-10d %-15s\n",p->foodId,p->foodName,p->quantity,p->expiryDate);

        displayInventory(p->right);
    }
}


//Menu function
void foodInventory(){
    int choice,id;
    printf("Food Inventory Management!\n\n");

    do{
        printf("Menu:\n");
        printf("1:Add Food Package\n");
        printf("2:Search Food Package\n");
        printf("3:Display Inventory\n");
        printf("4:Back\n\n");

        printf("Select your choice: ");
        scanf("%d",&choice);

        switch(choice){
            case 1:
                insertFood();
                break;
            case 2:
                printf("Search Food By Id: ");
                scanf("%d",&id);
                searchFood(id);
                break;
            case 3:
                if(root == NULL){
                    printf("Inventory Empty!\n\n");
                    break;
                }
                printf("\n%-10s %-15s %-10s %-15s\n","Food ID","Food Name","Quantity","Expiry");

                displayInventory(root);
                printf("\n");
                break;
            case 4:
                printf("Back to Home\n");
                return;
            default:
                printf("Invalid Choice!\n\n");
        }
    }while(choice!=4);

}
