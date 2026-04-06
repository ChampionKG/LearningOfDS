#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#define error -1
#define STACK_INIT_SIZE 100
#define STACK_INCREMENT 10
typedef struct SqStack{
	int *base;
	int *top;
	int stacksize;
}SqStack;
SqStack* InitStack(){
	SqStack* stack=(SqStack*)malloc(sizeof(SqStack));
	if(!stack){
		printf("错误：未能创建栈！");
		exit(error);
	}
	stack->base=(int*)malloc(STACK_INIT_SIZE * sizeof(int));
	if(!stack->base){
		printf("错误：未能为栈分配存储空间！");
		free(stack);
		exit(error);
	}
	stack->top=stack->base;
	stack->stacksize=STACK_INIT_SIZE;
	return stack;
}
void ClearStack(SqStack *stack){
	if(stack==NULL) return;
	stack->top=stack->base;
	return;
}
int StackLength(SqStack* stack){
	if(!stack) return 0;
	return stack->top-stack->base;
}
bool StackEmpty(SqStack* stack){
	return stack->top==stack->base;
}
bool StackFull(SqStack *stack){
	return stack->top-stack->base==stack->stacksize;
}
int GetTop(SqStack* Stack){
	if(StackEmpty(Stack)) return -1;
	return *(Stack->top-1);
}
void Push(SqStack* stack,int data){
	if(StackFull(stack)){
		int *new_base=(int*)realloc(stack->base,(stack->stacksize + STACK_INCREMENT) * sizeof(int));
		if(!new_base) {
			printf("错误：未能为栈分配新的基址！");
			return;
		}
		stack->base=new_base;
		stack->stacksize+=STACK_INCREMENT;
	}
	*(stack->top++)=data;
	return;
}
int Pop(SqStack* stack){
	if(StackEmpty(stack)) return error;
	return *(--stack->top);
}
void StackTraverse(SqStack *stack){
	if(StackEmpty(stack)){
		return;
	}
	int length=StackLength(stack);
	for(int i=0;i<length;i++){
		printf("%d",stack->base[i]);
		if(i!=length-1){
			printf(" ");
		}
	}
	return;
}
void DestroyStack(SqStack *stack){
	 if(!stack) return;
	 if(!stack->base){
	 	free(stack);
	 	return;
	 }
	 free(stack->base);
	 stack->base=NULL;
	 free(stack);
	 stack=NULL;
	 return;
}
int main(){
	printf("-----这是顺序栈的测试用程序-----\n");
	SqStack *stack=InitStack();
	printf("请输入你要输入的元素个数：");
	int n;
	scanf("%d",&n);
	printf("请输入你要入栈的%d个元素:",n);
	int elem;
	for(int i=0;i<n;i++){
		scanf("%d",&elem);
		Push(stack,elem);
	}
	printf("目前栈的元素从栈底到栈顶依次为：");
	StackTraverse(stack);
	printf("\n");
	printf("将所有元素出栈：");
	while(!StackEmpty(stack)){
		printf("%d",Pop(stack));
		if(!StackEmpty(stack)) printf(" ");
	}
	return 0;
}

