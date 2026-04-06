#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#define error -1
typedef struct QNode{
	int data;
	struct QNode *next;
}QNode;
typedef struct LinkedQueue{
	QNode *front;
	QNode *rear;
}LinkedQueue;
LinkedQueue* InitQueue(){
	LinkedQueue *queue=(LinkedQueue*)malloc(sizeof(LinkedQueue));
	if(!queue){
		printf("错误：未能创建链队列！");
		exit(error);
	}
	queue->front=(QNode*)malloc(sizeof(QNode));
	if(!queue->front){
		printf("错误：未能为队列分配存储空间！");
		free(queue);
		exit(error);
	}
	queue->rear=queue->front;
	queue->front->next=NULL;
	return queue;
}
void DestroyQueue(LinkedQueue *queue){
	if(!queue) return;
	QNode* p=queue->front,*temp;
	while(p!=NULL){
		temp=p;
		p=p->next;
		free(temp);
	}
	return;
}
void ClearQueue(LinkedQueue *queue){
	if(!queue) return;
	QNode *p=queue->front->next,*temp;
	if(p==NULL){
		return;
	}
	queue->rear=queue->front;
	while(p){
		temp=p;
		p=p->next;
		free(temp);
	}
	return;
}
bool QueueEmpty(LinkedQueue *queue){
	return queue->front==queue->rear&&queue->front->next==NULL;
}
int QueueLength(LinkedQueue *queue){
	if(!queue) return 0;
	QNode *p=queue->front;
	int count=0;
	while(p->next!=NULL){
		p=p->next;
		count++;
	}
	return count;
}
int GetHead(LinkedQueue *queue){
	if(QueueEmpty(queue)) return -1;
	return queue->front->next->data;
}
void EnQueue(LinkedQueue *queue,int data){
	if(!queue) return;
	QNode *new_node=(QNode*)malloc(sizeof(QNode));
	new_node->data=data;
	new_node->next=NULL;
	queue->rear->next=new_node;
	queue->rear=new_node;
	return;
}
void DeQueue(LinkedQueue *queue){
	if(!queue||QueueEmpty(queue)) return;
	QNode *p = queue->front->next; // 要删除的节点    
    if(p->next==NULL){
        // 只有一个元素的情况
        queue->front->next=NULL;
        queue->rear=queue->front;
    } else {
        // 有多个元素的情况
        queue->front->next=p->next;
    }   
    free(p);
	return;
}
void QueueTraverse(LinkedQueue *queue){
	if(!queue||QueueEmpty(queue)) return;
	QNode *p=queue->front->next;
	while(p!=NULL){
		printf("%d",p->data);
		if(p!=NULL) printf(" ");
		p=p->next;
	}
	printf("\n");
	return;
}
int main(){
	printf("-----这是链队列的测试用程序-----\n");
	LinkedQueue *queue=InitQueue();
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
}

