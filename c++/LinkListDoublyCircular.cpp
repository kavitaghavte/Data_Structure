#include<iostream>
using namespace std;

struct node{
  int data;
  struct node* next;
  struct node* prev;
};
typedef struct node Node;
typedef struct node* PNode;
class doublyCircularLinkedList{
  PNode head;
  PNode tail;
  int iSize;
  public:
  doublyCircularLinkedList(){
    head = NULL;
    tail = NULL;
    iSize = 0;

  }
  ~doublyCircularLinkedList(){
    if((head != NULL) && (tail != NULL)){
      PNode temp = NULL;
      do{
        temp = head;
        head = head->next;
        delete temp;
      }while(head != tail->next);
      head = NULL;
      tail = NULL;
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
bool doublyCircularLinkedList :: createList(){
  int length = 0, no = 0;
  PNode newn = NULL;
  cout<<"Enter the size of List: ";
  cin>>length;
  for(int i = 1; i <= length; i++){
    newn = new Node;
    cout<<"Enter the element: ";
    cin>>no;
    newn->data = no;
    newn->next = NULL;
    newn->prev = NULL;
    if((head == NULL) && (tail == NULL)){
      head = newn;
      tail = newn;
    }else{
      tail->next = newn;
      newn->prev = tail;
      tail = newn;
    }
    newn->next = head;
    head->prev = tail;
    iSize++;
  }
  return true;
}
bool doublyCircularLinkedList :: insertFirst(int no){
  PNode newn = new Node;
  if(newn == NULL){
    return false;
  }
  newn->data = no;
  newn->next = NULL;
  newn->prev = NULL;
  if((head == NULL) && (tail == NULL)){
    head = newn;
    tail = newn;
  }else{
    head->prev = newn;
    newn->next = head;
    head = newn;
  }
  tail->next = newn;
  newn->prev = tail;
  iSize++;
  return true;
}
bool doublyCircularLinkedList :: insertLast(int no){
  PNode newn = new Node;
  if(newn == NULL){
    return false;
  }
  newn->data = no;
  newn->next = NULL;
  newn->prev = NULL;
  if((head == NULL) && (tail == NULL)){
    head = newn;
    tail = newn;
  }else{
    newn->prev = tail;
    tail->next = newn;
    tail = newn;
  }
  head->prev = tail;
  newn->next = head;
  iSize++;
  return true;
}
bool doublyCircularLinkedList :: insertAtPos(int no, int pos){
  if((pos <= 0) || (pos > iSize+1)){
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
    for(int i = 1; i < pos-1; i++){
      temp = temp->next;
    }
    temp->next->prev = newn;
    newn->next = temp->next;
    newn->prev = temp;
    temp->next = newn;
    iSize++;
  }
}
bool doublyCircularLinkedList :: deleteFirst(){
  if((head == NULL) && (tail == NULL)){
    return false;
  }
  if(head == tail){
    delete head;
    head = NULL;
    tail = NULL;
  }else{
    head = head->next;
    delete tail->next;
    tail->next = head;
    head->prev = tail;
  }
  iSize--;
  return true;
}
bool doublyCircularLinkedList :: deleteLast(){
  if((head == NULL) && (tail == NULL)){
    return false;
  }
  if(head == tail){
    delete head;
    head = NULL;
    tail = NULL;
  }else{
    tail = tail->prev;
    delete head->prev;
    tail->next = head;
    head->prev = tail;
  }
  iSize--;
  return true;
}
bool doublyCircularLinkedList :: deleteAtPos(int pos){
  if((head == NULL) && (tail == NULL) || (pos < 1) || (pos > iSize)){
    return false;
  }
  if(pos == 1){
    deleteFirst();
  }else if(pos == iSize){
    deleteLast();
  }else{
    PNode temp = head;
    for(int i = 1; i < pos; i++){
      temp = temp->next;
    }
    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;
    delete temp;
    iSize--;
  }
  return true;
}
int doublyCircularLinkedList :: count(){
  if((head == NULL) && (tail == NULL)){
    return 0;
  }else{
    PNode temp = head;
    int  iCnt = 0;
    do{
      iCnt++;
      temp = temp->next;
    }while(temp != tail->next);
    return iCnt;
  }
}
void doublyCircularLinkedList :: DisplayList(){
  if((head == NULL) && (tail == NULL)){
    cout<<"List is Empty"<<endl;
    return;
  }else{
    PNode temp = head;
    do{
      cout<<temp->data<<" --> ";
      temp = temp->next;
    }while(temp != tail->next);
    cout<<"NULL -->"<<endl;
  }
}
void doublyCircularLinkedList :: reverseList(){
  PNode curr = head, temp = NULL; 
  do{
    temp = curr->next;
    curr->next = curr->prev;
    curr->prev = temp;
    curr = temp;
  }while(curr != head);
  temp = head;
  head = tail;
  tail = temp;
}
int doublyCircularLinkedList :: searchInLinkList(int no){
  int iSize = count();
  PNode temp = head;
  int i = 0;
  for(i = 1; i <= iSize; i++){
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
void doublyCircularLinkedList :: sortLinkList(){
  if(head == NULL){
    return;
  }
  PNode ptr1 = NULL, ptr2 = NULL;
  int temp;
  for(ptr1 = head; ptr1->next != head; ptr1 = ptr1->next){
    for(ptr2 = ptr1->next; ptr2 != head; ptr2 = ptr2->next){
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
  doublyCircularLinkedList dclList;
  cout<<"1. Create List\n2. Insert First\n3. Insert Last\n4. Insert At Position\n5. Delete First\n6. Delete Last\n";
  cout<<"7. Delete at Position\n8. count\n9. Reverse List\n10. Search in Link List\n11. Sort Link List\n";
  while(1){
    cout<<"\nWhich operation Do you want to Perform: ";
    cin>>choice;
    if(choice > 11)
      break;
    switch(choice){
      case 1:
        dclList.createList();
        dclList.DisplayList();
        break;
      case 2:
        cout<<"Enter the element: " ;
        cin>>num;
        dclList.insertFirst(num);
        dclList.DisplayList();
        break;
      case 3:
        cout<<"Enter the element: ";
        cin>>num;
        dclList.insertLast(num);
        dclList.DisplayList();
        break;
      case 4:
        cout<<"Enter the element: ";
        cin>>num;
        cout<<"Enter the position: ";
        cin>>pos;
        dclList.insertAtPos(num,pos);
        dclList.DisplayList();
        break;
      case 5:
        bRet = dclList.deleteFirst();
        if(bRet){
          cout<<"First element deleted successfully"<<endl;
          dclList.DisplayList();
        }else{
          cout<<"First element NOT deleted"<<endl;
        }
        break;
      case 6:
        bRet = dclList.deleteLast();
        if(bRet){
          cout<<"Last element deleted successfully"<<endl;
          dclList.DisplayList();
        }else{
          cout<<"Last element NOT deleted"<<endl;
        }
        break;
      case 7:
        cout<<"Enter the position: ";
        cin>>pos;
        dclList.deleteAtPos(pos);
        dclList.DisplayList();
        break;
      case 8:
        int iCnt;
        iCnt = dclList.count();
        cout<<"Count is: "<<iCnt<<endl;
        break;
      case 9: 
        dclList.reverseList();
        dclList.DisplayList();
        break;
      case 10: 
        int iRet;
        cout<<"Enter the element to search in list: ";
        cin>>num;
        iRet = dclList.searchInLinkList(num);
        if(iRet){
          cout<<"Number is found at position "<<iRet<<endl;
        }else{
          cout<<"Number is not found "<<endl;
        }
        break;
      case 11:
        dclList.sortLinkList();
        dclList.DisplayList();
        break;
      default: 
      break;
    }
  }
  return 0;
}