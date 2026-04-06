#include<stdio.h>
#include<stdlib.h>
#include<stdlib.h>
#define MAX_DIM 8
#define ERROR -1
#define OVERFLOW 2
#define UNDERFLOW -2
typedef struct{
	int *base;
	int dim;
	int *bounds;//各个维度的长度数组 
	int *constants;//计算每一维度的基址，快速定位数组元素 
}Array;
Array* InitArray(int dim,int *bounds){
	if(dim<1||dim>MAX_DIM){
		printf("错误：维度不能超过最大维度%d",MAX_DIM);
		exit(ERROR);
	}
	Array *array=(Array*)malloc(sizeof(Array));
	if(!array){
		printf("错误：未能创建数组！");
		exit(ERROR);
	}
	array->dim=dim;
	array->bounds=(int*)malloc(dim * sizeof(int));
	if(!array->bounds) exit(OVERFLOW);
	int totalelem=1;
	for(int i=0;i<dim;i++){
		array->bounds[i]=bounds[i];
		if(array->bounds[i]<0) exit(UNDERFLOW);
		totalelem*=array->bounds[i];
	}
	array->base=(int*)malloc(totalelem * sizeof(int));
	if(!array->base){
		printf("错误：未能为数组创建存储空间！");
		free(array->bounds);
		free(array);
		exit(ERROR);
	}
	array->constants=(int*)malloc(dim * sizeof(int));
	if(!array->constants) exit(OVERFLOW);
	array->constants[dim-1]=1;
	for(int i=dim-2;i>=0;i--){
		array->constants[i]=array->constants[i+1]*array->bounds[i+1];
	}
	return array;
}
int Locate(Array *array,int *index,int *bounds){
	int off=0;
	for(int i=0;i<array->dim;i++){
		if(index[i]<0||index[i]>=array->bounds[i]) return ERROR;
		off+=array->constants[i]*index[i];
	}
	return off;
}
int Value(Array *array,int *index){
	int off=Locate(array,index,array->bounds);
	if(off==ERROR) return off;
	return *(array->base+off);
}
void Assign(Array *array,int *index,int elem){
	int off=Locate(array,index,array->bounds);
	if(off==ERROR) return;
	*(array->base+off)=elem;
	return;
}
void DestroyArray(Array *array){
	free(array->base);
	array->base=NULL;
	free(array->bounds);
	array->bounds=NULL;
	free(array->constants);
	array->constants=NULL;
	free(array);
	array=NULL;
	return;
	
}
int main(){
	printf("-----这是数组顺序表示实现的测试用程序-----\n");
	printf("请输入数组的维数：");
	int dim;
	scanf("%d",&dim);
	printf("请依次输入%d个维度各个维度的长度：",dim);
	int *bounds=(int*)malloc(dim * sizeof(int));
	for(int i=0;i<dim;i++){
		scanf("%d",&bounds[i]);
	}
	Array *array=InitArray(dim,bounds);
	printf("请输入各个维度的下标为其赋值：");
	int *index=(int*)malloc(dim * sizeof(int));
	for(int i=0;i<dim;i++){
		scanf("%d",&index[i]);
	}
	printf("请输入要赋值的元素：");
	int elem;
	scanf("%d",&elem);
	Assign(array,index,elem);
	printf("赋值成功：%d",Value(array,index));
	DestroyArray(array);
	free(bounds);
	free(index);
	return 0;
}

