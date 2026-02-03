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
  return((rear+1)%maxSize == front);
  }
  int isEmpty(){
    return(front == -1);
  }
  void addQueue(int no){
    if(isFull()){
      cout<<"queue is Full\n";
      return;
    }
    if(isEmpty()){
      rear = front = 0;
    }else{
      rear = (rear+1)%maxSize;
    }
    data[rear] = no;
  }
  int removeQueue(){
    if(isEmpty()){
      cout<<"queue is empty\n";
      return -1;
    }
    int num = data[front];
    if(rear == front){
      front =rear = -1;
    }else{
      front = (front+1)%maxSize;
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
  cout<<"1.Add In queue\n2.Remove from queue\n3.Display Queue\n";
  while(1){
    cout<<"\nEnter your choice: ";
    cin>>choice;
    if((choice > 3) || (choice <= 0)){
      break;
    }
    switch(choice){
      case 1:
        cout<<"Enter the Number: ";
        cin>>num;
        q.addQueue(num);
        break;
      case 2:
        num = q.removeQueue();
        if(num != -1){
          cout<<"The removed element is: "<<num<<endl;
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