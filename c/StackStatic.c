#include <stdio.h>
#define maxsize 20

typedef struct stackstatic
{
    int data[maxsize];
    int top;
}stack;
 
void initStack(stack *s){
  s->top = -1;
} 
void push(stack *s, int no){
  s->data[++(s->top)] = no;
}
int pop(stack *s){
  return (s->data[s->top--]);
}
int peep(stack *s){
  return (s->data[s->top]);
}
int isEmpty(stack *s){
  if(s->top == -1){
    return 1;
  }else{
    return 0;
  }
}
int isFull(stack *s){
  if(s->top == maxsize-1){
    return 1;
  }else{
    return 0;
  }
}
void displayStack(stack *s){
  for(int i = s->top; i >=0 ; i--){
    printf("%d\t",s->data[i]);
  }
  printf("\n");
}
int main(){
  int num = 0,choice = 0;
  stack s;
  initStack(&s);
  printf("1.Push\n2.pop\n3.peep\n4.Display Stack\n");
  while(1){
    printf("\nEnter your choice: ");
    scanf("%d",&choice);
    if((choice > 4) || (choice <= 0)){
      break;
    }
    switch(choice){
      case 1:
        if(isFull(&s)){
          printf("Stack overflow\n");
        }else{
          printf("Enter the Number: ");
          scanf("%d",&num);
          push(&s,num);
        }
        break;
      case 2:
        if(isEmpty(&s)){
          printf("Stack Underflow\n");
        }else{
          printf("The poped element is: %d\n",pop(&s));
        }
        break;
      case 3:
        if(isEmpty(&s)){
          printf("Stack Underflow\n");
        }else{
          printf("The peeped element is: %d\n",peep(&s));
        }
        break;
      case 4: 
        displayStack(&s);
        break;
      default: 
        break;
    }
  }
  return 0;
}