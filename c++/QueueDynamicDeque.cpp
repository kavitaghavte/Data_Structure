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
  void insertFromFront(int);
  void insertFromEnd(int);
  int deleteFromFront();
  int deleteFromEnd();
  void displayQueue();
};
int Queue :: isEmpty(){
    return(front == NULL);
  }
void Queue :: insertFromFront(int no){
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
    newn->next = front;
    front = newn;
    rear->next = front;
  }
}
void Queue :: insertFromEnd(int no){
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
int Queue :: deleteFromFront(){
  if(isEmpty()){
    cout<<"queue is empty"<<endl;
    return -1;
  }
  int num;
  num = front->data;
  if(front == rear){
    delete front;
    front = rear = NULL;
  }else{
    PNode temp = front;
    front = front->next;
    rear->next = front;
    delete temp;
  }
  return num;
}
int Queue :: deleteFromEnd(){
  if(isEmpty()){
    cout<<"queue is empty"<<endl;
    return -1;
  }
  int num = rear->data;
  if(front == rear){
    delete rear;
    front = rear = NULL;
  }else{
    PNode temp = front;
    while(temp->next != rear){
      temp = temp->next;
    }
    temp->next = front;
    delete rear;
    rear = temp;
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
 cout<<"1.Add from Front\n2.Addd From end\n3.Remove from Front\n4.Remove from End\n5.Display Queue\n";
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
          cout<<"The removed element is:\n"<<num;
        }
        break;
      case 4:
        num = q.deleteFromEnd();
        if(num != -1){
          cout<<"The removed element is:\n"<<num;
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