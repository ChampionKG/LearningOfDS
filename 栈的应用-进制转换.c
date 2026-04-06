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
	SqStack *stack=(SqStack*)malloc(sizeof(SqStack));
	if(!stack){
		printf("错误：未能创建栈结构体！");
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
bool StackFull(SqStack *stack){
	return stack->top-stack->base==stack->stacksize;
}
bool StackEmpty(SqStack *stack){
	return stack->top==stack->base;
}
void Push(SqStack *stack,int data){
	if(StackFull(stack)){
		int *new_base=(int*)realloc(stack->base,(STACK_INIT_SIZE + STACK_INCREMENT) * sizeof(int));
		if(!new_base){
			printf("错误：栈扩容失败！");
			return;
		}
		stack->base=new_base;
		stack->stacksize+=STACK_INCREMENT;
	}
	*(stack->top++)=data;
	return;
}
int Pop(SqStack *stack){
	if(StackEmpty(stack)) return -1;
	return *(--stack->top);
}
void Conversion(SqStack *stack,int data,int scale){
	if(scale==2||scale==8||scale==10){
		int n=data;
		while(n){
			Push(stack,n%scale);
			n=n/scale;
		}
		while(!StackEmpty(stack)){
			printf("%d",Pop(stack));
		}
		return;
	}
	else if(scale==16){
		int m=data;
		while(m){
			Push(stack,m%scale);
			m=m/scale;
		}
		while(!StackEmpty(stack)){
			int result=Pop(stack);
			if(result<10) printf("%d",result);
			else printf("%c",result-10+'A');
		}
		return;
	}
	return;
}
int main(){
	printf("-----这是数值进制转换的测试用程序-----\n");
	printf("请输入一个正整数：");
	int data; 
	scanf("%d",&data);
	if(data<0){
		printf("错误：输入的只能是正整数！");
		return 0;
	} 
	printf("请输入你要转换的进制：");
	int scale;
	scanf("%d",&scale);
	if(scale!=2&&scale!=8&&scale!=10&&scale!=16){
		printf("错误：进制数只能是2,8,10,16！");
		return 0;
	}
	SqStack *stack=InitStack();
	printf("最终结果：");
	Conversion(stack,data,scale);
	return 0;
}

