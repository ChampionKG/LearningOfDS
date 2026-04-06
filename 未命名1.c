#include<stdio.h>
#include<stdbool.h>
#include<stdlib.h>
#include<time.h>
#define ROWS 10
#define COLS 10
#define STACK_INIT_SIZE 100
#define STACK_INCREMENT 10
#define error -1
typedef struct SqStack{
	int *base;
	int *top;
	int stacksize;
}SqStack;
SqStack *InitStack(){
	SqStack *stack=(SqStack*)malloc(sizeof(SqStack));
	stack->base=(int*)malloc(STACK_INIT_SIZE * sizeof(int));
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
		int *new_base=(int*)realloc(stack->base,(stack->stacksize+STACK_INCREMENT) * sizeof(int));
		stack->base=new_base;
		stack->stacksize+=STACK_INCREMENT;
	}
	*(stack->top++)=data;
	return;
}
int StackLength(SqStack *stack){
	return stack->top-stack->base;
}
int GetTop(SqStack *stack){
	if(StackEmpty(stack)) return -1;
	return *(stack->top-1);
}
int Pop(SqStack *stack){
	if(StackEmpty(stack)) return -1;
	return *(--stack->top);
}
void StackTraverse(SqStack *stack){
	if(StackEmpty(stack)) return;
	int length=StackLength(stack);
	for(int i=0;i<length;i++){
		int x=stack->base[i]/COLS;
		int y=stack->base[i]%COLS;
		printf("(%d,%d) ",x,y);
	}
	return;
}

int maze[ROWS][COLS];
void InitMaze(){
	srand(time(NULL));
	for(int i=0;i<COLS;i++){
		maze[0][i]=0;
	}
	for(int i=1;i<ROWS;i++){
		maze[i][0]=0;
	}
	for(int i=1;i<ROWS;i++){
		maze[i][COLS-1]=0;
	}
	for(int i=1;i<COLS-1;i++){
		maze[ROWS-1][i]=0;
	}
	for(int i=1;i<ROWS-1;i++){
		for(int j=1;j<COLS-1;j++){
			maze[i][j]=rand()%2;
		}
	}
	maze[1][1]=1;
	maze[8][8]=1;
}
int maze_example[ROWS][COLS]={
    {0,0,0,0,0,0,0,0,0,0},
    {0,1,1,0,1,1,1,0,1,0},
    {0,1,1,0,1,1,1,0,1,0},
    {0,1,1,1,1,0,0,1,1,0},
    {0,1,0,0,0,1,1,1,1,0},
    {0,1,1,1,0,1,1,1,1,0},
    {0,1,0,1,1,1,0,1,1,0},
    {0,1,0,0,0,1,0,0,1,0},
    {0,0,1,1,1,1,1,1,1,0},
    {0,0,0,0,0,0,0,0,0,0}
};
int dx[4]={1,0,-1,0};
int dy[4]={0,1,0,-1};
void MazePath(SqStack *stack,int startX,int startY,int endX,int endY){
	maze[startX][startY]=2;
	Push(stack,startX*COLS+startY);
	while(!StackEmpty(stack)){
		int topVal=GetTop(stack);
		int x=topVal/COLS;
		int y=topVal%COLS;
		if(x==endX&&y==endY){
			printf("找到路径：");
			StackTraverse(stack);
			return;
		}
		bool isFound=false;
		for(int i=0;i<4;i++){
			int nx=x+dx[i];
			int ny=y+dy[i];
			if(nx>0 &&nx<ROWS&&ny>0&&ny<COLS&&maze[nx][ny]==1){
                maze[nx][ny]=2;  // 标记为已访问
                Push(stack,nx*COLS + ny);
                isFound=true;
                break;
            }
		}
		if(!isFound){
			Pop(stack);
		}
	}
	printf("未找到有效路径！\n");
}
void DestroyStack(SqStack *stack){
    if(!stack) return;
    if(stack->base){
        free(stack->base);
        stack->base=NULL;
    }
    free(stack);
    stack=NULL;
    return;
}
int main(){
	SqStack *stack=InitStack();
	InitMaze();
	for(int i=0;i<ROWS;i++){
		for(int j=0;j<COLS;j++){
			printf("%d",maze[i][j]);
			if(j<COLS) printf(" ");
		}
		printf("\n");
	}
	MazePath(stack,1,1,8,8);
	DestroyStack(stack);
	return 0;
}

