#include<iostream>
using namespace std;

struct node{
  int data;
  struct node* next;
};
typedef struct node Node;
typedef struct node* PNode;
class singlyLinkedList{
  PNode head;
  public:
  singlyLinkedList(){
    head = NULL;
  }
  ~singlyLinkedList(){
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
bool singlyLinkedList :: createList(){
  int iSize = 0, num = 0;
  PNode newn = NULL, temp = head;
  cout<<"Enter the size: ";
  cin>>iSize;
  for(int i = 1; i <= iSize ; i++){
    newn = new Node;
    newn->next = NULL;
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
      temp->next = newn;
    }
  }
  return true;
}
bool singlyLinkedList :: insertFirst(int data){
  PNode newn = new Node;
  if(newn == NULL){
    return false;
  }
  newn->data = data;
  newn->next = NULL;
  if(head == NULL){
    head = newn;
  }else{
    newn->next = head;
    head = newn;
  }
  return true;
}
bool singlyLinkedList :: insertLast(int data){
  PNode newn = NULL, temp = head;
  newn = new Node;
  if(newn == NULL){
    return false;
  }
  newn->data = data;
  newn->next = NULL;
  if(head == NULL){
    head = newn;
  }else{
    while(temp->next != NULL){
      temp = temp->next;
    }
    temp->next = newn;
  }
  return true;
}
bool singlyLinkedList :: insertAtPos(int no, int pos){
  int iSize = count();
  if((head == NULL) || (pos > iSize+1) || (pos <= 0)){
    return false;
  }
  if(pos == 1){
    insertFirst(no);
  }else if(pos == iSize+1){
    insertLast(no);
  }else{
    PNode newn = NULL, temp = head;
    newn = new Node;
    if(newn == NULL){
      return false;
    }
    newn->data = no;
    newn->next = NULL;
    for(int i = 1; i<(pos-1); i++){
      temp = temp->next;
    }
    newn->next = temp->next;
    temp->next = newn;
    
  }
  return true;
}
bool singlyLinkedList :: deleteFirst(){
  PNode temp = head;
  if(head == NULL){
    return false;
  }else{
    head = temp->next;
    delete temp;
    return true;
  }
}
bool singlyLinkedList :: deleteLast(){
  PNode temp1 = head, temp2 = NULL;
  if(head == NULL){
    return false;
  }
  if(head->next == NULL){
    delete head;
    head = NULL;
  }else{
    while(temp1->next != NULL){
      temp2 = temp1;
      temp1 = temp1->next;
    }
    delete temp1;
    temp2->next = NULL;
  }
  return true;
}
bool singlyLinkedList :: deleteAtPos(int pos){
  int iSize = count();
  if((head == NULL) || (pos <= 0) || (pos > iSize)){
    return false;
  }
  if(pos == 1){
    deleteFirst();
  }else if(pos == iSize){
    deleteLast();
  }else{
    PNode temp1 = NULL, temp2 = head;
    for(int i = 1; i <= (pos-1); i++){
      temp1 = temp2;
      temp2 = temp2->next;
    }
    temp1->next = temp2->next;
    delete temp2;
  }
  return true;
}
int singlyLinkedList :: count(){
  PNode temp=head;
  int iCnt = 0;
  if(temp == NULL){
    return iCnt;
  }else{
    while(temp != NULL){
      iCnt++;
      temp = temp->next;
    }
    return iCnt;
  }
}
void singlyLinkedList :: DisplayList(){
  if(head == NULL){
    cout<<"List is Empty"<<endl;
    return;
  }
  if(head != NULL){
    PNode temp=head;
    while(temp != NULL){
      cout<<temp->data<<" --> \t";
      temp = temp->next;
    }
    cout<<"NULL\n";
  }
}
void singlyLinkedList :: reverseList(){
  PNode curr = head, next = NULL, prev = NULL; 
  while(curr != NULL){
    next = curr->next;
    curr->next = prev;
    prev = curr;
    curr = next;
  }
  head = prev;
}
int singlyLinkedList :: searchInLinkList(int no){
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
void singlyLinkedList :: sortLinkList(){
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
  singlyLinkedList slList;
  cout<<"1. Create List\n2. Insert First\n3. Insert Last\n4. Insert At Position\n5. Delete First\n6. Delete Last\n";
  cout<<"7. Delete at Position\n8. count\n9. Reverse List\n10. Search in Link List\n11. Sort Link List\n";
  while(1){
    cout<<"\nWhich operation Do you want to Perform: ";
    cin>>choice;
    if(choice > 11)
      break;
    switch(choice){
      case 1:
        slList.createList();
        slList.DisplayList();
        break;
      case 2:
        cout<<"Enter the element: " ;
        cin>>num;
        slList.insertFirst(num);
        slList.DisplayList();
        break;
      case 3:
        cout<<"Enter the element: ";
        cin>>num;
        slList.insertLast(num);
        slList.DisplayList();
        break;
      case 4:
        cout<<"Enter the element: ";
        cin>>num;
        cout<<"Enter the position: ";
        cin>>pos;
        slList.insertAtPos(num,pos);
        slList.DisplayList();
        break;
      case 5:
        bRet = slList.deleteFirst();
        if(bRet){
          cout<<"First element deleted successfully"<<endl;
          slList.DisplayList();
        }else{
          cout<<"First element NOT deleted"<<endl;
          slList.DisplayList();
        }
        break;
      case 6:
        bRet = slList.deleteLast();
        if(bRet){
          cout<<"Last element deleted successfully"<<endl;
          slList.DisplayList();
        }else{
          cout<<"Last element NOT deleted"<<endl;
          slList.DisplayList();
        }
        break;
      case 7:
        cout<<"Enter the position: ";
        cin>>pos;
        slList.deleteAtPos(pos);
        slList.DisplayList();
        break;
      case 8:
        int iCnt;
        iCnt = slList.count();
        cout<<"Count is: "<<iCnt<<endl;
        break;
      case 9: 
        slList.reverseList();
        slList.DisplayList();
        break;
      case 10: 
        int iRet;
        cout<<"Enter the element to search in list: ";
        cin>>num;
        iRet = slList.searchInLinkList(num);
        if(iRet){
          cout<<"Number is found at position "<<iRet<<endl;
        }else{
          cout<<"Number is not found "<<endl;
        }
        break;
      case 11:
        slList.sortLinkList();
        slList.DisplayList();
        break;
      default: 
      break;
    }
  }
  return 0;
}