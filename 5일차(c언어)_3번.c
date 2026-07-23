#define _CRT_SECURE_NO_WARNINGS
#include <stdlib.h>
#include <stdio.h>

void arr_ij(int* sizeRow, int* sizeCol, int** pArr);
void print(int* row, int* col, int** pArr);

int main()
{
	int** arr = NULL;
	int row, col, sizeRow, sizeCol;

	printf("열의 수를 입력하세요:");
	scanf("%d", &sizeCol);
	printf("행의 수를 입력하세요:");
	scanf("%d", &sizeRow);

	row = sizeRow;
	col = sizeCol;

	//arr 변수가 이중 포인터로 선언되어 있기에 malloc으로 동적 할당을 할 때, int**을 사용한다
	arr = (int**)malloc(sizeof(int*) * row);
	for (int i = 0; i < row; i++)
	{
		arr[i] = (int*)malloc(sizeof(int) * col);
	}
		
	//arr은 main함수 안에서 존재하는 진짜 변수이고, pArr은 함수 정의문에서 사용할 매개 변수이므로 main함수 안에서는 arr을 사용한다
	arr_ij(&sizeRow, &sizeCol, arr);
	print(&row, &col, arr);

	//이중 포인터로 동적할당을 받았기 떄문에 해제도 2번 한다. 이때 할당할 때, arr하고 arr[i]순으로 할당하였기에 arr[i]해제하고 arr순서로 해제해야한다.
	for (int i = 0; i < row;i++)
	{
		free(arr[i]); //동적 메모리 해제
	}
	free(arr); //2차원 포인터 해제

	return 0;
}

void arr_ij(int* sizeRow, int* sizeCol, int** pArr)
{
	int num = 1;
	int top = 0;
	int bottom = *sizeRow - 1;
	int left = 0;
	int right = *sizeCol - 1;

	while(top <= bottom && left <= right)
	{
		//1~10까지 왼쪽에서 오른쪽으로 진행한 후, 아래로 내려감.
		for (int j = left; j <= right; j++)
		{
			pArr[top][j] = num++;
		}
		top++;
		//위에서 아래로 진행하기에 열은 고정하고 행만 1씩 증가하도록 한다.
		for (int i = top; i <= bottom; i++)
		{
			pArr[i][right] = num++;
		}
		right--;
		if (top <= bottom)
		{
			//오른쪽에서 왼쪽으로 진행하기에 열이 1씩 감소하도록 한다.
			for (int j = right; j >= left; j--)
			{
				pArr[bottom][j] = num++;
			}
			bottom--;
		}
		if (left <= right)
		{
			//아래에서 위로 진행하기에 행이 위로 올라가도록 한다.
			for (int i = bottom; i >= top; i--)
			{
				pArr[i][left] = num++;
			}
			left++;
		}
	}
}
void print(int* row, int* col, int** pArr)
{
	for (int i = 0; i < *row; i++)
	{
		for (int j = 0; j < *col; j++)
		{
			printf("%4d", pArr[i][j]);
		}
		printf("\n");
	}
}