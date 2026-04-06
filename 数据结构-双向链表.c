#include<stdio.h>
#include<stdlib.h>
#define error -1
typedef struct DoubleLinkedList{
	struct DoubleLinkedList *prior;
	int data;
	struct DoubleLinkedList *next;
}DoubleLinkedList;
DoubleLinkedList *InitList(){
	DoubleLinkedList *head=(DoubleLinkedList*)malloc(sizeof(DoubleLinkedList));
	if(!head){
		printf("错误：双向链表创建失败！");
		exit(error);
	}
	head->prior=head;
	head->next=head;
	return head;
}
void ListAppend(DoubleLinkedList *head,int data){
	DoubleLinkedList *new_node=(DoubleLinkedList*)malloc(sizeof(DoubleLinkedList));
	if(!new_node){
		printf("错误：新节点创建失败！");
		return;
	}
	new_node->data=data;
	DoubleLinkedList *p=head;
	while(p->next!=head){
		p=p->next;
	}
	p->next=new_node;
	new_node->prior=p;
	new_node->next=head;
	head->prior=new_node;
	return;
}
void ListAppendIntoHead(DoubleLinkedList *head,int data){
	DoubleLinkedList *new_node=(DoubleLinkedList*)malloc(sizeof(DoubleLinkedList));
	if(!new_node){
		printf("错误：未能创建新节点！");
		return;
	}
	new_node->data=data;
	new_node->next=head->next;
	new_node->prior=head->next->prior;
	head->next->prior=new_node;
	head->next=new_node;
	return;
}
int ListLength(DoubleLinkedList *head){
	int count=0;
	DoubleLinkedList *p=head->next;
	while(p!=head){
		p=p->next;
		count++;
	}
	return count;
}
void ListInsert(DoubleLinkedList *head,int data,int position){
	DoubleLinkedList *new_node=(DoubleLinkedList*)malloc(sizeof(DoubleLinkedList));
	if(!new_node){
		printf("错误：未能创建新节点！");
		return;
	}
	if(position<1||position>ListLength(head)+1){
		printf("错误：位置参数错误，只能在1到表长+1的闭区间内取值！");
		return;
	}
	new_node->data=data;
	DoubleLinkedList *p=head;
	if(head->next==head&&head->prior==head){
		ListAppend(head,data);
		return;
	}	
	for(int i=1;i<position&&p->next!=head;i++){
		p=p->next;
	}
	new_node->next=p->next;
	new_node->prior=p->next->prior;
	p->next->prior=new_node;
	p->next=new_node;
	return;
}
void ListDelete(DoubleLinkedList *head,int position){
	if(position<1||position>ListLength(head)){
		printf("错误：位置参数错误，只能在1到表长的闭区间内取值！");
		return;
	}
	DoubleLinkedList *p=head,*temp;
	for(int i=1;i<position&&p->next!=head;i++){
		p=p->next;
	}
	temp=p->next;
	p->next->next->prior=p;
	p->next=p->next->next;
	free(temp);
	return;
}
void ListTraverse(DoubleLinkedList *head){
	DoubleLinkedList *p=head->next;
	while(p!=head){
		printf("%d",p->data);
		if(p!=head){
			printf(" ");
		}
		p=p->next;
	}
	printf("\n");
	return;
}
void DestroyList(DoubleLinkedList *head){
	DoubleLinkedList *p=head->next,*temp;
	while(p!=head){
		temp=p;
		p=p->next;
		free(temp);
	}
	free(head);
	return;
}
int main(){
	printf("-----这是双向链表的测试用程序-----\n");
	DoubleLinkedList *head=InitList();
	printf("请输入数据元素的个数：");
	int n;
	scanf("%d",&n);
	printf("请依次输入%d个int型数据元素：",n);
	int data;
	for(int i=0;i<n;i++){
		scanf("%d",&data);
		ListAppend(head,data);
	}
	printf("目前表长为：%d\n",ListLength(head));
	printf("目前表中数据元素依次是：");
	ListTraverse(head);
	printf("请输入你要插入的元素的位置：");
	int position;
	scanf("%d",&position);
	printf("请输入你要插入的元素：");
	int elem;
	scanf("%d",&elem);
	ListInsert(head,elem,position);
	printf("目前表长为：%d\n",ListLength(head));
	printf("目前表中数据元素依次是：");
	ListTraverse(head);
	printf("请输入你要删除的元素位置：");
	int position_d;
	scanf("%d",&position_d);
	ListDelete(head,position_d);
	printf("目前表长为：%d\n",ListLength(head));
	printf("目前表中数据元素依次是：");
	ListTraverse(head);
	DestroyList(head);
	return 0;
}

