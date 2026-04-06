#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>
#define error -1
typedef struct {
	char *base;
	int length;
	int capacity;
}HString;
HString* InitString(int length){
	HString *string=(HString*)malloc(sizeof(HString));
	if(!string){
		printf("错误：未能创建串结构！");
		exit(error);
	}
	string->base=(char*)malloc((length+1) * sizeof(char));
	if(!string->base){
		printf("错误：未能为串结构分配存储空间!");
		free(string);
		exit(error);
	}
	string->capacity=length;
	string->length=0;
	return string;
}
void StrAssign(HString *string,char *chars){
	if(!string||!string->base||!chars){
		printf("错误：存在不合法参数！");
		return;
	}
	int length=strlen(chars);
	for(int i=0;i<length;i++){
		string->base[i]=chars[i];
	}
	string->base[length]='\0';
	string->length=length;
	return;
}
int StrLength(HString *string){
	return string->length;
}
bool StrEmpty(HString *string){
	return StrLength(string)==0;
}
int StrCompare(HString *string_1,HString *string_2){
	if(!string_1||!string_1->base||!string_2||!string_2->base){
		printf("错误：存在不合法参数！");
		return error;
	}
	int length_1=StrLength(string_1),length_2=StrLength(string_2);
	if(length_1!=length_2) return length_1-length_2;
	else{
		for(int i=0;i<length_1;i++){
			if(string_1->base[i]!=string_2->base[i]) return string_1->base[i]-string_2->base[i];
		}
		return 0;
	}
}
HString* Concat(HString *string_1,HString* string_2){
	if(!string_1||!string_1->base||!string_2||!string_2->base){
		printf("错误：存在不合法参数！");
		return NULL;
	}
	int length_1=StrLength(string_1),length_2=StrLength(string_2);
	int length=length_1+length_2;
	HString *result=InitString(length);
	int i;
	for(i=0;i<length_1;i++){
		result->base[i]=string_1->base[i];
	}
	for(int j=i,k=0;k<length_2;k++,j++){
		result->base[j]=string_2->base[k];
	}
	result->base[length]='\0';
	result->length=length;
	result->capacity=length;
	return result;
}
HString* SubString(HString *string,int pos,int length){
	if(!string||!string->base||pos<1||pos>StrLength(string)||length<0||length>StrLength(string)-pos+1){
		printf("错误：存在不合法参数！");
		return NULL;
	}
	HString* sub=InitString(length);
	for(int i=pos-1,j=0;j<length;i++,j++){
		sub->base[j]=string->base[i];
	}
	sub->base[length]='\0';
	sub->length=length;
	sub->capacity=length;
	return sub;
}
int Index(HString *string,HString *t,int pos){
	if(!string||!string->base||!t||!t->base||pos<1||pos>StrLength(string)){
		printf("错误：存在不合法参数！");
		return -1;
	}
	int n=StrLength(string),m=StrLength(t),i=pos;
	while(i<=n-m+1){
		HString *sub=SubString(string,i,m);
		if(StrCompare(sub,t)!=0) i++;
		else return i;
	}
	return 0;
}
char* Realloc(HString *string,int new_capacity){
	if(!string||!string->base||new_capacity<=string->capacity){
		return string->base;
	}
	char *new_base=(char*)realloc(string->base,new_capacity * sizeof(char));
	if(!new_base){
		printf("错误：未能给串结构扩容！");
		return string->base;
	}
	string->capacity=new_capacity;
	return new_base;
}
void Replace(HString **string,HString *t,HString *v){//用v替换所有的t 
	if(!*string||!(*string)->base||!t||!t->base||!v||!v->base){
		printf("错误：存在不合法参数！");
		return;
	}
	int length_string=StrLength(*string),length_t=StrLength(t),length_v=StrLength(v);
	HString *temp;
	if(length_v>length_t){
		int margin=length_v-length_t,i=1;
		if(length_string>(*string)->capacity){
					int new_capacity=(*string)->capacity*2;
					(*string)->base=Realloc(*string,new_capacity);
					(*string)->capacity=new_capacity;
				}
		while(i<=length_string-length_t-1){
			temp=SubString(*string,i,length_t);
			if(StrCompare(temp,t)!=0) i++;
			else {
				for(int j=length_string-1;j>=i+length_v-2;j--){
					(*string)->base[j+margin]=(*string)->base[j];
				}
				for(int j=i-1,k=0;k<length_v;j++,k++){
					(*string)->base[j]=v->base[k];
				}
				length_string+=margin;
				(*string)->length+=margin;
				
			}(*string)->length+=margin;
			length_string+=margin;
			if(length_string>(*string)->capacity){
					int new_capacity=(*string)->capacity*2;
					(*string)->base=Realloc(*string,new_capacity);
					(*string)->capacity=new_capacity;
				}
			(*string)->base[length_string]='\0';			
		}
		return;
	}
	else if(length_v==length_t){
		int i=1;
		while(i<=length_string-length_t-1){
			temp=SubString(*string,i,length_t);
			if(StrCompare(temp,t)!=0) i++;
			else{
				for(int j=i-1,k=0;k<length_t;j++,k++){
					(*string)->base[j]=v->base[k];
				}
				i+=length_t;
			}
		}
		return;
	}
	else{
		int margin=length_t-length_v,i=1;
		while(i<=length_string-length_t-1){
			temp=SubString(*string,i,length_t);
			if(StrCompare(temp,t)!=0) i++;
			else{
				for(int j=i+length_t-2;j<length_string;j++){
					(*string)->base[j-margin]=(*string)->base[j];
				}
				for(int j=i-1,k=0;k<length_v;j++,k++){
					(*string)->base[j]=v->base[k];
				}
				(*string)->length-=margin;
				length_string-=margin;
				(*string)->base[length_string]='\0';
			}
		}
		return;
	}
}
void StrInsert(HString **string,int pos,HString *t){
	if(!*string||!(*string)->length||pos<1||pos>StrLength(*string)+1){
		printf("错误：存在不合法参数！");
		return;
	}
	int length=StrLength(*string),length_copy=StrLength(t);
	if(length+length_copy>(*string)->capacity){
		int new_capacity=(*string)->capacity + length_copy;
		(*string)->base=Realloc(*string,new_capacity);
	}
	for(int i=length-1;i>=pos-1;i--){
        (*string)->base[i+length_copy]=(*string)->base[i];
    }
	for(int i=pos-1,j=0;j<length_copy;j++,i++){
		(*string)->base[i]=t->base[j];
	}
	(*string)->length=length+length_copy;
	(*string)->base[length_copy+length]='\0';
	return;
}
void StrDelete(HString **string,int pos,int length){
	if(!*string||!(*string)->base||pos<1||pos>StrLength(*string)-length+1){
        printf("错误：输入的参数不合法！");
        return;
    }
    int start=pos-1; // 要删除的起始位置
    int end=start+length; // 删除结束后的第一个位置
    // 把后面的字符都向前移动
    for(int i=end;i<(*string)->length;i++){
        (*string)->base[i-length]=(*string)->base[i];
    }
    (*string)->length-=length;
    (*string)->base[(*string)->length]='\0';
    return;
}
void ClearString(HString *string){
	if(!string||!string->base){
		return;
	}
	string->length=0;
	string->base[0]='\0';
	return;
}
void DestroyString(HString *string){
	if(!string) return;
	if(!string->base){
		free(string);
		string=NULL;
		return;
	}
	free(string->base);
	string->base=NULL;
	free(string);
	string=NULL;
	return;
}
int main(){
	printf("-----这是堆分配串的测试用程序-----\n");
	char s[100],t[50];
	printf("请输入主串：");
	scanf("%s",s);
	printf("请输入模式串：");
	scanf("%s",t);
	HString *string_1=InitString(strlen(s));
	StrAssign(string_1,s);
	HString *string_2=InitString(strlen(t));
	StrAssign(string_2,t);
	printf("主串为%s,长度为%d\n",string_1->base,StrLength(string_1));
	printf("模式串为%s,长度为%d\n",string_2->base,StrLength(string_2));
	HString *concat=Concat(string_1,string_2);
	printf("拼接之后的串为%s,长度为%d\n",concat->base,StrLength(concat));
	printf("/****执行求子串的函数****/\n");
	int pos_sub,length_sub;
	printf("请依次输入求子串的位置参数和长度参数：");
	scanf("%d",&pos_sub);
	scanf("%d",&length_sub);
	HString *sub=SubString(string_1,pos_sub,length_sub);
	printf("求得的子串为%s,长度为%d\n",sub->base,StrLength(sub));
	printf("/****执行求子串位置参数的函数****/\n");
	printf("请输入基准位置：");
	int pos_index;
	scanf("%d",&pos_index);
	int index=Index(string_1,string_2,pos_index);
	printf("求得子串%s在主串中第一次出现的位置为%d\n",string_2->base,index);
	/*printf("/****执行替换参数****//*\n");
	printf("请输入替换字符串：");
	HString *replace=InitString();
	char r[12];
	scanf("%s",r);
	StrAssign(replace,r);
	Replace(&string_1,string_2,replace);
	printf("替换结果：%s\n",string_1->base);
	printf("替换后长度：%d\n",StrLength(string_1));*/
	printf("/****执行插入和删除操作****//\n");
	printf("请输入要插入的字符串：");
	char i[10];
	scanf("%s",i);
	HString *insert=InitString(strlen(i));
	StrAssign(insert,i);
	int pos_insert;
	printf("请输入插入位置：");
	scanf("%d",&pos_insert);
	StrInsert(&string_1,pos_insert,insert);
	printf("插入结果:%s,长度为%d\n",string_1->base,StrLength(string_1));
	printf("请分别输入删除位置和删除长度：");
	int pos_del,length_del;
	scanf("%d %d",&pos_del,&length_del);
	StrDelete(&string_1,pos_del,length_del);
	printf("删除结果:%s,长度为%d\n",string_1->base,StrLength(string_1));
	DestroyString(string_1);
	DestroyString(string_2);
	DestroyString(concat);
	DestroyString(sub);
	return 0;
}

