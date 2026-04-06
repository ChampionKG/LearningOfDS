#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#define error -1
typedef struct LinkedList{
	struct LinkedList* next;
	int data;
}LinkedList;
LinkedList* InitList(){
	LinkedList *head=(LinkedList*)malloc(sizeof(LinkedList));
	if(!head){
		printf("错误：链表未能创建！");
		exit(error);
	}
	head->next=NULL;
	return head;
}
void ListAppend(LinkedList *head,int data){
	LinkedList *new_node=(LinkedList*)malloc(sizeof(LinkedList));
	if(!new_node){
		printf("错误：未能创建新节点！");
		return;
	}
	new_node->data=data;
	LinkedList *p=head;
	while(p->next!=NULL){
		p=p->next;
	}
	p->next=new_node;
	new_node->next=NULL;
	return;
}
void ListAppendIntoHead(LinkedList *head,int data){
	LinkedList *new_node=(LinkedList*)malloc(sizeof(LinkedList));
	if(!new_node){
		printf("错误：未能创建新节点！");
		return;
	}
	new_node->data=data;
	new_node->next=head->next;
	head->next=new_node;
	return;
}
int ListLength(LinkedList *head);
void ListInsert(LinkedList *head,int data,int position){//在第position个节点前插入新节点 
	LinkedList *new_node=(LinkedList*)malloc(sizeof(LinkedList));
	if(!new_node){
		printf("错误：未能创建新节点！");
		return;
	}
	if(position<1||position>ListLength(head)+1){
		printf("错误：位置参数不对，只可以在1到表长+1之间！\n");
		return;
	}
	new_node->data=data;
	LinkedList *p=head;
	for(int i=1;i<position&&p!=NULL;i++){
		p=p->next;
	}
	new_node->next=p->next;
	p->next=new_node;
	return;
}
void ListDelete(LinkedList *head,int position){
	/*不等式秒了：p=NULL则p->next一定为NULL
	  p->next=NULL，则p不一定为NULL
	  删除节点要保证p是存在的
	*/ 
	if(position<1||position>ListLength(head)){
		printf("错误：位置参数不对，只可以在1到表长之间！\n");
		return;
	}
	LinkedList *temp,*p;
	p=head;
	for(int i=1;i<position&&p->next!=NULL;i++){
		p=p->next;
	}
	temp=p->next;
	p->next=p->next->next;
	free(temp);
	return;
}
int ListLength(LinkedList *head){
	int count=0;
	LinkedList *p=head->next;
	while(p!=NULL){
		p=p->next;
		count++;
	}
	return count;
}
void ListTraverse(LinkedList *head){
	LinkedList *p=head->next;
	while(p!=NULL){
		printf("%d",p->data);
		if(p->next!=NULL){
			printf(" ");
		}
		p=p->next;
	}
	return;
}
void DestroyList(LinkedList *head){
	LinkedList *p=head,*temp;
	while(p!=NULL){
		temp=p;
		p=p->next;
		free(temp);
	}
	return;
}
int main(){
	printf("-----这是单链表的测试用程序-----\n");
	LinkedList *head=InitList();
	printf("请输入你要输入的数据元素的个数：");
	int n;
	scanf("%d",&n);
	printf("请依次输入int型数据：");
	int data;
	for(int i=0;i<n;i++){
		scanf("%d",&data);
		ListAppend(head,data);
	}
	printf("目前表长为：%d\n",ListLength(head));
	printf("目前单链表的数据依次为：");
	ListTraverse(head);
	printf("\n"); 
	printf("请输入你要插入的元素位置：");
	int position;
	scanf("%d",&position);
	printf("请输入你要插入的元素：");
	int elem;
	scanf("%d",&elem);
	ListInsert(head,elem,position);
	printf("目前的单链表的数据依次为：");
	ListTraverse(head);
	printf("\n");
	printf("请输入你要删除的元素位置：");
	int position_d;
	scanf("%d",&position_d);
	ListDelete(head,position_d);
	printf("目前单链表的数据依次为：");
	ListTraverse(head);
	printf("\n");
	DestroyList(head);
	return 0;
}

