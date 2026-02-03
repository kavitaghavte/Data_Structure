#include<iostream>
using namespace std;

class staticStack{
  int iSize, top;
  int *data;
  public:
  staticStack(int length = 10){
    iSize = length;
    top = -1;
    data = new int[iSize];
  }
  ~staticStack(){
    if(this->data !=NULL){
      delete []data;
    }
  }
  void push(int);
  int pop();
  int peep();
  int isEmpty();
  int isFull();
  void displayStack();
};
void staticStack :: push(int no){
  data[++top] = no;
}
int staticStack :: pop(){
  return(data[top--]);
}
int staticStack :: peep(){
  return(data[top]);
}
int staticStack :: isFull(){
  if(this->top == this->iSize-1){
    return 1;
  }else{
    return 0;
  }
}
int staticStack :: isEmpty(){
  if(this->top == -1){
    return 1;
  }else{
    return 0;
  }
}
void staticStack :: displayStack(){
  for(int i = top; i >=0 ; i--){
    cout<<data[i]<<"\t";
  }
  cout<<"\n";
}
int main(){
  int num = 0,choice = 0;
  staticStack s;
  cout<<"1.Push\n2.pop\n3.peep\n4.Display Stack\n";
  while(1){
    cout<<"\nEnter your choice: ";
    cin>>choice;
    if((choice > 4) || (choice <= 0)){
      break;
    }
    switch(choice){
      case 1:
        if(s.isFull()){
          cout<<"Stack Overflow"<<endl;
        }else{
          cout<<"Enter the Number: ";
          cin>>num;
          s.push(num);
        }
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
          cout<<"The poped element is: "<<s.peep()<<endl;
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