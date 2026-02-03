#include<stdio.h>
#define maxSize 10

typedef struct{
  int data[maxSize];
  int front;
  int rear;
}queue;

void initQueue(queue* pq){
  pq->front = pq->rear = -1;
}
int isFull(queue* pq){
  return((pq->front == 0 && pq->rear == maxSize-1) || (pq->front == pq->rear+1));
}
int isEmpty(queue* pq){
  return(pq->front == -1);
}
void insertRear(queue* pq, int no){
  if(isFull(pq)){
    printf("queue is Full\n");
    return;
  }
  if(isEmpty(pq)){
    pq->rear = pq->front = 0;
  }else if(pq->rear == maxSize-1){
    pq->rear = 0;
  }else{
    pq->rear++;
  }
  pq->data[pq->rear] = no;
}
int deleteFromFront(queue* pq){
  if(isEmpty(pq)){
    printf("Queue is Empty\n");
    return -1;
  }
  int num = pq->data[pq->front];
  if (pq->front == pq->rear){
    pq->front = pq->rear = -1;
  }else if(pq->front == maxSize-1){
    pq->front = 0;
  }else{
    pq->front++;
  }
  return num;
}
int deleteFromEnd(queue* pq){
  if(isEmpty(pq)){
    printf("Queue is Empty\n");
    return -1;
  }
  int num = pq->data[pq->rear];
  if (pq->front == pq->rear){
    pq->front = pq->rear = -1;
  }else if(pq->rear == 0){
    pq->rear = maxSize-1;
  }else{
    pq->rear--;
  }
  return num;
}
void displayQueue(queue *pq){
  if(isEmpty(pq)){
    printf("Queue is Empty\n");
    return;
  }
  int i = pq->front;
  while(1){
    printf("%d\t",pq->data[i]);
    if(i == pq->rear){
      break;
    }
    i = (i+1) % maxSize;
  }
  printf("\n");
}
int main(){
int num = 0,choice = 0;
  queue q;
  initQueue(&q);
  printf("1.Insert End\n2.Remove Front\n3.Remove Last\n4.Display");
  while(1){
    printf("\nEnter your choice: ");
    scanf("%d",&choice);
    if((choice > 4) || (choice <= 0)){
      break;
    }
    switch(choice){
      case 1:
        printf("Enter the Number: ");
        scanf("%d",&num);
        insertRear(&q,num);
        break;
      case 2:
        num = deleteFromFront(&q);
        if(num != -1){
          printf("The removed element is: %d\n",num);
        }
        break;
      case 3:
        num = deleteFromEnd(&q);
        if(num != -1){
          printf("The removed element is: %d\n",num);
        }
        break;
      case 4:
        displayQueue(&q);
        break;
      default: 
        break;
    }
  }
  return 0;
}