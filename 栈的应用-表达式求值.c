#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<ctype.h>
#define boolean bool
#define null NULL
#define MAXSIZE 100
typedef struct OperaterStack{
	char *base;
	char *top;
	int StackSize;
}OperaterStack;
typedef struct OperandStack{
	int *base;
	int *top;
	int StackSize;
}OperandStack;
OperaterStack* InitOperaterStack(){
	OperaterStack *op=(OperaterStack*)malloc(sizeof(OperaterStack));
	if(!op){
		printf("错误：未能分配运算符栈！");
		exit(0);
	}
	op->base=(char*)malloc(MAXSIZE * sizeof(char));
	if(!op->base){
		printf("错误：未能分配运算符栈的存储空间！");
		free(op);
		op=null;
		exit(0);
	}
	op->top=op->base;
	op->StackSize=MAXSIZE;
	return op;
}
OperandStack* InitOperandStack(){
	OperandStack* opnd=(OperandStack*)malloc(sizeof(OperandStack));
	if(!opnd){
		printf("错误：未能分配操作数栈！");
		exit(0);
	}
	opnd->base=(int*)malloc(MAXSIZE * sizeof(int));
	if(!opnd->base){
		printf("错误：未能分配操作数栈的运算空间！");
		free(opnd);
		opnd=null;
		exit(0);
	}
	opnd->top=opnd->base;
	opnd->StackSize=MAXSIZE;
	return opnd;
}
boolean OPTREmpty(OperaterStack *op){
	return op->top==op->base;
}
boolean OPTRFull(OperaterStack *op){
	return (op->top-op->base==op->StackSize);
}
boolean OPNDEmpty(OperandStack *opnd){
	return opnd->top==opnd->base;
}
boolean OPNDFull(OperandStack *opnd){
	return (opnd->top-opnd->base==opnd->StackSize);
}
void OPTRPush(OperaterStack *op,char c){
	if(OPTRFull(op)){
		printf("错误：运算符栈已满，无法入栈！");
		return;
	}
	*(op->top++)=c;
	return;
}
void OPNDPush(OperandStack *opnd,int n){
	if(OPNDFull(opnd)){
		printf("错误：操作数栈已满，无法入栈！");
		return;
	}
	*(opnd->top++)=n;
	return;
}
char OPTRPop(OperaterStack *op){
	if(OPTREmpty(op)){
		return '\0';
	}
	return *(--op->top);
}
int OPNDPop(OperandStack *opnd){
	if(OPNDEmpty(opnd)){
		printf("操作数栈已空");
		exit(0);
	}
	return *(--opnd->top);
}
char GetOperaterTop(OperaterStack *op){
	if(OPTREmpty(op)){
		return '\0';
	}
	char c=*(op->top-1);
	return c;
}
int GetOperandTop(OperandStack *opnd){
	if(OPNDEmpty(opnd)){
		printf("操作数栈已空");
		exit(0);
	}
	int n=*(opnd->top-1);
	return n;
}
int Operate(int n,char c,int m){
	switch(c){
		case '+':return n+m;
		case '-':return n-m;
		case '*':return n*m;
		case '/':if(m==0){
                printf("错误：除数不能为零！");
                exit(0);
            	}
				return n/m;
		default:return 0;
	}
}
char Precede(char c1,char c2){
	//行为theta1，列为theta2
	char priority[7][7] = {
 //theta2: +    -    *    /    (    )    #
        { '>', '>', '<', '<', '<', '>', '>' }, // theta1: +
        { '>', '>', '<', '<', '<', '>', '>' }, // theta1: -
        { '>', '>', '>', '>', '<', '>', '>' }, // theta1: *
        { '>', '>', '>', '>', '<', '>', '>' }, // theta1: /
        { '<', '<', '<', '<', '<', '=', ' ' }, // theta1: (  注意：')'与'('相遇时为'='，此处空格不影响（题目假设无语法错误）
        { '>', '>', '>', '>', ' ', '>', '>' }, // theta1: )  此处空格表示无优先关系（题目假设无语法错误）
        { '<', '<', '<', '<', '<', ' ', '=' }  // theta1: #
    };
    int index1,index2;
    switch(c1){
    	case '+':index1=0;break;
    	case '-':index1=1;break;
    	case '*':index1=2;break;
    	case '/':index1=3;break;
    	case '(':index1=4;break;
    	case ')':index1=5;break;
    	case '#':index1=6;break;
    	default:return ' ';
	}
	switch(c2){
		case '+':index2=0;break;
		case '-':index2=1;break;
		case '*':index2=2;break;
		case '/':index2=3;break;
		case '(':index2=4;break;
		case ')':index2=5;break;
		case '#':index2=6;break;
		default:return ' ';
	}
	return priority[index1][index2];
}
int EvaluateExpression(){
	OperaterStack *op=InitOperaterStack();
	OperandStack *opnd=InitOperandStack();
	OPTRPush(op,'#');
	char ch,theta;//theta为当前栈顶运算符，ch为接下来可能会入栈的运算符 
	int n,m;
	ch=getchar();
	while(ch!='#'||GetOperaterTop(op)!='#'){
		while(ch==' '||ch=='\n'){
            ch=getchar();
        }
		if(isdigit(ch)){
            // 处理多位数字
            int num=0;
            while(isdigit(ch)){
                num=num*10+(ch-'0');
                ch=getchar();
            }
            OPNDPush(opnd,num);
        }
		else{
			switch(Precede(GetOperaterTop(op),ch)){//栈顶符号和输入符号比较 
				case '<':
						OPTRPush(op,ch);//入栈 
						ch=getchar();
						break;
				case '=':
						OPTRPop(op);//弹出左括号 
						ch=getchar();
						break;
				case '>':
						theta=OPTRPop(op);
						m=OPNDPop(opnd);//先进后出 
						n=OPNDPop(opnd); //n为左操作数
						OPNDPush(opnd,Operate(n,theta,m));
						break;
			}//switch
		}//else
	}//while
	int result = GetOperandTop(opnd);
	free(op->base); free(op);
	free(opnd->base); free(opnd);
	return result;
} 
int main(){
	printf("-----这是表达式求值的测试用程序-----\n");
	printf("注意：对于负数请使用0-数字\n");
	printf("请输入一串数学算式（以井号结束，且在英文半角状态下！）：");
	int result=EvaluateExpression();
	printf("表达式结果：%d",result); 
  return 0;
}

