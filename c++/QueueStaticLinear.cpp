#include<iostream>
#define maxSize 50

class Queue{
  int data[maxSize];
  int front,rear;
  public: 
  Queue(){
    front = rear = -1;
  }
  int isFull(){
  return(rear == maxSize-1);
  }
  int isEmpty(){
    return(front ==rear);
  }
  void addQueue(int no){
    if(isFull()){
      printf("queue is Full\n");
      return;
    }
    rear++;
    data[rear] = no;
  }
  int removeQueue(){
    if(isEmpty()){
      printf("queue is empty\n");
      return -1;
    }else{
      int num;
      front++;
      num =data[front];
      if (front ==rear){
        front =rear = -1;
      }
      return num;
    }
  }
  void displayQueue(){
    if(isEmpty()){
      printf("Queue is Empty\n");
      return;
    }else{
      for(int i = front+1; i <=rear; i++){
        printf("%d\t",data[i]);
      }
      printf("\n");
    }
  }
};
int main(){
  int num = 0,choice = 0;
  Queue q;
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
        q.addQueue(num);
        break;
      case 2:
        num = q.removeQueue();
        if(num != -1){
          printf("The removed element is: %d\n",num);
        }
        break;
      case 3:
        q.displayQueue();
        break;
      default: 
        break;
    }
  }
  return 0;
}