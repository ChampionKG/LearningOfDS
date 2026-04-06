#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#define MAXSIZE 101
#define error -1
typedef struct SqQueue{
	int *base;
	int front;
	int rear;
}SqQueue;
SqQueue* InitQueue(){
	SqQueue *queue=(SqQueue*)malloc(sizeof(SqQueue));
	if(!queue){
		printf("错误：未能创建循环队列！");
		exit(error);
	}
	queue->base=(int*)malloc(MAXSIZE * sizeof(int));
	if(!queue->base){
		printf("错误：未能为循环队列分配存储空间！");
		free(queue);
		exit(error);
	}
	queue->front=queue->rear=0;
	return queue;
}
void DestroyQueue(SqQueue *queue){
	if(!queue) return;
	free(queue->base);
	queue->base=NULL;
	free(queue);
	queue=NULL;
}
void ClearQueue(SqQueue *queue){
	if(!queue) return;
	queue->front=queue->rear=0;
	return;
}
bool QueueEmpty(SqQueue *queue){
	return queue->front==queue->rear;
}
bool QueueFull(SqQueue *queue){
	return (queue->rear+1)%MAXSIZE==queue->front;
}
int GetHead(SqQueue *queue){
	return queue->base[queue->front];
}
int QueueLength(SqQueue *queue){
	return (queue->rear-queue->front+MAXSIZE)%MAXSIZE;
}
void EnQueue(SqQueue *queue,int data){
	if(QueueFull(queue)){
		printf("错误：队列已满！");
		return;
	}
	queue->base[queue->rear]=data;
	queue->rear=(queue->rear+1)%MAXSIZE;
	return; 
}
void DeQueue(SqQueue *queue){
	if(QueueEmpty(queue)){
		printf("错误：队列为空！");
		return;
	}
	queue->front=(queue->front+1)%MAXSIZE;
	return;
}
void QueueTraverse(SqQueue *queue){
	if(QueueEmpty(queue)){
		return;
	}
	int i=queue->front;
	while(i!=queue->rear){
		printf("%d",queue->base[i]);
		if(i!=queue->rear){
			printf(" ");
		}
		i++;
	}
	printf("\n");
	return;
}
int main(){
	printf("-----这是顺序循环队列队列的测试用程序-----\n");
	SqQueue *queue=InitQueue();
	printf("请输入你要输入的元素个数：");
	int n;
	scanf("%d",&n);
	printf("请依次输入你要输入的%d个int型数据：",n);
	int elem;
	for(int i=0;i<n;i++){
		scanf("%d",&elem);
		EnQueue(queue,elem);
	}
	printf("目前队列中元素为：");
	QueueTraverse(queue);
	printf("队列长度:%d\n",QueueLength(queue));
	printf("队头元素为：%d\n",GetHead(queue));
	printf("删除第一个元素之后的队列情况：");
	DeQueue(queue);
	QueueTraverse(queue);
	DestroyQueue(queue);
	return 0;
	return 0;
}

