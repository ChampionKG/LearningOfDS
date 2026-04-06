#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
typedef int* Triplet;//这里定义Triplet为int型指针 
Triplet InitTriplet(int v1,int v2,int v3){//如果为Triplet*，返回的就是二级指针 
	Triplet T=(Triplet)malloc(3 * sizeof(int));
	if(!T){
		exit(-1);
	}
	T[0]=v1;T[1]=v2;T[2]=v3;
	return T;
}
void DestroyTriplet(Triplet T){
	if(T){
		free(T);
		T=NULL;
		printf("三元组已经删除！\n");
	}
	return;
}
int Get(Triplet T,int i){
	if(i>=1&&i<=3){
		int result=T[i-1];
		return result;
	}
	else return -001;
}
void Put(Triplet T,int i,int e){
	if(T&&i>=1&&i<=3){
		T[i-1]=e;
		return;
	}
	else{
		printf("错误：不满足条件，三元组不存在或者参数非法！\n");
		return;
	}
}
bool IsAscending(Triplet T){
	if(T){
		if(T[0]<=T[1]&&T[1]<=T[2]) return true;
		else return false;
	}
	return false;
}
bool IsDescending(Triplet T){
	if(T){
		if(T[0]>=T[1]&&T[1]>=T[2]) return true;
		else return false;
	}
	return false;
}
void AscendingSort(Triplet T){
	int temp;
	if(T){
		if(T[0]>T[1]) {
			temp=T[0];
			T[0]=T[1];
			T[1]=temp;
		}
		if(T[0]>T[2]){
			temp=T[0];
			T[0]=T[2];
			T[2]=temp;
		}
		if(T[1]>T[2]){
			temp=T[1];
			T[1]=T[2];
			T[2]=temp;
		}
		return;
	}
	return;
}
void DescendingSort(Triplet T){
	int temp;
	if(T){
		if(T[0]<T[1]) {
			temp=T[0];
			T[0]=T[1];
			T[1]=temp;
		}
		if(T[0]<T[2]){
			temp=T[0];
			T[0]=T[2];
			T[2]=temp;
		}
		if(T[1]<T[2]){
			temp=T[1];
			T[1]=T[2];
			T[2]=temp;
		}
		return;
	}
	return;
}
int Max(Triplet T){
	AscendingSort(T);
	return T[2];
}
int Min(Triplet T){
	DescendingSort(T);
	return T[2];
}
int main(){
	printf("-----这是三元组的表示与实现的测试用程序-----\n");
	printf("请输入三个int整数：");
	int v1,v2,v3;
	scanf("%d %d %d",&v1,&v2,&v3); 
	Triplet T=InitTriplet(v1,v2,v3);	
	printf("输入一个从一到三的整数用于获取三元组中的某个值:");
	int a;
	scanf("%d",&a);
	printf("第%d个元素为%d\n",a,Get(T,a));
	printf("输入一个从一到三的整数用于修改三元组中的某个值：");
	int b;
	scanf("%d",&b);
	printf("输入你要修改的值：");
	int m;	
	scanf("%d",&m);	
	Put(T,b,m);
	printf("最大值为：%d",Max(T));
	printf("最小值为：%d\n",Min(T));
	printf("目前三元组中的值为如下：%d %d %d \n",T[0],T[1],T[2]);
	DestroyTriplet(T);
	return 0;
}

