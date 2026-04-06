#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<string.h>
#define MAXLENGTH 12
#define error -1
typedef struct{
	char *base;
	int length;
}String;
String* InitString(){
	String *string=(String*)malloc(sizeof(String));
	if(!string) {
		printf("错误：未能创建串结构！");
		exit(error);
	}
	string->base=(char*)malloc(MAXLENGTH * sizeof(char));
	if(!string->base){
		printf("错误：未能为串分配存储空间！");
		free(string);
		exit(error);
	}
	string->length=0;
	return string;
}
void StrAssign(String *string,char *s){
	if(!string||!s||!string->base){
		printf("错误：存在不合法参数！");
		return;
	}
	int length=strlen(s);
	if(length>MAXLENGTH-1) length=MAXLENGTH-1;
	for(int i=0;i<length;i++){
		string->base[i]=s[i];
	}
	string->base[length]='\0';
	string->length=length;
	return;
}
int StrLength(String *string){
	if(!string||!string->base) return 0;
	return string->length;
}
void StrCopy(String **result,String *string){
	if(!string||!string->base){
		printf("错误：源串不存在！");
		return;
	}
	if(*result==NULL||(*result)->base==NULL){
		*result=InitString();
	}
	int length=StrLength(string);
	if(length>MAXLENGTH-1) length=MAXLENGTH-1;
	for(int i=0;i<length;i++){
		(*result)->base[i]=string->base[i];
	}
	(*result)->base[length]='\0';
	(*result)->length=length;
	return;
}
bool StrEmpty(String *string){
	return string->length==0;
}
int StrCompare(String *string_1,String *string_2){
	int length_1=StrLength(string_1),length_2=StrLength(string_2);
	if(length_1>length_2||length_1<length_2) return length_1-length_2;
	else if(length_1==length_2){
		for(int i=0;i<length_1;i++){
			if(string_1->base[i]>string_2->base[i]||string_1->base[i]<string_2->base[i]) {
				return string_1->base[i]-string_2->base[i];
			}
		}
		return 0;
	}
}
void ClearString(String *string){
	if(!string||!string->base) return;
	string->base[0]='\0';
	string->length=0;
	return;
}
String* Concat(String *string_1,String *string_2){
	int length_1=StrLength(string_1),length_2=StrLength(string_2);
	int total=length_1+length_2;
	String *result=InitString();
	if(total>MAXLENGTH-1){
		printf("注意：两串串长大于最大值，第二串将会被截断！\n");
		total=MAXLENGTH-1;
	}
	int i;
	for(i=0;i<length_1;i++){
		result->base[i]=string_1->base[i];
	}
	for(int j=i,k=0;j<total;j++,k++){
		result->base[j]=string_2->base[k];
	}
	result->base[total]='\0';
	result->length=total;
	return result;
}
String *SubString(String *string,int pos,int length){//第pos个位置开始的子串 
	int stringlen=StrLength(string);
	if(pos<1||pos>stringlen||length<1||length>stringlen-pos+1||!string||!string->base){
		printf("错误：输入的参数不合法！");
		return NULL;
	}
	String *result=InitString();
	for(int i=pos-1,j=0;j<length;i++,j++){
		result->base[j]=string->base[i];
	}
	result->base[length]='\0';
	result->length=length;
	return result;
}
int Index(String *string,String *mode,int pos){
	if(!string->base||!string||!mode->base||!mode||pos<1||pos>StrLength(string)){
		printf("错误：输入的参数不合法！");
		return error;
	}
	int n=StrLength(string),m=StrLength(mode),i=pos;
	while(i<=n-m+1){
		String *sub=SubString(string,i,m);
		if(StrCompare(mode,sub)!=0) i++;
		else return i;
	}
	return 0;
}
void Replace(String **string,String *t,String *v){//用v替换主串s中和t相等的串 
	if(!*string||!(*string)->base||!t||!t->base||!v||!v->base){
		printf("错误：存在不合法参数！");
		return;
	}
	int a=StrLength(*string),b=StrLength(t),c=StrLength(v);
	String *temp;
	if(c>b){//v的长度大于t的长度 
		int margin=c-b,i=1;
		if(a>MAXLENGTH-2) return;
		while(i<=a-b+1){
			temp=SubString(*string,i,b);
			if(StrCompare(temp,t)!=0) i++;
			else{
				for(int j=a-1;j>=i+c-2;j--){
					(*string)->base[j+margin]=(*string)->base[j];
				}
				for(int j=i-1,k=0;k<c;k++,j++){
					(*string)->base[j]=v->base[k];
				}
				a+=margin;
				(*string)->length+=margin;
				if(a>MAXLENGTH-2) return;
			}
		}	
	}
	else if(c==b){//v的长度等于t的长度 
		int i=1;
		while(i<=a-b+1){
			temp=SubString(*string,i,b);
			if(StrCompare(temp,t)!=0) i++;
			else{
				for(int j=i-1,k=0;k<c;k++,j++){
					(*string)->base[j]=v->base[k];
				}
				i+=b;
			}
		}
		return;
	}
	else if(c<b){//v的长度小于t的长度 
		int margin=b-c,i=1;
		while(i<=a-b+1){
			temp=SubString(*string,i,b);
			if(StrCompare(temp,t)!=0) i++;
			else {
				for(int j=i+b-2;j<StrLength(*string);j++){
					(*string)->base[j-margin]=(*string)->base[j];
				}
				for(int j=i-1,k=0;k<c;k++,j++){
					(*string)->base[j]=v->base[k];
				}
				(*string)->length-=margin;
				a-=margin;
				(*string)->base[a]='\0';	
			}
		}
		return;
	}
}
void StrInsert(String **string,int pos,String *t){
	if(!*string||!(*string)->base||!t||!t->base||pos<1||pos>StrLength(*string)+1){
		printf("错误：输入的参数不合法！");
		return;
	}
	int length=StrLength(*string),length_copy=StrLength(t);
	if(length+length_copy>MAXLENGTH-1){
		printf("错误：插入的长度与主串长度相加大于最大长度！");
		return;
	}
	for(int i=pos-1;i<length;i++){
		(*string)->base[i+length_copy]=(*string)->base[i];
	}
	for(int i=pos-1,j=0;j<length_copy;j++,i++){
		(*string)->base[i]=t->base[j];
	}
	(*string)->length+=length_copy;
	(*string)->base[length_copy+length]='\0';
	return;
}
void StrDelete(String **string,int pos,int length){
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
void DestroyString(String *string){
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
	printf("-----这是定长顺序串的测试用程序-----\n");
	String *string_1=InitString(),*string_2=InitString();
	printf("请输入主串（最大11个字符）：");
	char s[12];
	scanf("%s",s);
	StrAssign(string_1,s);
	printf("请输入模式串（长度小于等于主串）：");
	char mode[12];
	scanf("%s",mode);
	StrAssign(string_2,mode);
	printf("主串为%s,长度为%d\n",string_1->base,StrLength(string_1));
	printf("模式串为%s,长度为%d\n",string_2->base,StrLength(string_2));
	String *concat=Concat(string_1,string_2);
	printf("拼接之后的串为%s,长度为%d\n",concat->base,StrLength(concat));
	printf("/****执行求子串的函数****/\n");
	int pos_sub,length_sub;
	printf("请依次输入求子串的位置参数和长度参数：");
	scanf("%d",&pos_sub);
	scanf("%d",&length_sub);
	String *sub=SubString(string_1,pos_sub,length_sub);
	printf("求得的子串为%s,长度为%d\n",sub->base,StrLength(sub));
	printf("/****执行求子串位置参数的函数****/\n");
	printf("请输入基准位置：");
	int pos_index;
	scanf("%d",&pos_index);
	int index=Index(string_1,string_2,pos_index);
	printf("求得子串%s在主串中第一次出现的位置为%d\n",string_2->base,index);
	/*printf("/****执行替换参数****//*\n");
	printf("请输入替换字符串：");
	String *replace=InitString();
	char r[12];
	scanf("%s",r);
	StrAssign(replace,r);
	Replace(&string_1,string_2,replace);
	printf("替换结果：%s\n",string_1->base);
	printf("替换后长度：%d\n",StrLength(string_1));*/
	printf("/****执行插入和删除操作****//\n");
	String *insert=InitString();
	char i[10];
	printf("请输入要插入的字符串：");
	scanf("%s",i);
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

