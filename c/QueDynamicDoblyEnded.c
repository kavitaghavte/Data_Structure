#include<stdio.h>
#include<stdlib.h>

typedef struct node{
  int data;
  struct node* next;
}Node, *PNode;
typedef struct{
  PNode front;
  PNode rear;
}Queue, *PQueue;

void initQueue(PQueue pq){
  pq->front = pq->rear = NULL;
}
int isEmpty(PQueue pq){
  return(pq->front == NULL);
}
void insertFirst(PQueue pq, int no){
  PNode newn = (PNode)malloc(sizeof(Node));
  if(newn == NULL){
    return;
  }
  newn->data = no;
  newn->next = NULL;
  if(pq->rear == NULL){
    pq->rear = pq->front = newn;
    newn->next = newn;
  }else{
    newn->next = pq->front;
    pq->front = newn;
    pq->rear->next = newn;
  }
}
void insertLast(PQueue pq, int no){
  PNode newn = (PNode)malloc(sizeof(Node));
  if(newn == NULL){
    return;
  }
  newn->data = no;
  newn->next = NULL;
  if(pq->rear == NULL){
    pq->rear = pq->front = newn;
    newn->next = newn;
  }else{
    pq->rear->next = newn;
    newn->next = pq->front;
    pq->rear = newn;
  }
}
int deleteFirst(PQueue pq){
  if(isEmpty(pq)){
    printf("Queue is Empty\n");
    return -1;
  }
  int num;
  PNode temp = pq->front;
  if(pq->front == pq->rear) {
    num = temp->data;
    free(temp);
    pq->front = pq->rear = NULL;
  }else{
    num = pq->front->data;
    pq->front = pq->front->next;
    pq->rear->next = pq->front;
    free(temp);
  }
  return num;
}
int deleteLast(PQueue pq){
  if(isEmpty(pq)){
    printf("Queue is Empty\n");
    return -1;
  }
  int num;
  if(pq->front == pq->rear) {
    num = pq->rear->data;
    free(pq->rear);
    pq->front = pq->rear = NULL;
  }else{
    PNode temp = pq->front;
    num = pq->rear->data;
    while(temp->next != pq->rear){
      temp = temp->next;
    }
    temp->next = pq->front;
    free(pq->rear);
    pq->rear = temp;
  }
  return num;
}
void displayQueue(PQueue pq){
  if(isEmpty(pq)){
    printf("Queue is Empty\n");
    return;
  }else{
    PNode temp = pq->front;
    do{
      printf("%d\t",temp->data);
      temp = temp->next;
    }while(temp != pq->front);
    printf("\n");
  }
}
int main(){
int num = 0,choice = 0;
  Queue q;
  initQueue(&q);
  printf("1.Inser front\n2.Insert End\n3.Remove Front\n4.Remove Last\n5.Display");
  while(1){
    printf("\nEnter your choice: ");
    scanf("%d",&choice);
    if((choice > 5) || (choice <= 0)){
      break;
    }
    switch(choice){
      case 1:
        printf("Enter the Number: ");
        scanf("%d",&num);
        insertFirst(&q,num);
        break;
      case 2:
        printf("Enter the Number: ");
        scanf("%d",&num);
        insertLast(&q,num);
        break;
      case 3:
        num = deleteFirst(&q);
        if(num != -1){
          printf("The removed element is: %d\n",num);
        }
        break;
      case 4:
        num = deleteLast(&q);
        if(num != -1){
          printf("The removed element is: %d\n",num);
        }
        break;
      case 5:
        displayQueue(&q);
        break;
      default: 
        break;
    }
  }
  return 0;
}