#include<iostream>
using namespace std;

typedef struct Stack
{
  int data;
  struct Stack* next;
}stack, *Pstack;

class dynamicStack{
  Pstack head;
  public:
  dynamicStack(){
    head = NULL;
  }
  ~dynamicStack(){
    Pstack temp = NULL;
    if(head != NULL){
      while(head != NULL){
        temp = head->next;
        delete head;
        head = temp;
      }
    }
  }
  void push(int);
  int pop();
  int peep();
  int isEmpty();
  void displayStack();
};
void dynamicStack :: push(int no){
  Pstack newn = new Stack;
  newn->data = no;
  newn->next = NULL;
  if(head == NULL){
    head = newn;
  }else{
    newn->next = head;
    head = newn;
  }
}
int dynamicStack :: pop(){
  int iRet = head->data;
  Pstack temp = head; 
  head = head->next;
  delete temp;
  return iRet;
}
int dynamicStack :: peep(){
  return(head->data);
}
int dynamicStack :: isEmpty(){
  if(head == NULL){
    return 1;
  }else{
    return 0;
  }
}
void dynamicStack :: displayStack(){
  if(head == NULL){
    return;
  }else{
    Pstack temp = head;
    while(temp != NULL){
      cout<<temp->data<<" --> ";
      temp = temp->next;
    }
    cout<<"\n";
  }
}
int main(){
  int num = 0,choice = 0;
  dynamicStack s;
  cout<<"1.Push\n2.pop\n3.peep\n4.Display Stack\n";
  while(1){
    cout<<"\nEnter your choice: ";
    cin>>choice;
    if((choice > 4) || (choice <= 0)){
      break;
    }
    switch(choice){
      case 1:
          cout<<"Enter the Number: ";
          cin>>num;
          s.push(num);
        break;
      case 2:
        if(s.isEmpty()){
          cout<<"Stack Underflow"<<endl;
        }else{
          cout<<"The poped element is: "<<s.pop()<<endl;
        }
        break;
      case 3:
        if(s.isEmpty()){
          cout<<"Stack Underflow"<<endl;
        }else{
          cout<<"The peeped element is: "<<s.peep()<<endl;
        }
        break;
      case 4: 
        s.displayStack();
        break;
      default: 
        break;
    }
  }
  return 0;
}