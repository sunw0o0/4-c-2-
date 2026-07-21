#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

// 구조체
typedef struct 
{
    int x;
    int y;
} Point;

// 제곱근(sqrt) 함수
double sqrt(double n) 
{
    if (n <= 0) return 0;

    double x = n;
    // 오차가 매우 작아질 때까지 반복하여 근사값을 구함
    for (int i = 0; i < 20; i++) 
    {
        x = 0.5 * (x + n / x);
    }
    return x;
}

// 두 점 사이의 거리를 구하는 함수
double get_distance(Point p1, Point p2) 
{
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;

    // (dx * dx + dy * dy)의 제곱근을 sqrt로 계산
    return sqrt(dx * dx + dy * dy);
}

int main() 
{
    int n;
    printf("입력 : ");
    scanf("%d", &n); // 좌표 개수 입력받기

    // 입력받은 n만큼 Point 구조체 배열을 동적 할당
    Point* pts = (Point*)malloc(sizeof(Point) * n);

    if (pts == NULL) 
    {
        printf("메모리 할당 실패!\n");
        return 1;
    }

    // 좌표들 입력받기
    for (int i = 0; i < n; i++) 
    {
        scanf("%d %d", &pts[i].x, &pts[i].y);
    }

    int max_index = 0;       // 가장 멀리 떨어진 좌표의 인덱스
    double max_dist_sum = 0; // 가장 큰 거리 총합

    // 각 좌표마다 다른 좌표들과의 거리 합 구하기
    for (int i = 0; i < n; i++) 
    {
        double current_dist_sum = 0;

        for (int j = 0; j < n; j++) 
        {
            if (i != j) 
            { // 자기 자신과의 거리는 제외
                current_dist_sum += get_distance(pts[i], pts[j]);
            }
        }

        // 거리 총합이 기존 최대값보다 크면 갱신
        if (current_dist_sum > max_dist_sum) 
        {
            max_dist_sum = current_dist_sum;
            max_index = i;
        }
    }
    printf("\n출력 : 가장 거리가 먼 좌표는 (%d, %d)이며, 다른 좌표의 거리 총합은 약 %.1f입니다.\n",
        pts[max_index].x, pts[max_index].y, max_dist_sum);

    // 5. 동적 할당 해제
    free(pts);
    pts = NULL;
}