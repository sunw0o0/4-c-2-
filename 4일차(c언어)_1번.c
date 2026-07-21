#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

typedef struct 
{
    int grade;
    double score;
    char name[20];
} Student;

// *a와 *b를 서로 바꾸기 위해 아무것도 없는 temp를 이용하여 a를 temp에 대입한 후, 빈 a에 b를 대입, temp값을 b에 옮겨 a와 b를 서로 바꾼다.
void swap(Student* a, Student* b) 
{
    Student temp = *a;
    *a = *b;
    *b = temp;
}

int strcmp(const char* s1, const char* s2) 
{
    // 두 문자가 같고, 둘 다 문자열의 끝('\0')이 아닐 동안 포인터를 1칸씩 이동
    while (*s1 != '\0' && *s1 == *s2) 
    {
        s1++;
        s2++;
    }
    // 문자가 달라졌거나 끝에 도달했을 때 아스키 코드 차이값을 반환
    // (s1이 사전순으로 뒤에 있으면 양수, 앞에 있으면 음수, 같으면 0)
    return *s1 - *s2;
}

int main() 
{
    Student s[5];

    for (int i = 0; i < 5; i++) 
    {
        scanf("%d %lf %s", &s[i].grade, &s[i].score, s[i].name);
    }

    for (int i = 0; i < 5 - 1; i++) 
    {
        for (int j = i + 1; j < 5; j++) 
        {

            // 학년 기준 오름차순
            if (s[i].grade > s[j].grade) 
            {
                swap(&s[i], &s[j]);
            }
            else if (s[i].grade == s[j].grade) 
            {

                // 성적 기준 오름차순
                if (s[i].score > s[j].score) 
                {
                    swap(&s[i], &s[j]);
                }
                else if (s[i].score == s[j].score) 
                {

                    // 0보다 크면 s[i]가 사전순으로 뒤임
                    if (strcmp(s[i].name, s[j].name) > 0) 
                    {
                        swap(&s[i], &s[j]);
                    }
                }
            }

        }
    }

    printf("\n");

    for (int i = 0; i < 5; i++) 
    {
        printf("%d %.1f %s\n", s[i].grade, s[i].score, s[i].name);
    }

    return 0;
}