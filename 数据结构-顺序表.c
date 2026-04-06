#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#define LIST_INIT_SIZE 100
#define LIST_INCREMENT 10
#define error -1
typedef struct SqList{
	int *base;
	int length;
	int size;
}SqList;
SqList* InitList(){
	SqList* List=(SqList*)malloc(sizeof(SqList));
	if(!List){
		printf("错误：顺序表结构创建失败！");
		exit(error);
	}
	List->base=(int*)malloc(LIST_INIT_SIZE * sizeof(int));
	if(!List->base){
		printf("错误：顺序表存储空间分配失败！");
		exit(error);
	} 
	List->length=0;
	List->size=LIST_INIT_SIZE;
	return List;
}
void DestroyList(SqList *List){
	if(List){
		free(List->base);
		List->length=List->size=0;
		free(List);
		return;
	}
	return;
}
void ClearList(SqList *List){
	if(List){
		List->length=0;
		return;
	}
	else return;
}
bool ListEmpty(SqList *List){
	return List->length==0;
}
bool ListFull(SqList *List){
	return List->length==List->size;
}
int ListLength(SqList *List){
	return List->length;
}
int GetElem(SqList *List,int position){
	int length=ListLength(List);
	if(List&&position>=1&&position<=length&&length>=0){
		return List->base[position-1];
	}
	else return error;
}
void ListInsert(SqList *List,int position,int elem){//在第position个位置上插入元素elem 
	int length=ListLength(List);
	if(position<1||position>length+1){
		printf("错误：输入的位置参数不合法！");
		return;
	}
	if(ListFull(List)){
		int *newbase=(int*)realloc(List->base,(LIST_INIT_SIZE+LIST_INCREMENT)*sizeof(int));
		if(!newbase){
			printf("错误：顺序表未能增加存储空间！");
			return;
		}
		List->base=newbase;
		List->size=LIST_INIT_SIZE+LIST_INCREMENT;
	}
	for(int i=length-1;i>=position-1;i--){
		List->base[i+1]=List->base[i];
	}
	List->base[position-1]=elem;
	List->length++;
	return;
}
void ListDelete(SqList *List,int position){
	int length=ListLength(List);
	if(position>=1&&position<=length&&!ListEmpty(List)){
		for(int i=position-1;i<=length-1;i++){
			List->base[i]=List->base[i+1];
		}
		List->length--;
		return;
	}
	else {
		printf("错误：参数不合法或者顺序表为空！");
		return;
	}
}
void ListTraverse(SqList *List){
	if(!ListEmpty(List)){
		for(int i=0;i<ListLength(List);i++){
			printf("%d",List->base[i]);
			if(i!=ListLength(List)-1)
				printf(" ");
		}
		return;
	}
	return;
}
int main(){
	printf("-----这是顺序表的测试用程序-----\n");
	SqList *List=InitList();
	printf("请输入你要输入的数据个数：");
	int n;
	scanf("%d",&n);
	List->length+=n;
	printf("请输入你要输入的%d个数据：",n);
	for(int i=0;i<n;i++){
		scanf("%d",&List->base[i]);
	}
	printf("目前表长为%d\n",ListLength(List));
	while(getchar() != '\n');
	printf("输入i代表插入元素，d代表删除元素，请输入：");	
	char c;
	scanf("%c",&c);
	switch(c){
		case 'i':
			printf("请输入你要插入的位置：");
			int position;
			scanf("%d",&position);
			printf("请输入你要插入的元素：");
			int elem;
			scanf("%d",&elem);
			ListInsert(List,position,elem);
			printf("现在表中元素为：");
			ListTraverse(List);
			break;
		case 'd':
			printf("请输入你要删除的位置：");
			int position_d;
			scanf("%d",&position_d);
			ListDelete(List,position_d);
			printf("现在表中元素为：");
			ListTraverse(List);
			break;
		default:
			printf("输入错误！");
	}
	DestroyList(List);
	return 0;
}

