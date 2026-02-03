#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<limits.h>
#include<math.h>
#define MaxLength 100

typedef struct{
  int top;
  int arr[MaxLength];
}stack;

void initStack(stack *s){
  s->top = -1;
}
void push(stack *s, int no){
  if(s->top == (MaxLength-1)){
    return;
  }
  s->arr[++s->top] = no;
}
int pop(stack *s){
  if(s->top == -1){
    return INT_MIN;
  }
  return (s->arr[s->top--]);
}
int isOperator(char token){
  return (token == '+' || token == '-' || token == '*' || token == '/' || token == '^');
}
int evalustePostfix(char *postfix){
  stack s;
  initStack(&s);
  for(int i = 0; postfix[i]!='\0'; i++){
    if(isdigit(postfix[i])){
      push(&s,postfix[i] - '0');
    }else if(isOperator(postfix[i])){
      int op2 = pop(&s);
      int op1 = pop(&s);
      int result = 0;
      switch(postfix[i]){
        case '+':
          result = op1+op2;
          break;
        case '-':
          result = op1-op2;
          break;
        case '*':
          result = op1*op2;
          break;
        case '/':
          result = op1/op2;
          break;
        case '^':
          result = pow(op1,op2);
          break;
      }
      push(&s,result);
    }
  }
  return pop(&s);
}
int main(){
  char postfix[100];
  printf("Enter postfix expresion: ");
  gets(postfix);
  int result = evalustePostfix(postfix);
  printf("Result is %d", result);
  return 0;
}