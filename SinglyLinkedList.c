#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
// Making the Singly Linked List Structure and Its Functions below:
/*
    Attributes of Singly Linked List (SLinkedList):
        1. totalNodes: Counts the total number of nodes that it actively contains.
        2. head      : pointer to the first Node structure.
        3. tail      : pointer to the last Node structure.
    Attributes of a Node (Node):
        A Singly Linked List Node can store some data and point to the next node in the
        Linked List structure.
        1. value: To store an integer value in the node.
        2. next : pointer to the next Node structure.
    
    Functions for a Singly Linked List:
        1. pushFront: creates a new node and appends it at the very start of the Linked
                      List structure. At the site of the head. (Done)
        2. pushBack : creates a new node and appends it at the very last of the Linked
                      List structure. At the site of the tail. (Done)
        3. isEmpty  : returns TRUE if no nodes are present in the Linked List, else FALSE. (Done)
        4. freeSLL  : deletes all nodes that were allocated on the heap during pushFront and
                      pushBack. Then sets the Node count to zero and finally assigns head and
                      tail to a NULL pointer. (Done)
        5. createSLL: creates and returns a created singly linked list. Created in the stack
                      frame of the createSLL function then returns a copy in the scope
                      of the function in which it was used. (Done)
*/
struct Node {
    int value;
    struct Node* next;
};
typedef struct Node Node;

struct SLinkedList {
    size_t totalNodes;
    Node* head;
    Node* tail;
};
typedef struct SLinkedList SLinkedList;


SLinkedList createSLL() {
    SLinkedList X = {
        .totalNodes=0,
        .head=NULL,
        .tail=NULL
    };
    return X;
}

void pushFront(SLinkedList* list, int value) {
    Node* N=malloc(sizeof(Node));
    if (N==NULL) {
        return; // allocation failed.
    }
    N->value=value;
    N->next=list->head;
    list->head=N;
    if (N->next==NULL) {
        list->tail=N;
    }
    list->totalNodes+=1;
}

void pushBack(SLinkedList* list, int value) {
    Node* N=malloc(sizeof(Node));
    if (N==NULL) {
        return; // allocation failed.
    }
    N->next=NULL;
    N->value=value;
    if (list->tail==NULL) {
        list->tail=N;
        list->head=N;
    }
    else {
        (list->tail)->next=N;
        list->tail=N;
    }
    list->totalNodes+=1;
}

void freeSLL(SLinkedList* list) {
    if(list->head==NULL) {
        return;
    }
    Node* currentNode=list->head;
    Node* temp;
    while(currentNode->next!=NULL) {
        temp=currentNode->next;
        free(currentNode);
        currentNode=temp;
    }
    free(currentNode);
    list->totalNodes=0;
    list->head=NULL;
    list->tail=NULL;
}

void printSLL(SLinkedList* list) {
    if (list->totalNodes==0) {
        printf("Empty Singly Linked List.\n");
    }
    else {
        Node* currentNode=list->head;
        while(currentNode->next!=NULL) {
            printf("[%d|✳]-->",currentNode->value);
            currentNode=currentNode->next;
        }
        if (currentNode->next==NULL) {
            printf("[%d|✳]-->NULL\n",currentNode->value);
        }
    }
}

bool isEmpty(SLinkedList* list) {
    return list->head==NULL;
}

// Testing the Singly Linked List structure and its Functions below:
int main() {
    SLinkedList X=createSLL();
    
    for(int i=10; i<=50; i+=10) {
        pushFront(&X,i);
    }
    freeSLL(&X);
    printSLL(&X);
    return 0;
}