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
SqStack *InitStack(){
	SqStack *stack=(SqStack*)malloc(sizeof(SqStack));
	if(!stack){
		printf("错误：未能创建栈结构体！");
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
bool StackEmpty(SqStack *stack){
	return stack->top==stack->base;
}
bool StackFull(SqStack *stack){
	return stack->top-stack->base==stack->stacksize;
}
void Push(SqStack *stack,char op){
	if(StackFull(stack)){
		char *new_base=(char*)realloc(stack->base,(STACK_INIT_SIZE + STACK_INCREMENT) * sizeof(char));
		if(!new_base){
			printf("错误：未能增加栈的存储空间！");
			return;
		}
		stack->base=new_base;
		stack->stacksize+=STACK_INCREMENT;
	}
	*(stack->top++)=op;
	return;
}
char Pop(SqStack *stack){
	if(StackEmpty(stack)) return '\0';
	return *(--stack->top);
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
	printf("-----这是括号匹配检验的测试用程序-----\n");
	SqStack *stack=InitStack();
	printf("请输入一串括号,支持'()'和'[]',输入回车结束：");
	char op;
	bool Invalid=false;
	while(1){
		scanf("%c",&op);
		if(op=='\n') break;
		if(op=='('||op=='[') Push(stack,op);
		if(op==')'||op==']'){
			char c=Pop(stack);
			 if(op==')'&&c!='('){
			 	Invalid=true;
			 	break;
			 }
			 else if(op==']'&&c!='['){
			 	Invalid=true;
			 	break;
			 }
		}
	}
	if(!StackEmpty(stack)||Invalid){
		printf("此输入非法！");
	}
	else printf("此输入合法！");
	DestroyStack(stack);
	return 0;
}

