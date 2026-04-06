#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#define error -1
typedef struct LinkedStack{
	struct LinkedStack *next;
	int data;
}LinkedStack;
LinkedStack* InitStack(){
	LinkedStack *stack=(LinkedStack*)malloc(sizeof(LinkedStack));
	if(!stack){
		printf("错误：栈结构体创建失败！");
		exit(error);
	}
	stack->next=NULL;
	return stack;
}
void Push(LinkedStack *stack,int data){
	LinkedStack *new_node=(LinkedStack*)malloc(sizeof(LinkedStack));
	if(!new_node){
		printf("错误：未能创建新的节点！");
		return;
	}
	LinkedStack *p=stack;
	while(p->next!=NULL){
		p=p->next;
	}
	new_node->data=data;
	new_node->next=NULL;
	p->next=new_node;
	return;
}
bool StackEmpty(LinkedStack *stack){
	return stack->next==NULL;
}
int Pop(LinkedStack *stack){
	if(StackEmpty(stack)) return error;
	LinkedStack *p=stack,*temp;
	while(p->next->next!=NULL){
		p=p->next;
	}	
	int result=p->next->data;
	temp=p->next;
	free(temp);
	p->next=NULL;
	return result;
}
int StackLength(LinkedStack *stack){
	LinkedStack *p=stack;
	int count=0;
	while(p!=NULL){
		p=p->next;
		count++;
		}
	return count;
	}

void StackTraverse(LinkedStack *stack){
	if(StackEmpty(stack)) return;
	LinkedStack *p=stack->next;
	while(p!=NULL){
		printf("%d",p->data);
		if(p->next!=NULL){
			printf(" ");
		}
		p=p->next;
	}
	return;
}
void DestroyStack(LinkedStack *stack){
	if(StackEmpty(stack)) return;
	LinkedStack *p=stack,*temp;
	while(p!=NULL){
		temp=p;
		p=p->next;
		free(temp);
	}
	return;
}
int main(){
	printf("-----这是链式栈的测试用程序-----\n");
	LinkedStack *stack=InitStack();
	printf("输入你要输入的元素个数：");
	int n;
	scanf("%d",&n);
	printf("输入你要输入的%d个数据：",n);
	int elem;
	for(int i=0;i<n;i++){
		scanf("%d",&elem);
		Push(stack,elem);
	}
	printf("目前的栈中所有元素为:");
	StackTraverse(stack);
	printf("\n");
	printf("目前栈顶出栈元素:%d",Pop(stack));
	printf("目前的栈中所有元素为:");
	StackTraverse(stack);
	printf("\n");
	DestroyStack(stack);
	return 0;
}

