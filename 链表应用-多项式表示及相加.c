#include<stdio.h>
#include<stdlib.h>
#define error -1
typedef struct TermSet{
	float coef;//系数
	int expn;//指数 
}TermSet;
typedef struct Polynomial{
	TermSet data;
	struct Polynomial* next;
}Polynomial;
Polynomial* InitPolynomial(){
	Polynomial *head=(Polynomial*)malloc(sizeof(Polynomial));
	if(!head){
		printf("错误：多项式未能创建！");
		exit(error);
	}
	head->next=NULL;
	head->data.coef=0;
	head->data.coef=0;
	return head;
}
void CreatePolynomial(Polynomial *head,int expn,float coef){
	Polynomial *new_node=(Polynomial*)malloc(sizeof(Polynomial));
	if(!new_node){
		printf("错误：多项式新的项未能创建！");
		return;
	}
	Polynomial *p=head;
	new_node->data.coef=coef;
	new_node->data.expn=expn;
	while(p->next!=NULL){
		p=p->next;
	}
	p->next=new_node;
	new_node->next=NULL;
	return;
}
int compare(int expn1,int expn2){
	if(expn1>expn2) return 1;
	else if(expn1==expn2) return 0;
	else return -1;
}
int PolyLength(Polynomial *head){
	Polynomial *p=head;
	int count=0;
	while(p!=NULL){
		p=p->next;
		count++;
	}
	return count;
}
void DestroyPolynomial(Polynomial *head){
	Polynomial *p=head,*temp;
	while(p!=NULL){
		temp=p;
		p=p->next;
		free(temp);
	}
	return;
}
void PrintfPolynomial(Polynomial *head){
	Polynomial *p=head->next;
	if(p->data.coef!=0){
		if(p->data.coef>0) printf("%.2f",p->data.coef);
		else if(p->data.coef<0) printf("%.2f",p->data.coef);
		printf("X^");
		printf("%d",p->data.expn);
		p=p->next;
	}
	else p=p->next;
	while(p!=NULL){
		if(p->data.coef==0){
			p=p->next;
			continue;
		}
		if(p->data.coef>0) printf("+%.2f",p->data.coef);
		else if(p->data.coef<0) printf("%.2f",p->data.coef);
		printf("X^");
		printf("%d",p->data.expn);
		p=p->next;
	}
}
Polynomial* AddPolyn(Polynomial *multinomial_1,Polynomial *multinomial_2){
	Polynomial *result=InitPolynomial();
	Polynomial *p=multinomial_1->next,*q=multinomial_2->next;
	while(p&&q){
		switch(compare(p->data.expn,q->data.expn)){
			case -1:
				CreatePolynomial(result,p->data.expn,p->data.coef);
				p=p->next;
				break;
			case 0:{
				float sum=p->data.coef+q->data.coef;
				if(sum!=0.0){
					CreatePolynomial(result,p->data.expn,sum);
				}
				p=p->next;q=q->next;
				break;
			}
			case 1:{
				CreatePolynomial(result,q->data.expn,q->data.coef);
				q=q->next;
				break;
			}	
		}
	}
	while(q){
		CreatePolynomial(result,q->data.expn,q->data.coef);
		q=q->next;
	}
	while(p){
		CreatePolynomial(result,p->data.expn,p->data.coef);
		p=p->next;
	}
	return result;
}
int main(){
	printf("-----这是多项式表示以及相加的测试用程序-----\n");
	Polynomial *multinomial_1=InitPolynomial();
	Polynomial *multinomial_2=InitPolynomial();
	printf("请输入第一个多项式的项数：");
	int number_1;
	scanf("%d",&number_1);
	printf("请输入第一个多项式的每一项的系数和指数：");
	int expn_1;//指数 
	float coef_1;//系数 
	for(int i=0;i<number_1;i++){
		scanf("%f %d",&coef_1,&expn_1);
		CreatePolynomial(multinomial_1,expn_1,coef_1);
	}
	printf("第一个多项式为：");
	PrintfPolynomial(multinomial_1);
	printf("\n");
	printf("请输入第二个多项式的项数：");
	int number_2;
	scanf("%d",&number_2);
	printf("请输入第二个多项式的每一项的系数和指数：");
	int expn_2;//指数 
	float coef_2;//系数 
	for(int i=0;i<number_2;i++){
		scanf("%f %d",&coef_2,&expn_2);
		CreatePolynomial(multinomial_2,expn_2,coef_2);
	}
	printf("第二个多项式为：");
	PrintfPolynomial(multinomial_2);
	printf("\n");
	Polynomial *result_add=AddPolyn(multinomial_1,multinomial_2);
	printf("两个多项式相加结果为：");
	PrintfPolynomial(result_add);
	return 0;
}

