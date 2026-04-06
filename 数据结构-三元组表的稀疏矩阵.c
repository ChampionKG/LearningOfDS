#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<string.h> 
#define MAXSIZE 100
#define error -1
typedef struct{
	int i,j;
	int data;
}Triple;
typedef struct{
	Triple data[MAXSIZE+1];
	int ColumnNumber,RowNumber;
	int counter;
}TSMatrix;
void SortTripleMatrix(TSMatrix *matrix) {
    if (matrix==NULL||matrix->counter<=1) return;
    for (int i=1;i<matrix->counter;i++) {
        int min_idx=i;
        for (int j=i+1;j<=matrix->counter;j++) {
            if (matrix->data[j].i<matrix->data[min_idx].i||(matrix->data[j].i==matrix->data[min_idx].i&&matrix->data[j].j<matrix->data[min_idx].j)) {
                min_idx=j;
            }
        }
        if (min_idx!=i) {
            Triple temp=matrix->data[i];
            matrix->data[i]=matrix->data[min_idx];
            matrix->data[min_idx]=temp;
        }
    }
}
TSMatrix* CreateMatrix(int row_nu,int col_nu){
	TSMatrix *matrix=(TSMatrix*)malloc(sizeof(TSMatrix));
	if(!matrix) exit(error);
	int row,column,elem;
	int count=1;
	scanf("%d %d %d",&row,&column,&elem);
	while(row>0&&column>0){
		matrix->data[count].i=row;
		matrix->data[count].j=column;
		matrix->data[count].data=elem;
		count++;
		scanf("%d %d %d",&row,&column,&elem);
	}
	matrix->ColumnNumber=col_nu;
	matrix->RowNumber=row_nu;
	matrix->counter=count-1;
	SortTripleMatrix(matrix);
	return matrix;
}
void PrintMatrix(TSMatrix *matrix){
	printf("i j data");
	printf("\n");
	for(int k=1;k<=matrix->counter;k++){
		printf("%d %d %d\n",matrix->data[k].i,matrix->data[k].j,matrix->data[k].data);
	}
}
TSMatrix* CopyMatrix(TSMatrix *source){
	TSMatrix *dest=(TSMatrix*)malloc(sizeof(TSMatrix));
	for(int k=1;k<=source->counter;k++){
		dest->data[k].i=source->data[k].i;
		dest->data[k].j=source->data[k].j;
		dest->data[k].data=source->data[k].data;
	}
	dest->ColumnNumber=source->ColumnNumber;
	dest->RowNumber=source->RowNumber;
	dest->counter=source->counter;
	return dest;
}
TSMatrix* AddMatrix(TSMatrix *A,TSMatrix *B){
	if (A->ColumnNumber != B->ColumnNumber || A->RowNumber != B->RowNumber) {
        return NULL;
    }
    TSMatrix *result = (TSMatrix*)malloc(sizeof(TSMatrix));
    if (!result) return NULL;
    int i = 1, j = 1, k = 1;
    while (i <= A->counter && j <= B->counter) {
        if (A->data[i].i < B->data[j].i) {
            // A的行更小，直接复制A
            result->data[k] = A->data[i];
            i++; k++;
        } else if (A->data[i].i > B->data[j].i) {
            // B的行更小，直接复制B
            result->data[k] = B->data[j];
            j++; k++;
        } else {
            // 行相同，比较列
            if (A->data[i].j < B->data[j].j) {
                result->data[k] = A->data[i];
                i++; k++;
            } else if (A->data[i].j > B->data[j].j) {
                result->data[k] = B->data[j];
                j++; k++;
            } else {
                // 行列都相同，相加
                result->data[k].i = A->data[i].i;
                result->data[k].j = A->data[i].j;
                result->data[k].data = A->data[i].data + B->data[j].data;
                i++; j++; k++;
            }
        }
    }
    while (i <= A->counter) {
        result->data[k++] = A->data[i++];
    }
    while (j <= B->counter) {
        result->data[k++] = B->data[j++];
    }
    result->counter = k - 1;
    result->RowNumber = A->RowNumber;
    result->ColumnNumber = A->ColumnNumber;
    return result;
}
TSMatrix* SubMatrix(TSMatrix *A,TSMatrix *B){//A-B,是A+(-B) 
	if (A == NULL || B == NULL || 
        A->ColumnNumber != B->ColumnNumber || 
        A->RowNumber != B->RowNumber) {
        printf("错误：矩阵维度不匹配，无法相减！\n");
        return NULL;
    }

    // 2. 初始化结果矩阵
    TSMatrix *result = (TSMatrix*)malloc(sizeof(TSMatrix));
    if (!result) {
        printf("错误：内存分配失败！\n");
        exit(error);
    }
    result->RowNumber = A->RowNumber;    // 结果矩阵行数 = A的行数
    result->ColumnNumber = A->ColumnNumber;  // 结果矩阵列数 = A的列数
    result->counter = 0;                 // 初始化非零元素个数

    // 3. 双指针遍历A和B的三元组（i遍历A，j遍历B，k记录结果）
    int i = 1, j = 1, k = 1;
    while (i <= A->counter && j <= B->counter) {
        Triple a = A->data[i];
        Triple b = B->data[j];
        // 情况1：A的元素行号更小 → 直接保留A的元素
        if (a.i < b.i) {
            result->data[k] = a;
            i++;
            k++;
        }
        // 情况2：B的元素行号更小 → 保留B元素的相反数（0 - B.data）
        else if (a.i > b.i) {
            result->data[k].i = b.i;
            result->data[k].j = b.j;
            result->data[k].data = -b.data;
            j++;
            k++;
        }
        // 情况3：行号相同 → 比较列号
        else {
            // 子情况3.1：A的元素列号更小 → 直接保留A的元素
            if (a.j < b.j) {
                result->data[k] = a;
                i++;
                k++;
            }
            // 子情况3.2：B的元素列号更小 → 保留B元素的相反数
            else if (a.j > b.j) {
                result->data[k].i = b.i;
                result->data[k].j = b.j;
                result->data[k].data = -b.data;
                j++;
                k++;
            }
            // 子情况3.3：行列号都相同 → 计算A.data - B.data
            else {
                int sub_val = a.data - b.data;
                // 仅保留非零结果（稀疏矩阵特性）
                if (sub_val != 0) {
                    result->data[k].i = a.i;
                    result->data[k].j = a.j;
                    result->data[k].data = sub_val;
                    k++;
                }
                i++;
                j++;
            }
        }
    }
    // 4. 处理A中剩余的元素（B已遍历完）
    while (i <= A->counter) {
        result->data[k] = A->data[i];
        i++;
        k++;
    }
    // 5. 处理B中剩余的元素（A已遍历完）→ 保留相反数
    while (j <= B->counter) {
        result->data[k].i = B->data[j].i;
        result->data[k].j = B->data[j].j;
        result->data[k].data = -B->data[j].data;
        j++;
        k++;
    }
    // 6. 最终结果矩阵的非零元素个数
    result->counter = k - 1;
    return result;
}
TSMatrix* MultiMatrix(TSMatrix *A, TSMatrix *B){
    if(A == NULL || B == NULL || A->ColumnNumber != B->RowNumber){
        printf("无法相乘：A列数≠B行数\n");
        return NULL;
    }
    TSMatrix *result=(TSMatrix*)malloc(sizeof(TSMatrix));
    if(!result) exit(error);
    result->RowNumber = A->RowNumber;
    result->ColumnNumber = B->ColumnNumber;
    result->counter = 0;
    // 3. 核心：用count_A/count_B遍历（指针式，高效）
    int count_result = 1;  // 结果矩阵的当前存储位置
    // 遍历结果矩阵的每一行（对应A的行）、每一列（对应B的列）
    for(int m=1; m<=A->RowNumber; m++){  // m：结果的行 = A的行
        for(int n=1; n<=B->ColumnNumber; n++){  // n：结果的列 = B的列
            int sum = 0;
            int count_A = 1;  // A的遍历指针（每次计算新的(m,n)都重置）
            int count_B = 1;  // B的遍历指针（每次计算新的(m,n)都重置）
            // 遍历A的第m行、B的第n列的所有非零元素，计算点积
            while(count_A <= A->counter && count_B <= B->counter){
                Triple a = A->data[count_A];
                Triple b = B->data[count_B];
                // 只处理A的第m行、B的第n列的元素
                if(a.i != m) {count_A++; continue;}  // A当前元素不是第m行，跳过
                if(b.j != n) {count_B++; continue;}  // B当前元素不是第n列，跳过
                // 核心匹配：A的列 = B的行 时相乘
                if(a.j == b.i){
                    sum += a.data * b.data;  // 累加乘积
                    count_A++;
                    count_B++;
                }
                else if(a.j < b.i){  // A的列更小，移动A的指针
                    count_A++;
                }
                else{  // B的行更小，移动B的指针
                    count_B++;
                }
            }
            // 4. 非零结果存入矩阵
            if(sum != 0){
                result->data[count_result].i = m;    // 行号
                result->data[count_result].j = n;    // 列号
                result->data[count_result].data = sum;  // 值
                result->counter++;  // 非零元素个数+1
                count_result++;     // 存储位置后移
            }
        }
    }
    return result;
}
TSMatrix* Simple_Transpose(TSMatrix *matrix){
	if(!matrix || matrix->counter == 0) return NULL;
    TSMatrix *reversed = (TSMatrix*)malloc(sizeof(TSMatrix));
    if(!reversed) exit(error);
    // 清空结构体，避免脏数据
    memset(reversed, 0, sizeof(TSMatrix));
    reversed->ColumnNumber = matrix->RowNumber;
    reversed->RowNumber = matrix->ColumnNumber;
    reversed->counter = matrix->counter;
    int q = 1;
    for(int column = 1; column <= matrix->ColumnNumber; column++){
        // 修正1：遍历到最后一个元素 p <= counter
        for(int p = 1; p <= matrix->counter; p++){
            if(matrix->data[p].j == column){
                reversed->data[q].i = matrix->data[p].j;
                reversed->data[q].j = matrix->data[p].i;
                reversed->data[q].data = matrix->data[p].data;
                q++;
            }
        }
    }
    SortTripleMatrix(reversed);
	return reversed;
}
/*void test(){
	int row_nu,col_nu;
	scanf("%d %d",&row_nu,&col_nu);
	TSMatrix *A=CreateMatrix(row_nu,col_nu);
	for(int k=1;k<=5;k++){
		printf("%d %d %d\n",A->data[k].i,A->data[k].j,A->data[k].data);
}
}*/
int main(){
	printf("-----这是三元组表示的稀疏矩阵的测试用程序-----\n");
	printf("请分别输入第一个矩阵的行数和列数:");
	int row_A,column_A;
	scanf("%d %d",&row_A,&column_A);
	printf("请依次输入这个矩阵的每个元素的行下标，列下标以及元素值：\n");
	TSMatrix *A=CreateMatrix(row_A,column_A);
	printf("请分别输入第二个矩阵的行数和列数：");
	int row_B,column_B;
	scanf("%d %d",&row_B,&column_B);
	printf("请依次输入这个矩阵的每个元素的行下标，列下标以及元素值：\n");
	TSMatrix *B=CreateMatrix(row_B,column_B);
 	printf("矩阵A如下,其总元素个数为%d\n",A->counter);
 	PrintMatrix(A);
 	printf("矩阵B如下,其总元素个数为%d\n",B->counter);
 	PrintMatrix(B);
 	printf("两个矩阵相加得到的矩阵如下（若行列数不相等，则此步略）：\n");
 	TSMatrix *Add_Sum=AddMatrix(A,B);
 	PrintMatrix(Add_Sum);
 	printf("两个矩阵相减得到的矩阵如下（若行列数不相等，则此步略）：\n");
 	TSMatrix *Sub=SubMatrix(A,B);
 	PrintMatrix(Sub);
 	printf("两个矩阵相乘得到的矩阵如下（若第一个矩阵列数与第二个的行数不相等，则此步略）：\n");
 	TSMatrix *Multi=MultiMatrix(A,B);
	PrintMatrix(Multi);
	printf("第一个矩阵转置的结果如下：\n");
	TSMatrix *TP=Simple_Transpose(A);
	PrintMatrix(TP); 
  return 0;
}

