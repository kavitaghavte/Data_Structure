#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>

int strLen(char* str){
  int iCnt = 0;
  while(*str != '\0'){
    iCnt++;
    str++;
  }
  return iCnt;
}
int precedance(char op){
  if(op == '^'){
    return 3;
  }
  if(op == '*' || op == '/'){
    return 2;
  }
  if(op == '+' || op == '-'){
    return 1;
  }
  return 0;
}
int isOperator(char token){
  return (token == '+' || token == '-' || token == '*' || token == '/' || token == '^');
}
int isRightAssociative(char ch){
  return (ch == '^');
}
char* infixToPrefix(char *infix){
  int top = -1, j = 0, lenght = strLen(infix);
  char* prefix = (char*)malloc((lenght+1)*sizeof(char));
  char* stack = (char*)malloc(lenght*sizeof(char));
  char c;
  for(int i = lenght-1; i >= 0; i--){
    c = infix[i];
    if(isalnum(c)){
      prefix[j++] = c;
    }else if(c == ')'){
      stack[++top] = c;
    }else if(c == '('){
      while(top != -1 && stack[top] != ')' ){
        prefix[j++] = stack[top--];
      }
      top--;
    }else if(isOperator(c)){
      while(top != -1 && isOperator(stack[top]) &&
      (precedance(stack[top]) > precedance(c) || (precedance(stack[top]) == precedance(c) && isRightAssociative(c)))){
        prefix[j++] = stack[top--];
      }
      stack[++top] = c;
    }
  }
  while(top != -1){
    prefix[j++] = stack[top--];
  }
  prefix[j] = '\0';
  free(stack);
  for(int i = 0; i < j/2; i++){
    char temp = prefix[i];
    prefix[i] = prefix[j-i-1];
    prefix[j-i-1] = temp;
  }
  return prefix;
}
int main(){
  char str[50] = {'\0'};
  char *prefix = NULL;
  printf("Enter the infix expresion: ");
  scanf("%[^\n]",str);

  prefix = infixToPrefix(str);
  printf("prefix expresion is: %s\n", prefix);
  free(prefix);
  return 0;
}