#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#define error -1
#define STACK_INIT_SIZE 100
#define STACK_INCREMENT 10
#define ROWS 10  // 迷宫行数
#define COLS 10  // 迷宫列数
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
//输出坐标形式
void StackTraverse(SqStack *stack){
    if(StackEmpty(stack)){
        return;
    }
    int length=StackLength(stack);
    for(int i=0;i<length;i++){
        int val=stack->base[i];
        int x=val/COLS;
        int y=val%COLS;
        printf("(%d,%d) ",x,y);
    }
    return;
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
// 迷宫数组
int maze[ROWS][COLS]={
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

// 方向数组：右、下、左、上
int dx[4]={0,1,0,-1};
int dy[4]={1,0,-1,0};

// 迷宫求解函数
void MazePath(SqStack *stack,int startX,int startY,int endX,int endY){
    // 标记起点为已访问
    maze[startX][startY]=2;
    // 压入起点坐标（编码）
    Push(stack,startX*COLS + startY);//行优先，x*COLS表示第x行之前总共多少个，+y表示在第x行里从左数y个 
    while(!StackEmpty(stack)){
        int topVal=GetTop(stack);
        int x=topVal/COLS;
        int y=topVal%COLS;
        // 到达出口，输出路径
        if(x==endX && y==endY){
            printf("找到路径：\n");
            StackTraverse(stack);
            printf("\n");
            return;
        }
        // 寻找下一个可走的方向
        int found=0;
        for(int i=0;i<4;i++){
            int nx=x+dx[i];
            int ny=y+dy[i];
            // 检查边界和是否为未走通路
            if(nx>=0 && nx<ROWS && ny>=0 && ny<COLS && maze[nx][ny]==1){
                maze[nx][ny]=2;  // 标记为已访问
                Push(stack,nx*COLS + ny);
                found=1;
                break;
            }
        }
        // 无有效方向，回溯
        if(!found){
            Pop(stack);
        }
    }
    printf("未找到有效路径！\n");
}

// 主函数
int main(){
    SqStack *stack=InitStack();
    // 入口(1,1)，出口(8,8)
    MazePath(stack,1,1,8,8);
    DestroyStack(stack);
    return 0;
}
