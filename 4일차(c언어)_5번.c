#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

void main() 
{
    char str[100];

    printf("입력 : ");
    // 공백을 포함한 한 줄 전체를 입력받기 위해 %[^\n] 사용
    scanf("%[^\n]s", str);

    // 포인터 p를 이용해 문자열의 끝('\0') 위치 찾기 및 문자열 길이를 계산
    char* p = str;
    int len = 0;
    while (*p != '\0') 
    {
        len++;
        p++;
    }

    // 포인터를 거꾸로 감소시키며 문장 거꾸로 출력.현재 p는 '\0'을 가리키고 있으므로 1칸 앞으로 이동
    p--;
    printf("\n출력 : ");
    for (int i = 0; i < len; i++) 
    {
        printf("%c", *p);
        p--; // 포인터를 왼쪽(앞쪽)으로 1칸씩 이동
    }
    printf("\n");

    // 포인터 탐색으로 최다 등장 문자 찾기
    int count[256] = { 0 }; // 모든 아스키코드 문자의 등장 횟수를 저장할 배열
    p = str; // 포인터를 다시 문자열의 시작 지점으로 이동

    while (*p != '\0') 
    {
        // 여기서는 모든 문자의 개수를 카운트
        unsigned char index = (unsigned char)*p;
        count[index]++;
        p++;
    }

    // 가장 많이 등장한 문자 찾기
    char max_char = ' ';
    int max_count = 0;

    for (int i = 0; i < 256; i++) {
        // 공백 문자는 최다 등장 문자에서 제외하려는 경우 i != ' ' 조건 활용
        if (i != ' ' && count[i] > max_count) {
            max_count = count[i];
            max_char = (char)i;
        }
    }

    printf("       최다등장문자 : %c\n", max_char);
}