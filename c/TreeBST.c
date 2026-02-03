#include<stdio.h>
#include<stdlib.h>
typedef struct node{
  struct node* lChild;
  int data;
  struct node* rChild;
}Node, *PNode, **PPNode;

void createBST(PPNode root){
  PNode newn = NULL;
  int iSize = 0, no = 0;
  printf("How Many Nodes: ");
  scanf("%d",&iSize);
  for(int i = 0; i < iSize; i++){
    newn = (PNode)malloc(sizeof(Node));
    printf("Enter the Data: ");
    scanf("%d",&no);
    newn->lChild = NULL;
    newn->data = no;
    newn->rChild = NULL;
    if(*root == NULL){
      *root = newn;
    }else{
      PNode temp = *root;
      while(1){
        if(no < temp->data){
          if(temp->lChild == NULL){
            temp->lChild = newn;
            break;
          }else{
            temp = temp->lChild;
          }
        }else if(no > temp->data){
          if(temp->rChild == NULL){
            temp->rChild = newn;
            break;
          }else{
            temp = temp->rChild;
          }
        }else if(no == temp->data){
          free(newn);
          break;
        }
      }
    }
  }
}
void insertNode(PPNode root,int num){
  PNode temp = *root;
  PNode newn = (PNode)malloc(sizeof(Node));
  newn->lChild = NULL;
  newn->data = num;
  newn->rChild = NULL;
  if(*root == NULL){
    *root = newn;
  }else{
    while(1){
      if(num < temp->data){
        if(temp->lChild == NULL){
          temp->lChild = newn;
          break;
        }else{
          temp = temp->lChild;
        }
      }else if(num > temp->data){
        if(temp->rChild == NULL){
          temp->rChild = newn;
          break;
        }else{
          temp = temp->rChild;
        }
      }else if(num == temp->data){
        free(newn);
        break;
      }
    }
  }
}
int deleteNode(PPNode root, int num){
  PNode parentNode = NULL;
  PNode currentNode = *root;
  while(currentNode != NULL && currentNode->data != num){
    parentNode = currentNode;
    if(num < currentNode->data){
      currentNode = currentNode->lChild;
    }else{
      currentNode = currentNode->rChild;
    }
  }
  if(currentNode == NULL){
    printf("Data Not found");
    return 0;
  }
  if(currentNode->lChild == NULL || currentNode->rChild == NULL){ //node has atmost 1 child
    PNode child = NULL;
    if(currentNode->lChild != NULL){
      child = currentNode->lChild;
    }else{
      child = currentNode->rChild;
    }
    if(parentNode == NULL){
      free(currentNode);
      return 1;
    }
    if(parentNode->lChild == currentNode){
      parentNode->lChild = child;
    }else{
      parentNode->rChild = child;
    }
    free(currentNode);
  }else{ //node has 2 child
    PNode succParent = currentNode;
    PNode succ = currentNode->rChild;
    while(succ->lChild != NULL){ // find inorder successor
      succParent = succ;
      succ = succ->lChild;
    }
    currentNode->data = succ->data;
    if(succParent->lChild == succ){
      succParent->lChild = succ->rChild;
    }else{
      succParent->rChild = succ->rChild;
    }
    free(succ);
  }
  return 1;
}
void preorderDisplay(PNode root){
  if(root != NULL){
    printf("%d",root->data);
    preorderDisplay(root->lChild);
    preorderDisplay(root->rChild);
  }
}
void inorderDisplay(PNode root){
  if(root != NULL){
    inorderDisplay(root->lChild);
    printf("%d\t",root->data);
    inorderDisplay(root->rChild);
  }
}
void postorderDisplay(PNode root){
  if(root != NULL){
    postorderDisplay(root->lChild);
    postorderDisplay(root->rChild);
    printf("%d\t",root->data);
  }
}
int searchInTree(PNode root, int key){
  if(root == NULL){
    return 0;
  }
  while(root != NULL && root->data != key){
    if(key < root->data){
      root = root->lChild;
    }else{
      root = root->rChild;
    }
  }
  if(root == NULL){
    return 0;
  }else{
    return 1;
  }
}
int count(PNode root){
  static int iCnt = 0;
  if(root != NULL){
    iCnt++;
    count(root->lChild);
    count(root->rChild);
  }
  return iCnt;
}
int countLeafNode(PNode root){
  static int iCount = 0;
  if(root != NULL){
    if(root->lChild == NULL && root->rChild == NULL){
      iCount++;
    }
    countLeafNode(root->lChild);
    countLeafNode(root->rChild);
  }
  return iCount;
}
int main(){
  int num = 0,choice = 0;
  PNode head = NULL;
  printf("1.Create Tree\n2.Insert Node\n3.Delete Node\n4.Preorder Display\n5.Inorder Display\n");
  printf("6.Postorder Display\n7.Search\n8 Count nodes\n9.countLeaf Nodes");
  while(1){
    printf("\nEnter your choice: ");
    scanf("%d",&choice);
    if((choice > 9) || (choice <= 0)){
      break;
    }
    switch(choice){
      case 1:
        createBST(&head);
        break;
      case 2:
        printf("Enter the Number: ");
        scanf("%d",&num);
        insertNode(&head,num);
        break;
      case 3:
        printf("Enter the Number to be deleted: ");
        scanf("%d",&num);
        if(deleteNode(&head,num)){
          printf("Node is deleted Succefully\n");
        }
        break;
      case 4:
        preorderDisplay(head);
        break;
      case 5:
        inorderDisplay(head);
        break;
      case 6:
        postorderDisplay(head);
        break;
      case 7:
        printf("Enter the Number To search: ");
        scanf("%d",&num);
        if(searchInTree(head, num)){
          printf("Data is found in Tree");
        }else{
          printf("Data is not found in Tree");
        }
        break;
      case 8:
        num = count(head);
        printf("Total Count of node in tree is: %d", num);
        break;
      case 9:
        num = countLeafNode(head);
        printf("Total Count of leaf node in tree is: %d", num);
        break;
      default: 
        break;
    }
  }
  return 0;
}