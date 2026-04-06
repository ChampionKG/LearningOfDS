#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#define error -1
typedef struct LinkedList{
	int data;
	struct LinkedList* next;
}CircularLinkedList;
CircularLinkedList* InitList(){
	CircularLinkedList* head=(CircularLinkedList*)malloc(sizeof(CircularLinkedList));
	if(!head){
		printf("错误：未能创建循环链表的头结点！");
		exit(error);
	}
	head->next=head;
	return head;
}
void ListAppend(CircularLinkedList *head,int data){
	CircularLinkedList *new_node=(CircularLinkedList*)malloc(sizeof(CircularLinkedList));
	if(!new_node){
		printf("错误：新节点创建失败！");
		return;
	}
	new_node->data=data;
	CircularLinkedList *p=head;
	while(p->next!=head){
		p=p->next;
	}
	p->next=new_node;
	new_node->next=head;
	return;
}
void ListAppendIntoHead(CircularLinkedList *head,int data){
	CircularLinkedList *new_node=(CircularLinkedList*)malloc(sizeof(CircularLinkedList));
	if(!new_node){
		printf("错误：新节点创建失败！");
		return;
	}
	new_node->data=data;
	new_node->next=head->next;
	head->next=new_node;
	return;
}
int ListLength(CircularLinkedList* head){
	int count=0;
	CircularLinkedList *p=head;
	while(p->next!=head){
		p=p->next;
		count++;
	}
	return count;
}
void ListInsert(CircularLinkedList *head,int data,int position){
	if(position<1||position>ListLength(head)+1){
		printf("错误：输入的位置参数不合法，取值范围是1到表长+1闭区间！\n");
		return;
	}
	CircularLinkedList *new_node=(CircularLinkedList*)malloc(sizeof(CircularLinkedList));
	if(!new_node){
		printf("错误：新节点创建失败！");
		return;
	}
	new_node->data=data;
	CircularLinkedList *p=head;
	for(int i=1;i<position&&p->next!=head;i++){
		p=p->next;
	}
	new_node->next=p->next;
	p->next=new_node;
	return;
}
void ListDelete(CircularLinkedList *head,int position){
	if(position<1||position>ListLength(head)){
		printf("错误：输入的位置参数不合法，取值范围是1到表长闭区间！\n");
		return;
	}
	CircularLinkedList *p=head;
	for(int i=1;i<position&&p->next!=head;i++){
		p=p->next;
	}
	CircularLinkedList *temp=p->next;
	p->next=p->next->next;
	free(temp);
	return;
}
void ListTraverse(CircularLinkedList *head){
	CircularLinkedList *p=head->next;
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
void DestroyList(CircularLinkedList *head){
	CircularLinkedList *p = head->next;  // 从第一个实际节点开始
    CircularLinkedList *temp;
    while (p != head) {
        temp = p;
        p = p->next;
        free(temp);
    }
    free(head); 
}
int main(){
	printf("-----这是循环单链表的测试用程序-----\n");
	CircularLinkedList *head=InitList();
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

