#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h> 

//구조체
typedef struct {
    char name[50]; // 물품 이름
    int price;
} Item;

// 포인터를 활용하는 문자열 비교 함수 
int strcmp(const char* s1, const char* s2) 
{
    while (*s1 != '\0' && *s1 == *s2) 
    {
        s1++;
        s2++;
    }
    return *s1 - *s2;
}

int main() 
{
    int n;
    printf("입력 : ");
    if (scanf("%d", &n) != 1) return 0; // 물품 개수 입력받기

    // 입력받은 개수(n)만큼 Item 구조체 배열 동적 할당
    Item* items = (Item*)malloc(sizeof(Item) * n);

    if (items == NULL) 
    {
        printf("메모리 할당 실패!\n");
        return 1;
    }

    // 물품 이름과 금액 입력받기
    for (int i = 0; i < n; i++) 
    {
        scanf("%s %d", items[i].name, &items[i].price);
    }

    // 금액 합계를 구할 물품 이름 1개 입력받기
    char search_name[50];
    scanf("%s", search_name);

    int total_price = 0; // 금액 합계를 저장할 변수

    // 동적 할당된 배열을 탐색하며 이름이 일치하는 물품의 금액을 누적
    for (int i = 0; i < n; i++) 
    {
        // 이름이 같으면 my_strcmp 결과가 0이 됩니다.
        if (strcmp(items[i].name, search_name) == 0) 
        {
            total_price += items[i].price;
        }
    }
    printf("\n출력 : %d\n", total_price);

    // 6. 메모리 해제
    free(items);
    items = NULL;
}