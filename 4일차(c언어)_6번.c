#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

// 2차원 배열 출력 함수 포인터 사용
void print_matrix(int (*arr)[4], int rows, int cols) 
{
    int* p = (int*)arr; // 코드를 간결하게 나타내고자 1차원 포인터로 변환
    for (int i = 0; i < rows; i++) 
    {
        for (int j = 0; j < cols; j++) 
        {
            printf("%d", *(p + i * cols + j));
        }
        printf("\n");
    }
}

// 숫자를 패턴 배열에 배치하는 함수 포인터 사용
void update_pattern(int (*arr)[4], int rows, int cols, int inputs[], int count) 
{
    int* p = (int*)arr; // 2차원 배열의 시작 주소
    int total = rows * cols; // 총 칸 수 (12개)

    for (int i = 0; i < total; i++) 
    {
        // inputs 배열에 저장된 숫자들을 순환(%)하면서 채움
        *(p + i) = inputs[i % count];
    }
}

int main() {
    int arr[3][4]; // 3행 4열 배열
    int inputs[10]; // 입력받은 숫자들을 저장할 배열
    int count = 0; // 입력받은 숫자의 개수

    // 첫 번째 입력
    printf("input : ");
    scanf("%d", &inputs[count++]);

    update_pattern(arr, 3, 4, inputs, count);
    printf("\n");
    print_matrix(arr, 3, 4);

    // 두 번째 입력
    printf("\nnext input : ");
    scanf("%d", &inputs[count++]);

    update_pattern(arr, 3, 4, inputs, count);
    printf("\n");
    print_matrix(arr, 3, 4);

    // 세 번째 입력
    printf("\nnext input : ");
    scanf("%d", &inputs[count++]);

    update_pattern(arr, 3, 4, inputs, count);
    printf("\n");
    print_matrix(arr, 3, 4);
}