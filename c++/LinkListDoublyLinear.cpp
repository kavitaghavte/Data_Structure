#include<iostream>
using namespace std;

struct node{
  int data;
  struct node* next;
  struct node* prev;
};
typedef struct node Node;
typedef struct node* PNode;

class doublyLinearLinkedList{
  PNode head;
  public:
  doublyLinearLinkedList(){
    head = NULL;
  }
  ~doublyLinearLinkedList(){
    if(head != NULL){
      PNode temp = NULL;
      while(head != NULL){
        temp = head;
        head = head->next;
        delete temp;
      }
    }
  }
  bool createList();
  bool insertFirst(int);
  bool insertLast(int);
  bool insertAtPos(int, int);
  bool deleteFirst();
  bool deleteLast();
  bool deleteAtPos(int);
  int count();
  void DisplayList();
  void reverseList();
  int searchInLinkList(int);
  void sortLinkList();
};
bool doublyLinearLinkedList :: createList(){
  int iSize = 0, num = 0;
  PNode newn = NULL, temp = head;
  cout<<"Enter the size: ";
  cin>>iSize;
  for(int i = 1; i <= iSize ; i++){
    newn = new Node;
    newn->next = NULL;
    newn->prev = NULL;
    cout<<"Enter the Number: ";
    cin>>num;
    newn->data = num;
    if(head == NULL){
      head = newn;
      temp = head;
    }else{
      while(temp->next != NULL){
        temp = temp->next;
      }
      newn->prev = temp;
      temp->next = newn;
      temp = temp->next;
    }
  }
  return true;
}
bool doublyLinearLinkedList :: insertFirst(int no){
  PNode newn = new Node;
  if(newn == NULL){
    return false;
  }
  newn->data = no;
  newn->next = NULL;
  newn->prev = NULL;
  if(head == NULL){
    head = newn;
  }else{
    head->prev = newn;
    newn->next = head;
    head = newn; 
  }
  return true;
}
bool doublyLinearLinkedList :: insertLast(int no){
  PNode temp = head, newn = new Node;
  if(newn == NULL){
    return false;
  }
  newn->data = no;
  newn->next = NULL;
  newn->prev = NULL;
  if(head == NULL){
    head = newn;
  }else{
    while(temp->next != NULL){
      temp = temp->next;
    }
    temp->next = newn;
    newn->prev = temp;
  }
  return true;
}
bool doublyLinearLinkedList :: insertAtPos(int no, int pos){
  int iSize = count();
  if((pos <= 0)||(pos > iSize+1)){
    return false;
  }
  if(pos == 1){
    insertFirst(no);
  }else if(pos == iSize+1){
    insertLast(no);
  }else{
    PNode temp = head, newn = new Node;
    newn->data = no;
    newn->next = NULL;
    newn->prev = NULL;
    for(int i = 1; i < (pos-1); i++){
      temp = temp->next;
    }
    temp->next->prev = newn;
    newn->next = temp->next;
    newn->prev = temp;
    temp->next = newn;
  }
  return true;
}
bool doublyLinearLinkedList :: deleteFirst(){
 if(head == NULL){
  return false;
 }
 if(head->next == NULL){
  delete head;
  head = NULL;
 }else{
   head = head->next; 
   delete (head->prev);
   head->prev = NULL;
 }
 return true;
}
bool doublyLinearLinkedList :: deleteLast(){
  if(head == NULL){
    return false;
  }
  if(head->next == NULL){
    delete head;
    head = NULL;
  }else{
    PNode temp = head;
    while(temp->next != NULL){
      temp = temp->next;
    }
    temp->prev->next = NULL;
    delete temp;
  }
  return true;
}
bool doublyLinearLinkedList :: deleteAtPos(int pos){
  int iSize = count();
  if((head == NULL) || (pos <= 0) || (pos > iSize)){
    return false;
  }
  if(pos == 1){
    deleteFirst();
  }else if(pos == iSize){
    deleteLast();
  }else{
    PNode temp = head;
    for(int i = 1; i < pos; i++){
      temp =temp->next;
    }
    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;
    delete temp;
  }
  return true;
}
int doublyLinearLinkedList :: count(){
  if(head == NULL){
    return 0;
  }else{
    PNode temp = head;
    int iCnt = 0;
    while(temp != NULL){
      iCnt++;
      temp = temp->next;
    }
    return iCnt;
  }
}
void doublyLinearLinkedList :: DisplayList(){
  if(head == NULL){
    cout<<"List is Empty"<<endl;
    return;
  }else{
    PNode temp = head;
    while(temp != NULL){
      cout<<temp->data <<" --> ";
      temp = temp->next;
    }
    cout<<"NULL"<<endl;
  }
}
void doublyLinearLinkedList :: reverseList(){
  PNode curr = head, temp = NULL; 
  while(curr != NULL){
    temp = curr->prev;
    curr->prev = curr->next;
    curr->next = temp;
    curr = curr->prev;
  }
  if(temp != NULL){
    head = temp->prev;
  }
}
int doublyLinearLinkedList :: searchInLinkList(int no){
  PNode temp = head;
  int i = 0, iSize = count();
  for(i = 1; (i <= iSize) || (temp != NULL); i++){
    if(temp->data == no){
      break;
    }
    temp = temp->next;
  }
  if(i > iSize){
    return 0;
  }else{
    return i;
  }
}
void doublyLinearLinkedList :: sortLinkList(){
  if(head == NULL){
    return;
  }
  PNode ptr1 = NULL, ptr2 = NULL;
  int temp;
  for(ptr1 = head; ptr1->next != NULL; ptr1 = ptr1->next){
    for(ptr2 = ptr1->next; ptr2 != NULL; ptr2 = ptr2->next){
      if(ptr1->data > ptr2->data){
        temp = ptr1->data;
        ptr1->data = ptr2->data;
        ptr2->data = temp;
      }
    }
  }
}
int main(){
  int choice,num,pos;
  bool bRet;
  doublyLinearLinkedList dLLList;
  cout<<"1. Create List\n2. Insert First\n3. Insert Last\n4. Insert At Position\n5. Delete First\n6. Delete Last\n";
  cout<<"7. Delete at Position\n8. count\n9. Reverse List\n10. Search in Link List\n11. Sort Link List\n";
  while(1){
    cout<<"\nWhich operation Do you want to Perform: ";
    cin>>choice;
    if(choice > 11)
      break;
    switch(choice){
      case 1:
        dLLList.createList();
        dLLList.DisplayList();
        break;
      case 2:
        cout<<"Enter the element: " ;
        cin>>num;
        dLLList.insertFirst(num);
        dLLList.DisplayList();
        break;
      case 3:
        cout<<"Enter the element: ";
        cin>>num;
        dLLList.insertLast(num);
        dLLList.DisplayList();
        break;
      case 4:
        cout<<"Enter the element: ";
        cin>>num;
        cout<<"Enter the position: ";
        cin>>pos;
        dLLList.insertAtPos(num,pos);
        dLLList.DisplayList();
        break;
      case 5:
        bRet = dLLList.deleteFirst();
        if(bRet){
          cout<<"First element deleted successfully"<<endl;
          dLLList.DisplayList();
        }else{
          cout<<"First element NOT deleted"<<endl;
          dLLList.DisplayList();
        }
        break;
      case 6:
        bRet = dLLList.deleteLast();
        if(bRet){
          cout<<"Last element deleted successfully"<<endl;
          dLLList.DisplayList();
        }else{
          cout<<"Last element NOT deleted"<<endl;
          dLLList.DisplayList();
        }
        break;
      case 7:
        cout<<"Enter the position: ";
        cin>>pos;
        dLLList.deleteAtPos(pos);
        dLLList.DisplayList();
        break;
      case 8:
        int iCnt;
        iCnt = dLLList.count();
        cout<<"Count is: "<<iCnt<<endl;
        break;
      case 9: 
        dLLList.reverseList();
        dLLList.DisplayList();
        break;
      case 10: 
        int iRet;
        cout<<"Enter the element to search in list: ";
        cin>>num;
        iRet = dLLList.searchInLinkList(num);
        if(iRet){
          cout<<"Number is found at position "<<iRet<<endl;
        }else{
          cout<<"Number is not found "<<endl;
        }
        break;
      case 11:
        dLLList.sortLinkList();
        dLLList.DisplayList();
        break;
      default:
      break;
    }
  }
  return 0;
}