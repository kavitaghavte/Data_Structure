#include<stdio.h>
#include<stdlib.h>

typedef struct node{
  int data;
  struct node* next;
  struct node* prev;
}Node,* PNode, **PPNode;

void createList(PPNode head){
  PNode newn = NULL, temp = *head;
  int size = 0, num = 0;
  printf("Enter the size of list: ");
  scanf("%d",&size);
  for(int i = 1; i <= size ; i++){
    newn = (PNode)malloc(sizeof(Node));
    newn->next = NULL;
    newn->prev = NULL;
    printf("Enter element %d: ", i);
    scanf("%d",&num);
    newn->data = num;
    if(*head==NULL){
      *head = newn;
      temp = *head;
    }else{
      while(temp->next != NULL){
        temp = temp->next;
      }
      newn->prev = temp;
      temp->next = newn;
      temp = temp->next;
    }
  }

}
int count(PNode head){
  int iCnt=0;
  if(head == NULL){
    return 0;
  }else{
    while(head != NULL){
      iCnt++;
      head = head->next;
    }
    return iCnt;
  }
}
void DisplayList(PNode head){
  if(head == NULL){
    printf("List is Empty!\n");
    return;
  }else{
    while(head != NULL){
      printf("%d --> ",head->data);
      head = head->next;
    }
    printf("NULL\n");
  }

}
void insertFirst(PPNode head,int no){
  PNode newn = (PNode)malloc(sizeof(Node));
  if(newn == NULL){
    return;
  }
  newn->data = no;
  newn->next = NULL;
  newn->prev = NULL;
  if(*head == NULL){
    *head = newn;
  }else{
    (*head)->prev = newn;
    newn->next = *head;
    *head = newn;
  }
}
void insertLast(PPNode head,int no){
  PNode temp = *head, newn = (PNode)malloc(sizeof(Node));
  if(newn == NULL){
    return;
  }
  newn->data = no;
  newn->next = NULL;
  newn->prev = NULL;
  if(*head == NULL){
    *head = newn;
  }else{
    while(temp->next != NULL){
      temp = temp->next;
    }
    temp->next = newn;
    newn->prev = temp;
  }
}
void insertAtPos(PPNode head,int no, int pos){
  int isiZe = count(*head);
  if((pos <= 0) || (pos > isiZe+1)){
    return;
  }
  if(pos == 1){
    insertFirst(head, no);
  }else if(pos == isiZe+1){
    insertLast(head,no);
  }else{
    PNode temp = *head, newn = (PNode)malloc(sizeof(Node));
    newn->data = no;
    newn->next = NULL;
    newn->prev = NULL;
    for(int i = 1; i < (pos-1); i++){
      temp = temp->next;
    }
    newn->next = temp->next;
    newn->next->prev = newn;
    newn->prev = temp;
    temp->next = newn;
  }
}
void deleteFirst(PPNode head){
  PNode temp = *head;
  if(*head == NULL){
    return;
  }else if((*head)->next == NULL){
    free(*head);
    *head = NULL;
  }else{
    *head = temp->next;
    free(temp);
    (*head)->prev = NULL;
  }
}
void deleteLast(PPNode head){
  PNode temp = *head;
  if(*head == NULL){
    return;
  }else if((*head)->next == NULL){
    free(*head);
    *head = NULL;
  }else{
    while(temp->next != NULL){
      temp = temp->next;
    }
    temp->prev->next = NULL;
    free(temp);
  }
}
void deleteAtPos(PPNode head,int pos){
  int iSize = count(*head);
  if((*head == NULL) || (pos <= 0) || (pos > iSize)){
    return;
  }
  if(pos == 1){
    deleteFirst(head);
  }else if(pos == iSize){
    deleteLast(head);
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
void reverseList(PPNode head){
  if(*head == NULL){
    return;
  }
  PNode temp = NULL, curr = *head;
  while(curr != NULL){
    temp = curr->prev;
    curr->prev = curr->next;
    curr->next = temp;
    curr = curr->prev;
  }
  if(temp != NULL){
    *head = temp->prev;
  }
}
int searchInLinkList(PNode head, int no){
  if(head == NULL){
    return 0;
  }
  int iSize = count(head), i = 0;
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
void sortLinkList(PPNode head){
  if(*head == NULL){
    return;
  }
  PNode ptr1 = NULL, ptr2 = NULL;
  int temp;
  for(ptr1 = *head; ptr1->next != NULL; ptr1 = ptr1->next){
    for(ptr2 = ptr1->next; ptr2 != NULL; ptr2 = ptr2->next){
      if(ptr1->data > ptr2->data){
        temp = ptr1->data;
        ptr1->data = ptr2->data;
        ptr2->data = temp;
      }
    }
  }
}
void deleteList(PPNode head){
  if(*head == NULL){
    return;
  }
  PNode temp = NULL;
  while(*head != NULL){
    temp = *head;
    *head = (*head)->next;
    free(temp);
  }
}
int main(){
  PNode first = NULL;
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
        createList(&first);
        DisplayList(first);
        break;
      case 2:
        printf("Enter the element: " );
        scanf("%d",&num);
        insertFirst(&first,num);
        DisplayList(first);
        break;
      case 3:
        printf("Enter the element: ");
        scanf("%d",&num);
        insertLast(&first,num);
        DisplayList(first);
        break;
      case 4:
        printf("Enter the element: ");
        scanf("%d",&num);
        printf("Enter the position: ");
        scanf("%d",&pos);
        insertAtPos(&first,num,pos);
        DisplayList(first);
        break;
      case 5:
        deleteFirst(&first);
        DisplayList(first);
        break;
      case 6:
        deleteLast(&first);
        DisplayList(first);
        break;
      case 7:
        printf("Enter the position: ");
        scanf("%d",&pos);
        deleteAtPos(&first,pos);
        DisplayList(first);
        break;
      case 8:
        iCnt = count(first);
        printf("Count is: %d\n",iCnt);
        break;
      case 9:
        reverseList(&first);
        DisplayList(first);
        break;
      case 10:
        printf("Enter the number to be searched: " );
        scanf("%d",&num);
        if(searchInLinkList(first,num)){
          printf("Number is found in linked list\n");
        }else{
          printf("Number Not found !!!\n");
        }
        break;
      case 11:
        sortLinkList(&first);
        DisplayList(first);
        break;
      case 12:
        deleteList(&first);
        DisplayList(first);
        break;
      default: 
        deleteList(&first);
        break;
    }
  }
  return 0;
}