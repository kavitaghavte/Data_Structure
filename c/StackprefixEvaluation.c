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
int strLen(char* str){
  int iCnt = 0;
  while(*str != '\0'){
    iCnt++;
    str++;
  }
  return iCnt;
}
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
int evaluatePrefix(char *prefix){
  int len = strLen(prefix);
  stack s;
  initStack(&s);
  for(int i = len-1; i >= 0; i--){
    if(isdigit(prefix[i])){
      int num = 0;
      int place = 1;
      while(i >= 0 && isdigit(prefix[i])) {
          num = (prefix[i] - '0') * place + num;
          place *= 10;
          i--;
      }
      i++;
      push(&s,num);
    }else if(isOperator(prefix[i])){
      int op1 = pop(&s);
      int op2 = pop(&s);
      int result = 0;
      switch(prefix[i]){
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
  char prefix[100];
  printf("Enter prefix expresion: ");
  gets(prefix);
  int result = evaluatePrefix(prefix);
  printf("Result is %d", result);
  return 0;
}