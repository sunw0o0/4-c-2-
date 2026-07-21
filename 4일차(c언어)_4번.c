#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

// 날짜 구조체
typedef struct 
{
    int year;
    int month;
    int day;
} Date;

// 시각 구조체
typedef struct 
{
    int hour;
    int minute;
    int second;
} Time;

// 중첩 구조체
typedef struct 
{
    Date date;
    Time time;
} DateTime;

// 몇 월인지에 따라 일수가 다르기 때문에 월별 일수를 조사한다
int days_in_month[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

// 날짜와 시각을 받아서 "총 초" 단위로 변환해 주는 함수
long long to_total_seconds(DateTime dt) 
{
    long long total_days = 0;

    // 년도를 일수로 변환 (1년 = 365일)
    total_days += (long long)dt.date.year * 365;

    // 이전 월들의 일수 합산
    for (int m = 1; m < dt.date.month; m++) 
    {
        total_days += days_in_month[m];
    }

    // 일수 합산
    total_days += dt.date.day;

    // 총 일수를 초 단위로 변환 + 시간, 분, 초 더하기 (1일 = 86400초, 1시간 = 3600초)
    long long total_sec = total_days * 86400LL;
    total_sec += dt.time.hour * 3600LL;
    total_sec += dt.time.minute * 60LL;
    total_sec += dt.time.second;

    return total_sec;
}
 void main() 
{
    DateTime dt1, dt2;

    printf("입력 : ");
    // 첫 번째 날짜/시각 입력
    scanf("%d %d %d %d %d %d",
        &dt1.date.year, &dt1.date.month, &dt1.date.day,
        &dt1.time.hour, &dt1.time.minute, &dt1.time.second);

    // 두 번째 날짜/시각 입력
    scanf("%d %d %d %d %d %d",
        &dt2.date.year, &dt2.date.month, &dt2.date.day,
        &dt2.time.hour, &dt2.time.minute, &dt2.time.second);

    // 두 시각을 각각 총 초로 변환
    long long sec1 = to_total_seconds(dt1);
    long long sec2 = to_total_seconds(dt2);

    // 두 시각의 차이 (절댓값)
    long long diff_sec = llabs(sec1 - sec2);

    // 차이 초를 시, 분, 초로 나눔
    long long hours = diff_sec / 3600;
    diff_sec %= 3600;

    long long minutes = diff_sec / 60;
    long long seconds = diff_sec % 60;

    printf("\n출력 : %lld시 %lld분 %lld초\n", hours, minutes, seconds);
}