#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<time.h>
typedef struct{
	int OccurTime;//事件发生时刻
	int NType;//事件性质，0为到达，1到4分别为从对应编号窗口离开 
}Event;//事件结构体 
typedef struct LinkedList{
	struct LinkedList *next;
	Event event;
}EventList;//事件有序链表 
typedef struct{
	int ArrivalTime;//客户到达时间 
	int Duration;//客户办理业务所需时间 
}Customer;
typedef struct QNode{
	Customer data;
	struct QNode *next;
}QNode;
typedef struct LinkedQueue{
	QNode *front;
	QNode *rear;
}LinkedQueue;//客户队列 
/*程序中主要用到的全局变量*/
EventList *list;//事件表 
Event event;//事件 
LinkedQueue *queue[5];//实际是五个，但是把第一个设置为null
Customer customer;//客户记录 
int TotalTime,CustomerNumber;//一天中客户逗留的总时间以及客户数量
/*比较两者的发生时刻 */
int cmp(Event a,Event b){
	if(a.OccurTime<b.OccurTime) return -1;
	else if(a.OccurTime==b.OccurTime) return 0;
	else return 1;
}
EventList* InitList(){//初始化事件表 
	EventList *head=(EventList*)malloc(sizeof(EventList));
	head->next=NULL;
	return head;
}
void ListAppend(EventList *list,Event event){//插入新事件 
	EventList *p=list;
	while(p->next!=NULL){
		p=p->next;
	}
	EventList *new_event=(EventList*)malloc(sizeof(EventList));
	new_event->event=event;
	new_event->next=NULL;
	p->next=new_event;
	return;
}
void OrderInsert(EventList *list, Event newEvent) {
    EventList *p=list; 
    // 找到插入位置（按OccurTime升序）
    while (p->next!=NULL&&cmp(newEvent, p->next->event)>0) {
        p=p->next;
    }   
    EventList *newNode=(EventList*)malloc(sizeof(EventList));
    newNode->event=newEvent;
    newNode->next=p->next;
    p->next=newNode;
}
void ListDelete(EventList *list){
	if (list->next==NULL) return;
    EventList *temp=list->next;
    event = temp->event;  // 保存事件到全局变量
    list->next=list->next->next;
    free(temp);
    return;
}
void DestroyList(EventList *list){
	EventList *p=list,*temp;
	while(p!=NULL){
		temp=p;
		p=p->next;
		free(temp);
	}
	return;
}
LinkedQueue* InitQueue(){
	LinkedQueue *queue=(LinkedQueue*)malloc(sizeof(LinkedQueue));
	queue->front=(QNode*)malloc(sizeof(QNode));
	queue->rear=queue->front;
	queue->front->next=NULL;
	return queue;
}
void EnQueue(LinkedQueue *queue,int ArrivalTime,int Duration){
	QNode *new_customer=(QNode*)malloc(sizeof(QNode));
	new_customer->data.ArrivalTime=ArrivalTime;
	new_customer->data.Duration=Duration;
	new_customer->next=NULL;
	queue->rear->next=new_customer;
	queue->rear=new_customer;
	return;
}
void DeQueue(LinkedQueue *queue){
	QNode *p=queue->front->next; // 要删除的节点    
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
bool QueueEmpty(LinkedQueue *queue) {
    return queue->front==queue->rear;
}
Customer GetHead(LinkedQueue *queue){
	return queue->front->next->data;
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
void DestroyQueue(LinkedQueue *queue){
	if(!queue) return;
	QNode *p=queue->front,*temp;
	while(p!=NULL){
		temp=p;
		p=p->next;
		free(temp);
	}
	free(queue);
	return;
}
/*以下是银行办理业务的模拟*/
void Random(int *durtime,int *intertime){//分别是客户办理业务所需时间和下一个客户的到达间隔 
	*durtime=rand()%10+1;
	*intertime=rand()%5+1;
	return;
}
int MinimumQueue(){
	int minimum=QueueLength(queue[1]),result=1,i;
	for(i=1;i<=4;i++){
		int n=QueueLength(queue[i]);
		if(minimum>n){
			minimum=n;
			result=i;
		}
	}
	return result;
}
void OpenForDay(){//银行一天中刚开始营业 
	TotalTime=0;
	CustomerNumber=0;
	list=InitList();
	event.OccurTime=0;
	event.NType=0;
	OrderInsert(list,event);
	for(int i=1;i<=4;i++){
		queue[i]=InitQueue();
	}
	return;
}
void CustomerArrived(){//客户到达 
	CustomerNumber++;
	int DurTime,InterTime,NextCustomer;
	Random(&DurTime,&InterTime);
	NextCustomer=event.OccurTime+InterTime;//下一个客户到达时间 
	const int CloseTime=600;
	if(NextCustomer<CloseTime){
		Event nextEvent;
        nextEvent.OccurTime=NextCustomer;
        nextEvent.NType=0;
        OrderInsert(list,nextEvent);
	}
	int i=MinimumQueue();
	EnQueue(queue[i],event.OccurTime,DurTime);
	if(QueueLength(queue[i])==1){
		Event departEvent;
        departEvent.OccurTime = event.OccurTime + DurTime;
        departEvent.NType = i;
        OrderInsert(list, departEvent);
	}
}
void CustomerDeparture(){//客户离开
	int i = event.NType;  // 获取离开的队列号     
    if (QueueEmpty(queue[i])) {
        return;  // 安全处理
    }    
    // 获取队首客户信息
    Customer customer = GetHead(queue[i]);  // 先获取再出队
    DeQueue(queue[i]);       
    // 累计客户逗留时间
    TotalTime += event.OccurTime - customer.ArrivalTime;       
    // 如果队列非空，为下一个客户创建离开事件
    if (!QueueEmpty(queue[i])) {
        Customer nextCustomer = GetHead(queue[i]);  // 获取新的队首       
        Event departEvent;
        departEvent.OccurTime = event.OccurTime + nextCustomer.Duration;
        departEvent.NType = i;
        OrderInsert(list, departEvent);
    	} 
 } 
void BankSimulation() {
    OpenForDay();  
    // 主循环：处理事件
    while (list->next!=NULL) {
        // 取出最早发生的事件
        ListDelete(list);       
        if (event.NType==0) {
            // 客户到达事件
            CustomerArrived();
        } else {
            // 客户离开事件
            CustomerDeparture();
        }
    }
    printf("-----这是银行业务办理模拟程序的测试用程序-----\n");
    printf("总客户数: %d\n", CustomerNumber);
    printf("客户总逗留时间: %d 分钟\n", TotalTime);
    if (CustomerNumber>0) {
        printf("客户平均逗留时间: %.2f 分钟\n", (float)TotalTime/CustomerNumber);
    }
    printf("----------------------------------------------\n");
}
int main(){
    srand((unsigned int)time(NULL));  
    BankSimulation();  
    for (int i=1;i<=4;i++) {
        DestroyQueue(queue[i]);
    }
    DestroyList(list);
    return 0;
}
