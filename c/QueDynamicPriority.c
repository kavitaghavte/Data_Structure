#include<stdio.h>
#include<stdlib.h>

typedef struct node{
  int data;
  int priority;
  struct node* next;
}Node, *PNode;

PNode front = NULL;

void addQueue(int no, int priority){
  PNode newn = (PNode)malloc(sizeof(Node));
  if(newn == NULL){
    return;
  }
  newn->data = no;
  newn->priority = priority;
  newn->next = NULL;
  if(front == NULL || priority < front->priority){
    newn->next = front;
    front = newn;
  }else{
    PNode temp =front;
    while(temp->next != NULL && temp->next->priority <= priority){
      temp = temp->next;
    }
    newn->next = temp->next;
    temp->next = newn;
  }
}
int* removeQueue(){
  int *arr = (int*)malloc(2*sizeof(int));
  if(front == NULL){
    printf("Queue is Empty\n");
    arr[0] = -1;
    return arr;
  }
  arr[0] = front->data;
  arr[1] = front->priority;
  PNode temp = front;
  front = front->next;
  free(temp);
  return arr;
}
void displayQueue(){
  if(front == NULL){
    printf("Queue is Empty\n");
    return;
  }else{
    PNode temp = front;
    while(temp != NULL){
      printf("Data: %d, Priority: %d\t",temp->data, temp->priority);
      temp = temp->next;
    }
    printf("\n");
  }
}
int main(){
int num = 0,priority = 0,choice = 0;
int* res = NULL;
  printf("1.Add In queue\n2.Remove from queue\n3.Display Queue\n");
  while(1){
    printf("\nEnter your choice: ");
    scanf("%d",&choice);
    if((choice > 3) || (choice <= 0)){
      break;
    }
    switch(choice){
      case 1:
        printf("Enter the Number: ");
        scanf("%d",&num);
        printf("Enter the priority: ");
        scanf("%d",&priority);
        addQueue(num,priority);
        break;
      case 2:
        res = removeQueue();
        if(res[0] != -1){
          printf("The removed element is: %d and priority: %d \n",res[0],res[1]);
        }
        break;
      case 3:
        displayQueue();
        break;
      default: 
        break;
    }
  }
  return 0;
}