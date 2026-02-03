#include<stdio.h>
#include<stdlib.h>

typedef struct node{
  int data;
  struct node* next;
  struct node* prev;
}Node,* PNode, **PPNode;

int count(PNode head,PNode tail){
  int iCnt = 0;
  if(( head == NULL) && (tail == NULL)){
    return 0;
  }else{
    do{
        iCnt++;
        head = head->next;
    }while(head != tail->next);
    return iCnt;
  }
}
void DisplayList(PNode head,PNode tail){
  if(( head == NULL) && (tail == NULL)){
    printf("List is Empty!\n");
    return;
  }else{
    do{
        printf("%d -->",head->data);
        head = head->next;
    }while(head != tail->next);
     printf("NULL -->\n");
  }
}
void createList(PPNode head,PPNode tail){
  int iSize = 0, num = 0;
  PNode newn = NULL;
  printf("Enter the size of list: ");
  scanf("%d",&iSize);
  for(int i = 1; i <= iSize; i++){
    newn = (PNode)malloc(sizeof(Node));
    newn->next = NULL;
    newn->prev = NULL;
    printf("Enter the Number: ");
    scanf("%d", &num); 
    newn->data = num;
    if((*head == NULL) && (*tail == NULL)){
      *head = newn;
      *tail = newn;
    }else{
      (*tail)->next = newn;
      newn->prev = *tail;
      *tail = newn;
    }
    newn->next = *head;
    (*head)->prev = *tail;
  }
}
void insertFirst(PPNode head,PPNode tail,int no){
  PNode newn = (PNode)malloc(sizeof(Node));
  if(newn == NULL){
    return;
  }
  newn->data = no;
  newn->next = NULL;
  newn->prev = NULL;
  if((*head == NULL) && (*tail == NULL)){
    *head = newn;
    *tail = newn;
  }else{
    newn->next = *head;
    (*head)->prev = newn;
    *head = newn;
  }
  (*tail)->next = (*head);
  newn->prev = *tail;
}
void insertLast(PPNode head,PPNode tail,int no){
  PNode newn = (PNode)malloc(sizeof(Node));
  if(newn == NULL){
    return;
  }
  newn->data = no;
  newn->next = NULL;
  newn->prev = NULL;
  if((*head == NULL) && (*tail == NULL)){
    *head = newn;
    *tail = newn;
  }else{
    newn->prev = *tail;
    (*tail)->next = newn;
    *tail = newn;
  }
  newn->next = *head;
  (*head)->prev = *tail;
}
void insertAtPos(PPNode head,PPNode tail,int no, int pos){
  int iCount = count(*head, *tail);
  if((pos <= 0) || (pos > iCount+1)){
    return;
  }
  if(pos == 1){
    insertFirst(head, tail, no);
  }else if(pos == iCount+1){
    insertLast(head,tail,no);
  }else{
    PNode temp = *head, newn = NULL;
    newn = (PNode)malloc(sizeof(Node));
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
  }
}
void deleteFirst(PPNode head,PPNode tail){
 if((*head == NULL) ||(*tail == NULL)){
  return;
 }
 if(*head == *tail){
  free(*head);
  *head = NULL;
  *tail = NULL;
 }else{
  *head = (*head)->next;
  free((*tail)->next);
  (*tail)->next = *head;
  (*head)->prev = *tail;
 }
}
void deleteLast(PPNode head,PPNode tail){
  if((*head == NULL) ||(*tail == NULL)){
    return;
  }
  if(*head == *tail){
    free(*tail);
    *head = NULL;
    *tail = NULL;
  }else{
    *tail = (*tail)->prev;
    free((*head)->prev);
    (*tail)->next = *head;
    (*head)->prev = *tail;
  }
}
void deleteAtPos(PPNode head,PPNode tail,int pos){
  int iCnt = count(*head, *tail);
  if((*head == NULL) ||(*tail == NULL) || (pos <= 0) || (pos > iCnt)){
    return;
  }
  if(pos == 1){
    deleteFirst(head,tail);
  }else if(pos == iCnt){
    deleteLast(head, tail);
  }else{
    PNode temp = *head;
    for(int i = 1; i < pos; i++){
      temp = temp->next;
    }
    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;
    free(temp);
  }
}
void reverseList(PPNode head, PPNode tail){
  if(*head == NULL || *head == *tail){
    return;
  }
  PNode curr = *head, temp = NULL;
  do{
    temp = curr->next;
    curr->next = curr->prev;
    curr->prev = temp;
    curr = temp;
  }while(curr != *head);
  temp = *head;
  *head = *tail;
  *tail = temp;
}
int searchInLinkList(PNode head, PNode tail, int no){
  if(head == NULL){
    return 0;
  }
  int iSize = count(head,tail), i = 0;
  for(i = 1; i <= iSize; i++){
    if(head->data == no){
      break;
    }
    head = head->next;
  }
  if(i > iSize){
    return 0;
  }else{
    return 1;
  }
}
void sortLinkList(PPNode head, PPNode tail){
  if(*head == NULL){
    return;
  }
  PNode ptr1 = NULL, ptr2 = NULL;
  int temp;
  for(ptr1 = *head; ptr1->next != *head; ptr1 = ptr1->next){
    for(ptr2 = ptr1->next; ptr2 != *head; ptr2 = ptr2->next){
      if(ptr1->data > ptr2->data){
        temp = ptr1->data;
        ptr1->data = ptr2->data;
        ptr2->data = temp;
      }
    }
  }
}
void deleteList(PPNode head, PPNode tail){
  if(*head == NULL && tail == NULL){
    return;
  }
  PNode temp = NULL;
  do{
    temp = *head;
    *head = (*head)->next;
    free(temp);
  }while(*head != (*tail)->next);
  *head = NULL;
  *tail = NULL;
}
int main(){
  PNode first = NULL, last = NULL;
  int choice,num,pos,iCnt;
  printf("1. Create List\n2. Insert First\n3. Insert Last\n4. Insert At Position\n5. Delete First\n6. Delete Last\n");
  printf("7. Delete at Position\n8. count\n9. Reverse List\n10. Search in Link List\n11. Sort Link List\n12. Delete List\n");
  while(1){
    printf("\nWhich operation Do you want to Perform: ");
    scanf("%d",&choice);
    if(choice > 12)
      break;
    switch(choice){
      case 1:
        createList(&first,&last);
        DisplayList(first,last);
        break;
      case 2:
        printf("Enter the element: " );
        scanf("%d",&num);
        insertFirst(&first,&last,num);
        DisplayList(first,last);
        break;
      case 3:
        printf("Enter the element: ");
        scanf("%d",&num);
        insertLast(&first,&last,num);
        DisplayList(first,last);
        break;
      case 4:
        printf("Enter the element: ");
        scanf("%d",&num);
        printf("Enter the position: ");
        scanf("%d",&pos);
        insertAtPos(&first,&last,num,pos);
        DisplayList(first,last);
        break;
      case 5:
        deleteFirst(&first,&last);
        DisplayList(first,last);
        break;
      case 6:
        deleteLast(&first,&last);
        DisplayList(first,last);
        break;
      case 7:
        printf("Enter the position: ");
        scanf("%d",&pos);
        deleteAtPos(&first,&last,pos);
        DisplayList(first,last);
        break;
      case 8:
        iCnt = count(first,last);
        printf("Count is: %d\n",iCnt);
        break;
      case 9:
        reverseList(&first,&last);
        DisplayList(first,last);
        break;
      case 10:
        printf("Enter the number to be searched: " );
        scanf("%d",&num);
        if(searchInLinkList(first,last,num)){
          printf("Number is found in linked list\n");
        }else{
          printf("Number Not found !!!\n");
        }
        break;
      case 11:
        sortLinkList(&first,&last);
        DisplayList(first,last);
        break;
      case 12:
        deleteList(&first,&last);
        DisplayList(first,last);
        break;
      default: 
        deleteList(&first,&last);
        break;
    }
  }
  return 0;
}