#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

// 노드 구조체
typedef struct _Node 
{
    int data;
    struct _Node* next;
} Node;

// 연결 리스트 구조체
typedef struct _LinkedList 
{
    Node* head;
    Node* tail;
    int size;
} LinkedList;

// 리스트 초기화
void init(LinkedList* l) 
{
    (*l).head = NULL; // 처음에는 노드가 없으므로 head를 NULL로 설정
    (*l).tail = NULL; // 처음에는 노드가 없으므로 tail을 NULL로 설정
    (*l).size = 0;
}

// 맨 뒤에 추가
void insert_back(LinkedList* l, int data) 
{
    Node* n = (Node*)malloc(sizeof(Node));
    (*n).data = data; // 데이터 저장
    (*n).next = NULL; // 다음 노드는 아직 없으므로 NULL

    if ((*l).head == NULL) 
    {
        (*l).head = n;
        (*l).tail = n;
    }
    else 
    {
        (*(*l).tail).next = n;
        (*l).tail = n;
    }
    (*l).size++; // 노드 개수 1 증가
}

// 맨 앞에 추가
void insert_first(LinkedList* l, int data) 
{
    Node* n = (Node*)malloc(sizeof(Node));
    (*n).data = data;
    (*n).next = (*l).head; // 새 노드의 next를 기존 head로 지정

    (*l).head = n;
    if ((*l).tail == NULL) 
    {
        (*l).tail = n;
    }
    (*l).size++;
}

// 중간 위치(index)에 추가
void insert(LinkedList* l, int idx, int data) 
{
    if (idx <= 0) 
    { 
        insert_first(l, data); return; 
    }
    if (idx >= (*l).size) 
    { 
        insert_back(l, data); return; 
    }

    Node* n = (Node*)malloc(sizeof(Node));
    (*n).data = data;

    Node* p = (*l).head;
    for (int i = 0; i < idx - 1; i++) 
    {
        p = (*p).next;
    }

    (*n).next = (*p).next;
    (*p).next = n;
    (*l).size++;
}

// 맨 앞 노드 삭제
void delete_first(LinkedList* l) 
{
    if ((*l).head == NULL) return;

    Node* t = (*l).head; // 삭제할 기존 head 노드 임시 저장
    (*l).head = (*(*l).head).next;
    free(t); // 메모리 해제

    if ((*l).head == NULL) 
    {
        (*l).tail = NULL;
    }
    (*l).size--;
}

// 맨 뒤 노드 삭제
void delete_back(LinkedList* l) 
{
    if ((*l).head == NULL) return;

    if ((*l).head == (*l).tail) 
    {
        free((*l).head);
        init(l);
        return;
    }

    Node* p = (*l).head;
    while ((*p).next != (*l).tail) 
    {
        p = (*p).next;
    }

    free((*l).tail);
    (*l).tail = p;
    (*(*l).tail).next = NULL;
    (*l).size--;
}

// 조건별 삭제 (is_index: 1이면 인덱스 기준, 0이면 값 기준)
void delete_node(LinkedList* l, int val_or_idx, int is_index) 
{
    if ((*l).head == NULL) return;
    if (is_index && val_or_idx == 0) 
    { 
        delete_first(l); return; 
    }

    Node* p = (*l).head;
    Node* t = NULL;
    int cur_idx = 0;

    while ((*p).next != NULL) 
    {
        // 인덱스가 일치하거나 값이 일치하는 경우 탐색
        if ((is_index && cur_idx + 1 == val_or_idx) || (!is_index && (*(*p).next).data == val_or_idx)) {
            t = (*p).next; // 삭제할 대상 노드
            (*p).next = (*t).next; // 삭제 대상을 건너뛰어 연결
            if (t == (*l).tail) (*l).tail = p;
            free(t); // 메모리 해제
            (*l).size--;
            return;
        }
        p = (*p).next;
        cur_idx++;
    }
}

// 요소 찾기 (is_index: 1이면 index로 data반환, 0이면 data로 index반환)
int get_entry(LinkedList* l, int val_or_idx, int is_index) 
{
    Node* p = (*l).head;
    int idx = 0;

    while (p != NULL) 
    {
        if (is_index && idx == val_or_idx) return (*p).data; // 인덱스로 데이터 찾기
        if (!is_index && (*p).data == val_or_idx) return idx; // 데이터로 인덱스 찾기
        p = (*p).next;
        idx++;
    }
    return -1; // 못 찾을 시 -1 반환
}

// 길이 반환
int get_length(LinkedList* l) 
{
    return (*l).size;
}

// 리스트 출력
void print_list(LinkedList* l) 
{
    for (Node* p = (*l).head; p != NULL; p = (*p).next) 
    {
        printf("%d -> ", (*p).data);
    }
    printf("NULL (길이: %d)\n", (*l).size);
}

// 리스트 역순 변환
void reverse(LinkedList* l) 
{
    Node* prev = NULL;
    Node* cur = (*l).head;
    Node* next = NULL;

    (*l).tail = (*l).head;

    while (cur != NULL) 
    {
        next = (*cur).next;
        (*cur).next = prev;
        prev = cur;
        cur = next;
    }

    (*l).head = prev;
}

int main() 
{
    LinkedList l;
    init(&l);

    // 1. 추가 테스트
    insert_back(&l, 100);
    insert_back(&l, 200);
    insert_back(&l, 300);
    insert(&l, 1, 150); // 1번 인덱스에 150 추가
    print_list(&l);     // 100 -> 150 -> 200 -> 300 -> NULL

    // 2. 탐색 테스트
    printf("Index 2의 데이터: %d\n", get_entry(&l, 2, 1)); // 200
    printf("Data 300의 인덱스: %d\n", get_entry(&l, 300, 0)); // 3

    // 3. 역순 테스트
    reverse(&l);
    print_list(&l);     // 300 -> 200 -> 150 -> 100 -> NULL

    // 4. 삭제 테스트
    delete_node(&l, 200, 0); // 값 200 삭제
    print_list(&l);
}