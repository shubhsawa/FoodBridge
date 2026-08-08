#include <stdio.h>
#include <string.h>

#define SIZE 20

struct FoodPackage
{
    int foodId;
    char foodName[50];
    int quantity;
    char expiryDate[20];
};

struct FoodPackage hashTable[SIZE];

int status[SIZE] = {0};   // 0 = Empty, 1 = Occupied, 2 = Deleted

// Hash Function
int hashFunction(int id)
{
    return id % SIZE;
}

// Add Food Package
void addFoodPackage()
{
    struct FoodPackage temp;

    printf("Enter Food ID: ");
    scanf("%d",&temp.foodId);

    printf("Enter Food Name: ");
    scanf(" %[^\n]",temp.foodName);

    printf("Enter Quantity: ");
    scanf("%d",&temp.quantity);

    printf("Enter Expiry Date: ");
    scanf(" %[^\n]",temp.expiryDate);

    int index = hashFunction(temp.foodId);
    int start = index;

    while(status[index] == 1)
    {
        if(hashTable[index].foodId == temp.foodId)
        {
            printf("Food ID Already Exists!\n\n");
            return;
        }

        index = (index + 1) % SIZE;

        if(index == start)
        {
            printf("Hash Table Full!\n\n");
            return;
        }
    }

    hashTable[index] = temp;
    status[index] = 1;

    printf("Food Package Added Successfully.\n\n");
}

// Search Food Package
void searchFoodPackage()
{
    int id;

    printf("Enter Food ID to Search: ");
    scanf("%d",&id);

    int index = hashFunction(id);
    int start = index;

    while(status[index] != 0)
    {
        if(status[index] == 1 && hashTable[index].foodId == id)
        {
            printf("\nFood Package Found\n");
            printf("Food ID      : %d\n",hashTable[index].foodId);
            printf("Food Name    : %s\n",hashTable[index].foodName);
            printf("Quantity     : %d\n",hashTable[index].quantity);
            printf("Expiry Date  : %s\n\n",hashTable[index].expiryDate);
            return;
        }

        index = (index + 1) % SIZE;

        if(index == start)
            break;
    }

    printf("Food Package Not Found.\n\n");
}

// Delete Food Package
void deleteFoodPackage()
{
    int id;

    printf("Enter Food ID to Delete: ");
    scanf("%d",&id);

    int index = hashFunction(id);
    int start = index;

    while(status[index] != 0)
    {
        if(status[index] == 1 && hashTable[index].foodId == id)
        {
            status[index] = 2;

            printf("Food Package Deleted Successfully.\n\n");
            return;
        }

        index = (index + 1) % SIZE;

        if(index == start)
            break;
    }

    printf("Food Package Not Found.\n\n");
}

// Display Hash Table
void displayHashTable()
{
    int i;

    printf("\n-------------------------------------------------------------\n");
    printf("Index\tFood ID\tFood Name\tQuantity\tExpiry\n");
    printf("-------------------------------------------------------------\n");

    for(i=0;i<SIZE;i++)
    {
        if(status[i] == 1)
        {
            printf("%d\t%d\t%s\t\t%d\t\t%s\n",
                   i,
                   hashTable[i].foodId,
                   hashTable[i].foodName,
                   hashTable[i].quantity,
                   hashTable[i].expiryDate);
        }
    }

    printf("\n");
}

// Menu
void foodPackageMenu()
{
    int choice;

    do
    {
        printf("\n===== Food Package Search =====\n\n");

        printf("1. Add Food Package\n");
        printf("2. Search Food Package\n");
        printf("3. Delete Food Package\n");
        printf("4. Display Hash Table\n");
        printf("5. Back\n\n");

        printf("Enter Choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                addFoodPackage();
                break;

            case 2:
                searchFoodPackage();
                break;

            case 3:
                deleteFoodPackage();
                break;

            case 4:
                displayHashTable();
                break;

            case 5:
                printf("Back to Home\n");
                return;

            default:
                printf("Invalid Choice!\n");
        }

    }while(choice!=5);
}
