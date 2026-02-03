#include<stdio.h>
#define maxSize 100

typedef struct{
  int data[maxSize];
  int front;
  int rear;
}queue;

void initQueue(queue* pq){
  pq->front = pq->rear = -1;
}
int isFull(queue* pq){
  return(pq->rear == maxSize-1);
}
int isEmpty(queue* pq){
  return(pq->front == -1);
}
void addQueue(queue* pq, int no){
  if(isFull(pq)){
    printf("queue is Full\n");
    return;
  }
  if(isEmpty(pq)){
    pq->front = pq->rear = 0;
    pq->data[pq->rear] = no;
  }else{
    int i;
    for(i = pq->rear; i >= pq->front && pq->data[i]>no; i-- ){
      pq->data[i+1] = pq->data[i];
    }
    pq->data[i+1] = no;
    pq->rear++;
  }
}
int removeQueue(queue* pq){
  if(isEmpty(pq)){
    printf("Queue is Empty\n");
    return -1;
  }
  int num = pq->data[pq->front];
  if (pq->front == pq->rear){
    pq->front = pq->rear = -1;
  }else{
    pq->front++;
  }
  return num;
}
void displayQueue(queue *pq){
  if(isEmpty(pq)){
    printf("Queue is Empty\n");
    return;
  }else{
    for(int i = pq->front; i <= pq->rear; i++){
      printf("%d\t",pq->data[i]);
    }
    printf("\n");
  }
}
int main(){
int num = 0,choice = 0;
  queue q;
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