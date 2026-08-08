#include <stdio.h>
#include <string.h>

#define MAX 20
//Structure to store details of donation query
struct Donation
{
    int donationId;
    char donorName[50];
    char foodItem[50];
    int quantity;
};

struct Donation donationQueue[MAX];

int dfront = -1;
int drear = -1;

// Add Donation (Enqueue) to the donation log
void addDonation()
{
    if ((drear + 1) % MAX == dfront)
    {
        printf("\nDonation Queue is Full.\n");
        return;
    }

    if (dfront == -1)
        dfront = 0;

    drear = (drear + 1) % MAX;

    printf("Enter Donation ID: ");
    scanf("%d", &donationQueue[drear].donationId);

    printf("Enter Donor Name: ");
    scanf(" %[^\n]", donationQueue[drear].donorName);

    printf("Enter Food Item: ");
    scanf(" %[^\n]", donationQueue[drear].foodItem);

    printf("Enter Quantity: ");
    scanf("%d", &donationQueue[drear].quantity);

    printf("\nDonation Added Successfully.\n");
}

// Removes Oldest Donation (Dequeue) from the donation log
void removeDonation()
{
    if (dfront == -1)
    {
        printf("\nDonation Queue is Empty.\n");
        return;
    }

    printf("\nOldest Donation Removed Successfully.\n");

    if (dfront == drear)
    {
        dfront = -1;
        drear = -1;
    }
    else
    {
        dfront = (dfront + 1) % MAX;
    }
}

// Display Donations available in the donation log
void displayDonation()
{
    int i;

    if (dfront == -1)
    {
        printf("\nNo Donations Available.\n");
        return;
    }

    printf("\n---------------------------------------------------------------\n");
    printf("Donation ID\tDonor Name\tFood Item\tQuantity\n");
    printf("---------------------------------------------------------------\n");

    i = dfront;

    while (1)
    {
        printf("%d\t\t%s\t\t%s\t\t%d\n",
               donationQueue[i].donationId,
               donationQueue[i].donorName,
               donationQueue[i].foodItem,
               donationQueue[i].quantity);

        if (i == drear)
            break;

        i = (i + 1) % MAX;
    }
}

// Donation Menu will be seen on the command prompt
void donationMenu()
{
    int ch;

    do
    {
        printf("\n===== Recent Donation Log =====\n");
        printf("1. Add Donation\n");
        printf("2. Remove Oldest Donation\n");
        printf("3. Display Donations\n");
        printf("4. Back\n");
        printf("Enter Choice: ");
        scanf("%d", &ch);

        switch (ch)
        {
        case 1:
            addDonation();
            break;

        case 2:
            removeDonation();
            break;

        case 3:
            displayDonation();
            break;

        case 4:
            break;

        default:
            printf("Invalid Choice.\n");
        }

    } while (ch != 4);
}
