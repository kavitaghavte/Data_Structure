#include<stdio.h>
#include<stdlib.h>
#define maxsize 20

typedef struct stackstatic
{
    int data;
    struct stackstatic* next;
}stack, *Pstack, **PPStack;
 
void initStack(PPStack head){
  *head = NULL;
} 
void push(PPStack head, int no){
  Pstack newn = (Pstack)malloc(sizeof(stack));
  newn->data = no;
  newn->next=NULL;
  if(*head == NULL){
    *head = newn;
  }else{
    newn->next = *head;
    *head = newn;
  }
}
int pop(PPStack head){
  if(*head == NULL){
    return 0;
  }else{
    int iRet = 0;
    Pstack temp = *head;
    iRet = (*head)->data;
    *head = (*head)->next;
    free(temp);
    return iRet;
  }
}
int peep(PPStack head){
  if(*head == NULL){
    return 0;
  }else{
    return ((*head)->data);
  }
}
int isEmpty(Pstack head){
  if(head == NULL){
    return 1;
  }else{
    return 0;
  }
}
void displayStack(Pstack head){
  if(head == NULL){
    return;
  }else{
    while(head != NULL){
      printf("%d\t",head->data);
      head = head->next;
    }
    printf("\n");
  }
}
int main(){
  int num = 0,choice;
  Pstack head;
  initStack(&head);
  printf("1.Push\n2.pop\n3.peep\n4.Display Stack\n");
  while(1){
    printf("\nEnter your choice: ");
    scanf("%d",&choice);
    if((choice > 4) || (choice <= 0)){
      break;
    }
    switch(choice){
      case 1:
        printf("Enter the Number: ");
        scanf("%d",&num);
        push(&head,num);
        break;
      case 2:
        if(isEmpty(head)){
          printf("Stack Underflow\n");
        }else{
          printf("The poped element is: %d\n",pop(&head));
        }
        break;
      case 3:
        if(isEmpty(head)){
          printf("Stack Underflow\n");
        }else{
          printf("The Top element is: %d\n",peep(&head));
        }
        break;
      case 4:
        displayStack(head);
        break;
      default: 
        break;
    }
  }
}