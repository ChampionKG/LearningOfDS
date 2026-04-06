#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#define error -1
#define STACK_INIT_SIZE 100
#define STACK_INCREMENT 10
typedef struct SqStack{
	char *base;
	char *top;
	int stacksize;
}SqStack;
SqStack* InitStack(){
	SqStack *stack=(SqStack*)malloc(sizeof(SqStack));
	if(!stack){
		printf("错误：未能创建栈！");
		exit(error);
	}
	stack->base=(char*)malloc(STACK_INIT_SIZE * sizeof(char));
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
	if(!stack||!stack->base) return;
	stack->top=stack->base;
	return;
}
int StackLength(SqStack* stack){
	if(!stack) return 0;
	return stack->top-stack->base;
}
bool StackFull(SqStack *stack){
	return stack->top-stack->base==stack->stacksize;
}
bool StackEmpty(SqStack *stack){
	return stack->top==stack->base;
}
void Push(SqStack *stack,char c){
	if(StackFull(stack)){
		char *new_base=(char*)realloc(stack->base,(STACK_INIT_SIZE + STACK_INCREMENT) * sizeof(char));
		if(!new_base){
			printf("操你妈的分配存储空间失败了啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊啊！");
			return;
		}
		stack->base=new_base;
		stack->stacksize+=STACK_INCREMENT;
	}
	*(stack->top++)=c;
	return;
}
char Pop(SqStack *stack){
	if(StackEmpty(stack)) return '\0';
	return *(--stack->top);
}
void StackTraverse(SqStack *stack){
	if(StackEmpty(stack)){
		return;
	}
	int length=StackLength(stack);
	for(int i=0;i<length;i++){
		printf("%c",stack->base[i]);
	}
	return;
}
void DestroyStack(SqStack *stack){
	if(!stack) return;
	if(!stack->base){
		free(stack);
		stack=NULL;
		return;
	}
	free(stack->base);
	stack->base=NULL;
	free(stack);
	stack=NULL;
	return;
}
int main(){
	printf("-----这是行编辑程序的测试用程序-----\n");
	SqStack *stack=InitStack();
	printf("接下来请输入字符,'#'代表删去前一个字符,'@'代表删除所有字符,回车代表输入结束：\n");
	char c;
	c=getchar();
	while(c!='\n'){
		switch(c){
			case '#':{
				char dick=Pop(stack);
				break;
			}
			case '@':{
				ClearStack(stack);
				break;
			}
			default:{
				Push(stack,c);
				break;
			}
		}
		c=getchar();
	} 
	StackTraverse(stack);
	DestroyStack(stack);
	return 0;
}

