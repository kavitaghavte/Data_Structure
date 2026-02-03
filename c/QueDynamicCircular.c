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
void addQueue(PQueue pq, int no){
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
int removeQueue(PQueue pq){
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
        addQueue(&q,num);
        break;
      case 2:
        num = removeQueue(&q);
        if(num != -1){
          printf("The removed element is: %d\n",num);
        }
        break;
      case 3:
        displayQueue(&q);
        break;
      default: 
        break;
    }
  }
  return 0;
}