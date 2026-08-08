#include <stdio.h>
#include <stdlib.h>

#include "food_rescue_network.h"

#define MAX 20

//graph[][] represents the adjacency matrix to indicate connections between nodes.
int graph[MAX][MAX];
int visited[MAX];
int fqueue[MAX];

int frontq = -1;
int rearq = -1;

//Function to initialize graph
void initialize(){
    for(int i=0;i<MAX;i++){
        visited[i] = 0;
        for(int j=0;j<MAX;j++){
            graph[i][j] = 0;
        }
    }
}

//Function to add connection between entities
void addConnection(){
    int entity1,entity2;
    printf("Food Rescue Network Entities\n\n");

    //Sample Id-Entity for adding connection
    printf("ID\tEntity Name\n");
    printf("0\tTaj Hotel\n");
    printf("1\tABC Restaurant\n");
    printf("2\tHelping Hands NGO\n");
    printf("3\tFood Care NGO\n");
    printf("4\tHope Foundation NGO\n\n");

    printf("Enter Entity 1: ");
    scanf("%d",&entity1);

    printf("Enter Entity 2: ");
    scanf("%d",&entity2);

    if(entity1 < 0 || entity1 >= 5 || entity2 < 0 || entity2 >= 5){
        printf("Invalid Entity ID!\n\n");
        return;
    }
    if(entity1 == entity2){
        printf("Cannot create self connection!\n\n");
        return;
    }
    if(graph[entity1][entity2] == 1){
        printf("Connection Already Exists!\n\n");
        return;
    }
    //Graph here is undirected as both entities have connection amongst each other.
    graph[entity1][entity2] = 1;
    graph[entity2][entity1] = 1;


    printf("Connection Added Successfully!\n\n");

}

//Function to display network
void displayNetwork(){
    printf("\nNetwork:\n\n");

    for(int i=0;i<5;i++){
        for(int j=0;j<5;j++){
            printf("%d ",graph[i][j]);
        }
        printf("\n");
    }
    printf("\n");

}

//Function to add element into queue
void enqueue(int x){
    if(rearq == MAX-1){
        printf("Queue Full!\n");
        return;
    }
    fqueue[++rearq] = x;
}


//Function for BFS traversal
void BFS(int source){
    int current;

    for(int i=0;i<MAX;i++)
        visited[i]=0;

    frontq = -1;
    rearq = -1;

    enqueue(source);
    visited[source] = 1;

    printf("BFS Traversal: ");

    //Front < Rear condition checks whether queue is empty or not.
    while(frontq < rearq){
        current = fqueue[++frontq];
        printf("%d ",current);
        for(int i=0;i<5;i++){
            if(graph[current][i] == 1 && visited[i] == 0){
                visited[i] = 1;
                enqueue(i);
            }
        }
    }
    printf("\n\n");
}

//Menu function
void foodRescueNetwork(){
    int choice,source;
    printf("Food Rescue Network Management!\n\n");

    do{
        printf("Menu:\n");
        printf("1:Add Connection\n");
        printf("2:Display Network\n");
        printf("3:BFS Traversal\n");
        printf("4:Back\n\n");

        printf("Select your choice: ");
        scanf("%d",&choice);

        switch(choice){
            case 1:
                addConnection();
                break;
            case 2:
                displayNetwork();
                break;
            case 3:
                printf("Enter Starting Entity ID: ");
                scanf("%d",&source);
                if(source < 0 || source >= 5){
                    printf("Invalid Entity ID!\n\n");
                    break;
                }
                BFS(source);
                break;
            case 4:
                printf("Back to Home\n");
                return;
            default:
                printf("Invalid Choice!\n\n");
        }
    }while(choice!=4);

}
