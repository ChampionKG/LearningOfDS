#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#include<time.h>
#define error -1
#define MAXLENGTH 101
typedef struct{
	char *base;
	int length;
}String;
String* InitString(){
	String *string=(String*)malloc(sizeof(String));
	string->base=(char*)malloc(MAXLENGTH * sizeof(char));
	string->length=0;
	return string;
}
void StrAssign(String *string,char *chars){
	int length=strlen(chars);
	for(int i=0;i<length;i++){
		string->base[i]=chars[i];
	}
	string->length=length;
	string->base[length]='\0';
	return;
}
int StrLength(String *string){
	return string->length;
}
String* SubString(String *string,int pos,int length){
	String *sub=InitString();
	for(int i=pos-1,j=0;j<length;j++,i++){
		sub->base[j]=string->base[i];
	}
	sub->length=length;
	sub->base[length]='\0';
	return sub;
}
int StrCompare(String *string_1,String *string_2){
	int length_1=StrLength(string_1),length_2=StrLength(string_2);
	if(length_1!=length_2) return length_1-length_2;
	else{
		for(int i=0;i<length_1;i++){
			if(string_1->base[i]!=string_2->base[i]) return string_1->base[i]-string_2->base[i];
		}
		return 0;	
	}
}
int Index(String *string,String *t,int pos){
	int i=pos,n=StrLength(string),m=StrLength(t);
	String *temp;
	while(i<=n-m+1){
		temp=SubString(string,i,m);
		if(StrCompare(t,temp)!=0) i++;
		else{
			return i;
		}
	}
	return -1;
}
int Index_Simple(String *string,String *t,int pos){
	int i=pos-1,n=StrLength(string),m=StrLength(t),j=0;
	while(i<n&&j<m){
		if(string->base[i]==t->base[j]){
			i++;
			j++;
		}
		else{
			i=i-j+1;
			j=0;
		}
	}
	if(j>=m) return i-m+1;
	else return -1;
}
void GetNext(String *string,int *next){
	int i=1,j=0,length=StrLength(string);
	next[0]=-1;
	while(i<length){
		if(j==-1||string->base[i]==string->base[j]){
			i++;j++;
			next[i]=j;
		}
		else{
			j=next[j];
		}
	}
	return;
}
int Index_KMP(String *string,String *t,int pos,int *next){
	int i=pos-1,j=0,length_string=StrLength(string),length_t=StrLength(t);
	for (int m = 0; m < length_t; m++) {
    printf("next[%d] = %d\n", m, next[m]);
		}
	while(i<length_string&&j<length_t){
		if(j==-1||string->base[i]==t->base[j]){
			i++;
			j++;
		}
		else j=next[j];
	}
	if(j>=length_t) return i-length_t+1;
	else return -1;
}
void DestroyString(String *string){
	free(string->base);
	string->base=NULL;
	free(string);
	string=NULL;
	return;
}
int main(){
	printf("-----这是三种求子串位置的函数的测试用程序-----\n");
	char s[100],mode[20];
	printf("请输入主串（最大99个字符）：");
	scanf("%s",s);
	printf("请输入模式串（最大19个字符）：");
	scanf("%s",mode);
	String *string=InitString();
	StrAssign(string,s);
	String *t=InitString();
	StrAssign(t,mode);
	printf("主串为%s，长度为%d\n",string->base,StrLength(string));
	printf("模式串为%s，长度为%d\n",t->base,StrLength(t));
	printf("请输入位置参数：");
	int pos;
	scanf("%d",&pos);
	clock_t start=clock();
	int index=Index(string,t,pos);
	clock_t end=clock();
	double cost=(double)(end-start) / CLOCKS_PER_SEC * 1000;
	printf("使用带有其它函数的求子串位置函数，得到的结果为%d，所用时间为%.2f毫秒\n",index,cost);
	clock_t start_simple=clock();
	int index_simple=Index_Simple(string,t,pos);
	clock_t end_simple=clock();
	double cost_simple=(double)(end_simple-start_simple) / CLOCKS_PER_SEC * 1000;
	printf("使用简单的求子串位置函数，得到的结果为%d，所用时间为%.2f毫秒\n",index_simple,cost_simple);
	int *next=(int*)malloc(strlen(mode) * sizeof(int));
	GetNext(t,next);
	clock_t start_kmp=clock();
	int index_kmp=Index_KMP(string,t,pos,next);
	clock_t end_kmp=clock();
	double cost_kmp=(double)(end_kmp-start_kmp) / CLOCKS_PER_SEC * 1000; 
	printf("使用KMP算法，得到的结果为%d,所用时间为%.2f毫秒\n",index_kmp,cost_kmp);
	DestroyString(string);
	DestroyString(t);
	return 0;
}

