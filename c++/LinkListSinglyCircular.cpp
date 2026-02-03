#include<iostream>
using namespace std;

struct node{
  int data;
  struct node* next;
};
typedef struct node Node;
typedef struct node* PNode;
class singlyCircularLinkedList{
  PNode head,tail;
  public:
  singlyCircularLinkedList(){
    head = NULL;
    tail = NULL;
  }
  ~singlyCircularLinkedList(){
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
bool singlyCircularLinkedList :: createList(){
  int iSize = 0, num = 0;
  PNode newn = NULL;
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
      tail = head;
      newn->next = head;
    }else{
      tail->next = newn;
      newn->next = head;
      tail = newn;
    }
  }
  return true;
}
bool singlyCircularLinkedList :: insertFirst(int no){
  PNode newn = new Node;
  if(newn == NULL){
    return false;
  }
  newn->data = no;
  newn->next = NULL;
  if((head == NULL)&&(tail == NULL)){
    head = newn;
    tail = newn;
    tail->next = newn;
  }else{
    newn->next = head;
    head = newn;
    tail->next = head;
  }
  return true;
}
bool singlyCircularLinkedList :: insertLast(int no){
  PNode newn = new Node;
  if(newn == NULL){
    return false;
  }
  newn->data=no;
  newn->next = NULL;
  if((head == NULL)&&(tail == NULL)){
    head = newn;
    tail = newn;
    newn->next = head;
  }else{
    tail->next = newn;
    tail = newn;
    newn->next = head;
  }
  return true;
}
bool singlyCircularLinkedList :: insertAtPos(int no, int pos){
  int iSize = count();
  if((pos <= 0) || (pos > iSize+1)){
    return false;
  }
  if(pos == 1){
    insertFirst(no);
  }else if(pos == iSize+1){
    insertLast(no);
  }else{
    PNode newn = new Node, temp = head;
    if(newn == NULL){
      return false;
    }
    newn->data = no;
    newn->next = NULL;
    for(int i = 1; i < (pos-1); i++){
      temp = temp->next;
    }
    newn->next = temp->next;
    temp->next = newn;
  }
  return true;
}
bool singlyCircularLinkedList :: deleteFirst(){
  if((head == NULL) && (tail == NULL)){
    return false;
  }
  if(head == tail){
    delete head;
    head = NULL;
    tail = NULL;
  }else{ 
    PNode temp = head;
    head = head->next;
    tail->next = head;
    delete temp;
    return true;
  }
}
bool singlyCircularLinkedList :: deleteLast(){
  PNode temp = head;
  if((head == NULL) && (tail == NULL)){
    return false;
  }
  if(head == tail){
    delete head;
    head = NULL;
    tail = NULL;
  }else{ 
    while(temp->next != tail){
      temp = temp->next;
    }
    delete tail;
    tail = temp;
    tail->next = head;
  }
  return true;
}
bool singlyCircularLinkedList :: deleteAtPos(int pos){
  int iSize = count();
  if((head == NULL) || (tail == NULL) || (pos <= 0)|| (pos > iSize)){
    return false;
  }
  if(pos == 1){
    deleteFirst();
  }else if(pos == iSize){
    deleteLast();
  }else{
    PNode temp1 = NULL, temp2 = head;
    for(int i = 1; i <= (pos-1) ; i++){
      temp1 = temp2;
      temp2 = temp2->next;
    }
    temp1->next= temp2->next;
    delete temp2;
  }
}
int singlyCircularLinkedList :: count(){
  PNode temp = head;
  int iCnt = 0;
  if((head == NULL) && (tail == NULL)){
    return 0;
  }
  do{
    iCnt++;
    temp = temp->next;
  }while(temp != tail->next);
  return iCnt;
}
void singlyCircularLinkedList :: DisplayList(){
  PNode temp = head;
  if((head == NULL) && (tail == NULL)){
    cout<<"List is Empty"<<endl;
    return;
  }
  do{
    cout<<temp->data<<" --> ";
    temp = temp->next;
  }while(temp != tail->next);
  cout<<"NULL\n";
}
void singlyCircularLinkedList :: reverseList(){
  PNode next = NULL, curr = head, prev = tail; 
  if(head == NULL || head == tail){
    return;
  }
  do{
    next = curr->next;
    curr->next = prev;
    prev = curr;
    curr = next;
  }while(curr != head);
  tail = head;
  head = prev;
}
int singlyCircularLinkedList :: searchInLinkList(int no){
  PNode temp = head;
  int i = 0, iSize = count();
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
void singlyCircularLinkedList :: sortLinkList(){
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
  singlyCircularLinkedList sclList;
  cout<<"1. Create List\n2. Insert First\n3. Insert Last\n4. Insert At Position\n5. Delete First\n6. Delete Last\n";
  cout<<"7. Delete at Position\n8. count\n9. Reverse List\n10. Search in Link List\n11. Sort Link List\n";
  while(1){
    cout<<"\nWhich operation Do you want to Perform: ";
    cin>>choice;
    if(choice > 11)
      break;
    switch(choice){
      case 1:
      sclList.createList();
        sclList.DisplayList();
        break;
      case 2:
        cout<<"Enter the element: " ;
        cin>>num;
        sclList.insertFirst(num);
        sclList.DisplayList();
        break;
      case 3:
        cout<<"Enter the element: ";
        cin>>num;
        sclList.insertLast(num);
        sclList.DisplayList();
        break;
      case 4:
        cout<<"Enter the element: ";
        cin>>num;
        cout<<"Enter the position: ";
        cin>>pos;
        sclList.insertAtPos(num,pos);
        sclList.DisplayList();
        break;
      case 5:
        bRet = sclList.deleteFirst();
        if(bRet){
          cout<<"First element deleted successfully"<<endl;
          sclList.DisplayList();
        }else{
          cout<<"First element NOT deleted"<<endl;
        }
        break;
      case 6:
        bRet = sclList.deleteLast();
        if(bRet){
          cout<<"Last element deleted successfully"<<endl;
          sclList.DisplayList();
        }else{
          cout<<"Last element NOT deleted"<<endl;
        }
        break;
      case 7:
        cout<<"Enter the position: ";
        cin>>pos;
        sclList.deleteAtPos(pos);
        sclList.DisplayList();
        break;
      case 8:
        int iCnt;
        iCnt = sclList.count();
        cout<<"Count is: "<<iCnt<<endl;
        break;
      case 9: 
        sclList.reverseList();
        sclList.DisplayList();
        break;
      case 10: 
        int iRet;
        cout<<"Enter the element to search in list: ";
        cin>>num;
        iRet = sclList.searchInLinkList(num);
        if(iRet){
          cout<<"Number is found at position "<<iRet<<endl;
        }else{
          cout<<"Number is not found "<<endl;
        }
        break;
      case 11:
        sclList.sortLinkList();
        sclList.DisplayList();
        break;
      default: 
      break;
    }
  }
  return 0;
}