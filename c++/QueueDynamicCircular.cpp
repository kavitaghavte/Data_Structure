#include<iostream>
using namespace std;

typedef struct node{
  int data;
  struct node * next;
}Node, *PNode;

class Queue{
  PNode front,rear;
  public: 
  Queue(){
    front = rear = NULL;
  }
  ~Queue(){
    PNode temp = front;
    do{
      temp = front->next;
      delete front;
      front = temp;
    }while(temp != rear->next);
    front = rear = NULL;
  }
  int isEmpty();
  void addQueue(int);
  int removeQueue();
  void displayQueue();
};
int Queue :: isEmpty(){
    return(front == NULL);
  }
void Queue :: addQueue(int no){
  PNode newn = new Node;
  if(newn == NULL){
    return;
  }
  newn->data = no;
  newn->next = NULL;
  if(rear == NULL){
    front = rear = newn;
    newn->next = newn;
  }else{
    rear->next = newn;
    newn->next = front;
    rear = newn;
  }
}
int Queue :: removeQueue(){
  if(isEmpty()){
    cout<<"queue is empty"<<endl;
    return -1;
  }
  int num;
  if(front == rear){
    num = front->data;
    delete front;
    front = rear = NULL;
  }else{
    PNode temp = front;
    num = front->data;
    front = front->next;
    rear->next = front;
    delete temp;
  }
  return num;
}
void Queue :: displayQueue(){
  if(isEmpty()){
   cout<<"Queue is Empty"<<endl;
    return;
  }else{
    PNode temp = front;
    do{
      cout<<temp->data<<"\t";
      temp =temp->next;
    }while(temp != front);
   cout<<"\n";
  }
}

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
          cout<<"The removed element is:\n"<<num;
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