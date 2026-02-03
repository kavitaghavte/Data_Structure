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
int isRightAssociative(char ch){
  return (ch == '^');
}
char* infixToPstfix(char *infix){
  int top = -1, j = 0, lenght = strLen(infix);
  char* postfix = (char*)malloc((lenght+1)*sizeof(char));
  char* stack = (char*)malloc(lenght*sizeof(char));
  char c;
  for(int i = 0; i < lenght; i++){
    c = infix[i];
    if(isalnum(c)){
      postfix[j++] = c;
    }else if(c == '('){
      stack[++top] = c;
    }else if(c == ')'){
      while((top != -1)&&(stack[top] != '(')){
        postfix[j++] = stack[top--];
      }
      top--;
    }else{
      while((top != -1) && (stack[top] != '(') && 
      (precedance(stack[top]) > precedance(c) || (precedance(stack[top]) == precedance(c)) && !(isRightAssociative(c)))){
        postfix[j++] = stack[top--];
      }
      stack[++top] = c;
    }
  }
  while(top != -1){
    postfix[j++] = stack[top--];
  }
  postfix[j] = '\0';
  free(stack);
  return postfix;
}
int main(){
  char str[50] = {'\0'};
  char *postfix = NULL;
  printf("Enter the infix expresion: ");
  scanf("%[^'\n']s",str);

  postfix = infixToPstfix(str);
  printf("Postfix expresion is: %s\n", postfix);
  free(postfix);
  return 0;
}