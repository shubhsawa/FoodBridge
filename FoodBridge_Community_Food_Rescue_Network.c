#include <stdio.h>
#define MAX 20

//Structure to store details of a food collection request
struct PickupRequest{
    int requestId;
    char name[MAX];
    int foodId;
};

void donationMenu();
void foodPickup();
void manageNGOs();
void foodInventory();
void foodPackageMenu();
void activityHistory();
void foodRescueNetwork();
int main(){
    int choice;

    printf("Welcome to FoodBridge!\n\n");

    printf("Menu:\n1:Donation Log\n2:Pickup Request\n3:NGO management\n4:Food Package Search\n5:Food Inventory\n6:Food Rescue Network\n7:Activity History\n8:Exit\n");

    do{
        printf("Select Your Choice: ");
        scanf("%d",&choice);

        switch(choice){
            case 1:
                donationMenu();
                break;
            case 2:
                foodPickup();
                break;
            case 3:
                manageNGOs();
                break;
            case 4:
                foodPackageMenu();
                break;
            case 5:
                foodInventory();
                break;
            case 6:
                foodRescueNetwork();
                break;
            case 7:
                activityHistory();
                break;
            case 8:
                printf("Thank You.. Visit again..\n");
                break;
            default:
                printf("Invalid operation!\n");
        }

    }while(choice!=8);

    return 0;
}
