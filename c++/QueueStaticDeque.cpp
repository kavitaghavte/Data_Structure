#include<iostream>
using namespace std;
#define maxSize 50

class Queue{
  int data[maxSize];
  int front,rear;
  public: 
  Queue(){
    front = rear = -1;
  }
  int isFull(){
    return((front == 0 && rear == maxSize-1) || (front == rear+1));
  }
  int isEmpty(){
    return(front == -1);
  }
  void insertFromFront(int no){
    if(isFull()){
      cout<<"queue is Full\n";
      return;
    }
    if(isEmpty()){
      rear = front = 0;
    }else if(front == 0){
      front = maxSize-1;
    }else{
      front--;
    }
    data[front] = no;
  }
  void insertFromEnd(int no){
    if(isFull()){
      cout<<"queue is Full\n";
      return;
    }
    if(isEmpty()){
      rear = front = 0;
    }else if(rear == maxSize-1){
      rear = 0;
    }else{
      rear++;
    }
    data[rear] = no;
  }
  int deleteFromFront(){
    if(isEmpty()){
      cout<<"queue is empty\n";
      return -1;
    }
    int num = data[front];
    if(rear == front){
      front = rear = -1;
    }else if(front == maxSize-1){
      front = 0;
    }else{
      front++;
    }
    return num;
  }
  int deleteFromEnd(){
    if(isEmpty()){
      cout<<"queue is empty\n";
      return -1;
    }
    int num = data[rear];
    if(rear == front){
      front = rear = -1;
    }else if(rear == 0){
      rear = maxSize-1;
    }else{
      rear--;
    }
    return num;
  }
  void displayQueue(){
    if(isEmpty()){
      cout<<"Queue is Empty\n";
      return;
    }else{
      int i = front;
      while(1){
        cout<<data[i]<<"\t";
        if(i == rear){
          break;
        }
        i = (i+1)%maxSize;
      }
      cout<<"\n";
    }
  }
};
int main(){
  int num = 0,choice = 0;
  Queue q;
  cout<<"1.Add From Front\n2.Add From End\n3.Remove from Front\n4.Remove from End\n5.Display Queue\n";
  while(1){
    cout<<"\nEnter your choice: ";
    cin>>choice;
    if((choice > 5) || (choice <= 0)){
      break;
    }
    switch(choice){
      case 1:
        cout<<"Enter the Number: ";
        cin>>num;
        q.insertFromFront(num);
        break;
      case 2:
        cout<<"Enter the Number: ";
        cin>>num;
        q.insertFromEnd(num);
        break;
      case 3:
        num = q.deleteFromFront();
        if(num != -1){
          cout<<"The removed element is: "<<num<<endl;
        }
        break;
      case 4:
        num = q.deleteFromEnd();
        if(num != -1){
          cout<<"The removed element is: "<<num<<endl;
        }
        break;
      case 5:
        q.displayQueue();
        break;
      default: 
        break;
    }
  }
  return 0;
}