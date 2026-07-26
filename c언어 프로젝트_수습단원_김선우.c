#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <time.h>

int gameend = 0;
int score = 50;
int combo = 0;
const char* targetSymbol = "☆";

int exception(int row, int col);
int isHitZoneCol(int row, int col);
void 타이밍결과(const char* text);
void 점수판(void);
void combo_display(void);
int easyClear = 0;    // ◇ 다이아 해금용
int normalClear = 0;  // ♡ 하트 해금용
int hardClear = 0;    // ♧ 클로버 해금용

typedef struct 
{
    int col;        // 현재 위치 (열)
    char isBomb;    // 0: 별, 1: 폭탄
    char judged;    // 0: 미판정, 1: 판정완료
} Note;

//큐 자료구조 정의
typedef struct 
{
    Note data[5];  // 노트를 담을 배열
    int front;     // 맨 앞 노트의 위치 (pop 할 위치)
    int rear;      // 맨 뒤 노트의 위치 (push 할 위치)
    int count;     // 현재 큐에 들어있는 노트 개수
} Queue;

void cursor(int x, int y)
{
    // 화면에 좌표값 준비
    COORD pos = { (SHORT)x, (SHORT)y };
    // 윈도우에 명령 내려서 커서 이동
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

// 마우스 입력 세팅
HANDLE mouse()
{
    HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode;
    GetConsoleMode(hInput, &mode);
    // ENABLE_EXTENDED_FLAGS를 반드시 같이 켜야 QuickEdit이 실제로 꺼짐
    SetConsoleMode(hInput, (mode | ENABLE_MOUSE_INPUT | ENABLE_EXTENDED_FLAGS) & ~ENABLE_QUICK_EDIT_MODE);
    return hInput;
}

//시작화면 함수
void start_screen()
{
    // 화면 깨끗이 지우기
    system("cls");

    cursor(10, 3);
    printf("========================================================");
    cursor(10, 4);
    printf("                       리듬 게임                     ");
    cursor(10, 5);
    printf("========================================================");

    cursor(10, 8);
    printf("  [ 1. EASY (쉬움) ]");

    cursor(10, 11);
    printf("  [ 2. NORMAL (중간) ]");

    cursor(10, 14);
    printf("  [ 3. HARD (어려움) ]");

    cursor(10, 17);
    printf("  [ 4. EXTREME (익스트림) ]");

    cursor(10, 20);
    printf("  [ 5. SHOP (스킨 상점) ]");

    cursor(10, 23);
    printf("원하는 난이도 글씨나 버튼을 마우스로 좌클릭 하세요 ");
}

//스킨 해금 상점 함수
void shop_screen(HANDLE hInput)
{
    system("cls");
    //마우스 모드 재설정. 이 코드가 상점에서 마우스를 동작하도록 함
    hInput = mouse();

    cursor(10, 3);
    printf("========================================================");
    cursor(10, 4);
    printf("                     ★ 스킨 상점 ★                    ");
    cursor(10, 5);
    printf("========================================================");

    cursor(10, 7);
    printf("  현재 착용 중인 스킨: [ %s ]", targetSymbol);

    // 1. 기본 스킨
    cursor(10, 10);
    printf("  [ 1. 기본 별   : ☆ ] (기본 제공)");

    // 2. 다이아 스킨 (EASY 클리어 필요)
    cursor(10, 12);
    if (easyClear)
        printf("  [ 2. 다이아   : ◇ ] [해금됨]");
    else
        printf("  [ 2. 다이아   : X ] (EASY 클리어 필요)");

    // 3. 하트 스킨 (NORMAL 클리어 필요)
    cursor(10, 14);
    if (normalClear)
        printf("  [ 3. 하 트   : ♡ ] [해금됨]");
    else
        printf("  [ 3. 하 트   : X ] (NORMAL 클리어 필요)");

    // 4. 클로버 스킨 (HARD 클리어 필요)
    cursor(10, 16);
    if (hardClear)
        printf("  [ 4. 클로버   : ♧ ] [해금됨]");
    else
        printf("  [ 4. 클로버   : X ] (HARD 클리어 필요)");

    cursor(10, 19);
    printf("  [ 5. 메인으로 돌아가기 ]");

    INPUT_RECORD record;
    DWORD count;

    while (1)
    {
        ReadConsoleInput(hInput, &record, 1, &count);

        if (record.EventType == MOUSE_EVENT)
        {
            MOUSE_EVENT_RECORD mEvent = record.Event.MouseEvent;

            if (mEvent.dwEventFlags == 0 && (mEvent.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED))
            {
                int mouseX = mEvent.dwMousePosition.X;
                int mouseY = mEvent.dwMousePosition.Y;

                // 1. 기본 별 클릭 (Y: 10)
                if (mouseY == 10 && mouseX >= 10 && mouseX <= 35)
                {
                    targetSymbol = "☆";
                    break;
                }
                // 2. 다이아 클릭 (Y: 12)
                else if (mouseY == 12 && mouseX >= 10 && mouseX <= 35)
                {
                    if (easyClear) 
                    {
                        targetSymbol = "◇";
                        break;
                    }
                }
                // 3. 하트 클릭 (Y: 14)
                else if (mouseY == 14 && mouseX >= 10 && mouseX <= 35)
                {
                    if (normalClear) 
                    {
                        targetSymbol = "♡";
                        break;
                    }
                }
                // 4. 클로버 클릭 (Y: 16)
                else if (mouseY == 16 && mouseX >= 10 && mouseX <= 35)
                {
                    if (hardClear) 
                    {
                        targetSymbol = "♧";
                        break;
                    }
                }
                // 5. 돌아가기 클릭 (Y: 19)
                else if (mouseY == 19 && mouseX >= 10 && mouseX <= 35)
                {
                    break;
                }
            }
        }
    }
}

// 큐 초기화
void initQueue(Queue* q) 
{
    q->front = 0;
    q->rear = 0;
    q->count = 0;
}

// 큐에 노트 넣기 (Push / Enqueue)
void pushQueue(Queue* q, Note item) 
{
    if (q->count < 5) 
    {
        q->data[q->rear] = item;
        q->rear = (q->rear + 1) % 5; // 원형 큐 방식
        q->count++;
    }
}

// 큐의 맨 앞 노트 제거하기 (Pop / Dequeue)
void popQueue(Queue* q) 
{
    if (q->count > 0) 
    {
        q->front = (q->front + 1) % 5;
        q->count--;
    }
}

//무작위로 별 날라가게하는 함수
void random(int noteSpeed, int allowBomb, int difficulty)
{
    int y = 9;
    int hitZone = 3;

    int noteCount = (rand() % 5) + 1;

    Queue noteQ;
    initQueue(&noteQ);

    int col = 13;
    for (int i = 0; i < noteCount; i++)
    {
        Note newNote;
        newNote.col = col;
        newNote.judged = 0;
        newNote.isBomb = (allowBomb && (rand() % 4 == 0)) ? 1 : 0;
        pushQueue(&noteQ, newNote);

        col += 1 + (rand() % 3);
    }

    GetAsyncKeyState(VK_SPACE);

    while (noteQ.count > 0)
    {
        // 1) 큐에 있는 모든 노트를 그리고 한 칸씩 이동
        for (int i = 0; i < noteQ.count; i++)
        {
            int idx = (noteQ.front + i) % 5;
            Note* n = &noteQ.data[idx];

            if (n->col >= 1 && n->col <= 13)
            {
                cursor(n->col * 2, y);

                if (difficulty == 4 && score >= 250 && n->col >= 6 && n->col <= 10)
                    printf("▒▒");
                else if (isHitZoneCol(y, n->col))
                    printf("%s", targetSymbol);
                else if (exception(y, n->col))
                    printf("□");
                else
                    printf("  ");
            }

            n->col--;

            if (n->col >= 1 && n->col <= 13)
            {
                cursor(n->col * 2, y);

                if (difficulty == 4 && score >= 250 && n->col >= 6 && n->col <= 10)
                    printf("▒▒");
                else if (n->isBomb)
                    printf("X");
                else
                    printf("★");

                if (exception(y, n->col))
                    Beep(1046, 80);
            }
        }

        // 2) 맨 앞 노트가 판정선을 그냥 지나쳤는지 확인 (놓침)
        if (noteQ.count > 0)
        {
            Note* head = &noteQ.data[noteQ.front];

            if (head->col < hitZone)
            {
                cursor(head->col * 2, y);

                if (isHitZoneCol(y, head->col))
                    printf("%s", targetSymbol);
                else if (exception(y, head->col))
                    printf("□");
                else
                    printf("  ");

                if (!head->isBomb)
                {
                    score -= 10;
                    combo = 0;
                    타이밍결과("         BAD");
                    점수판();
                    combo_display();

                    if (score <= 0) { gameend = 1; return; }
                }

                popQueue(&noteQ);
            }
        }

        Sleep(noteSpeed);

        int spacePressed = GetAsyncKeyState(VK_SPACE) & 1;

        if (spacePressed)
        {
            if (noteQ.count > 0 && isHitZoneCol(y, noteQ.data[noteQ.front].col))
            {
                Note* head = &noteQ.data[noteQ.front];

                if (head->isBomb)
                {
                    cursor(head->col * 2, y);
                    printf("%s", targetSymbol);
                    Beep(200, 150);

                    score -= 40;
                    combo = 0;
                    타이밍결과("      BOMB! BAD");
                    점수판();
                    combo_display();

                    popQueue(&noteQ);

                    if (score <= 0) { gameend = 1; return; }
                }
                else
                {
                    cursor(head->col * 2, y);
                    printf("%s", targetSymbol);
                    Beep(1500, 80);

                    combo++;
                    score += (combo >= 3) ? 40 : 20;

                    타이밍결과("         GOOD");
                    점수판();
                    combo_display();

                    popQueue(&noteQ);

                    if (score >= 500) { gameend = 2; return; }
                }
            }
            else
            {
                score -= 20;
                combo = 0;
                타이밍결과("         BAD");
                점수판();
                combo_display();

                if (score <= 0) { gameend = 1; return; }
            }
        }
    }
}

void 점수판()
{
    cursor(32, 3);
    printf("SCORE : %d      \n", score);
}

// 맵 배열 정의 (1: 벽, 0: 빈 공간)
int stage[11][15] = 
{
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 1, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
};

// GOOD/BAD 표시용 박스 (맵 아래에 그릴 것)
int msgBox[5][15] = 
{
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 },
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
};

int msgBoxStartRow = 11; // 맵(0~9행) 바로 아래 시작 지점

// 박스 테두리를 한 번만 그림
void message_box()
{
    for (int i = 0; i < 5; i++)
    {
        cursor(0, msgBoxStartRow + i);
        for (int j = 0; j < 15; j++)
        {
            printf(msgBox[i][j] == 1 ? "■" : "  ");
        }
    }
}

// 콤보 표시: 3콤보 이상일 때만 보임
void combo_display()
{
    cursor(32, 4); // SCORE(row 3) 바로 아래 줄

    if (combo >= 3)
        printf("COMBO x%d      ", combo);
    else
        printf("                "); // 콤보 아닐 땐 그 줄을 비움
}

void game_end(const char* text)
{
    system("cls");
    cursor(10, 8);
    printf("========================================");
    cursor(10, 9);
    printf("           %s", text);
    cursor(10, 10);
    printf("========================================");
    cursor(10, 12);
    printf("최종 점수: %d", score);

    cursor(10, 15);
    printf("  [ 1. 다시하기 ]");
    cursor(10, 18);
    printf("  [ 2. 종료하기 ]");
}

// 박스 안에 GOOD/BAD 텍스트를 표시 (가운데 줄에 출력)
void 타이밍결과(const char* text)
{
    int textRow = msgBoxStartRow + 2; // 박스의 가운데 줄

    // 이전 내용 지우기 (안쪽 칸: col 1~13, 총 13칸 → 문자 2배 폭 고려)
    cursor(2, textRow);
    printf("                        "); // 넉넉하게 공백으로 덮어씀

    // 텍스트 출력
    cursor(4, textRow);
    printf("%s", text);
}

// 특정 열(col)이 특수 칸(2)인지 확인하는 함수
int exception(int row, int col)
{
    if (col < 0 || col > 14) return 0;
    return stage[row][col] == 2;
}

// 특정 열(col)이 목표 판정 칸(3)인지 확인
int isHitZoneCol(int row, int col)
{
    if (col < 0 || col > 14) return 0;
    return stage[row][col] == 3;
}

//맵 함수
void map_function()
{
    //난이도 선택 화면을 지우고 맵을 새로 그림
    system("cls");

    // 맵 그리기
    for (int i = 0; i < 11; i++)
    {
        for (int j = 0; j < 15; j++)
        {
            // stage[i][j] 값이 1이면 벽, 아니면 공백 출력
            if (stage[i][j] == 1)
                printf("■");

            else if (stage[i][j] == 2)
                printf("□");

            else if (stage[i][j] == 3)
                printf("%s", targetSymbol);

            else
                printf("  ");
        }
        printf("\n");
    }
}

void star()
{
    //1, 1, 1, .....바로 위에 줄
    int y = 9;

    for (int col = 13; col >= 1; col--)
    {
        int x = col * 2;

        cursor(x, y);
        printf("★");

        Sleep(100);

        cursor(x, y);
        printf("  ");
    }
}

int main()
{
    srand((unsigned int)time(NULL));

    SetConsoleTitleA("BEAT GAME");

    INPUT_RECORD record;
    DWORD count;

    HANDLE hInput;

restart:  // 재시작 시 여기로 되돌아옴

    // 상태 초기화 (재시작 대비)
    score = 50;
    combo = 0;
    gameend = 0;

    start_screen();

    hInput = mouse();

    int selectedDifficulty = 0;

    while (1)
    {
        ReadConsoleInput(hInput, &record, 1, &count);

        if (record.EventType == MOUSE_EVENT)
        {
            MOUSE_EVENT_RECORD mEvent = record.Event.MouseEvent;

            if (mEvent.dwEventFlags == 0 && (mEvent.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED))
            {
                int mouseX = mEvent.dwMousePosition.X;
                int mouseY = mEvent.dwMousePosition.Y;

                if (mouseY == 8 && mouseX >= 10 && mouseX <= 30)
                {
                    selectedDifficulty = 1;
                    break;
                }
                else if (mouseY == 11 && mouseX >= 10 && mouseX <= 32)
                {
                    selectedDifficulty = 2;
                    break;
                }
                else if (mouseY == 14 && mouseX >= 10 && mouseX <= 30)
                {
                    selectedDifficulty = 3;
                    break;
                }
                else if (mouseY == 17 && mouseX >= 10 && mouseX <= 33)
                {
                    selectedDifficulty = 4;
                    break;
                }
                else if (mouseY == 20 && mouseX >= 10 && mouseX <= 30) 
                {
                    shop_screen(hInput);   // 상점 화면 진입
                    goto restart;          // 상점에서 나오면 시작 화면으로 복귀
                }
            }
        }
    }

    system("cls");
    cursor(10, 5);

    if (selectedDifficulty == 1)
    {
        printf("EASY 난이도가 선택되었습니다! 게임을 시작합니다...\n");
    }

    else if (selectedDifficulty == 2)
    {
        printf("NORMAL 난이도가 선택되었습니다! 게임을 시작합니다...\n");
    }

    else if (selectedDifficulty == 3)
    {
        printf("HARD 난이도가 선택되었습니다! 집중해주세요!\n");
    }

    else if (selectedDifficulty == 4)
    {
        printf("EXTREME 난이도가 선택되었습니다! 집중해주세요!\n");
    }

    Sleep(2000);

    map_function();
    message_box();
    점수판();
    combo_display();

    int min, max;
    int noteSpeed;
    int allowBomb;

    if (selectedDifficulty == 1)
    {
        noteSpeed = 200;
        min = 700;
        max = 1300;
        allowBomb = 0;
    }
    else if (selectedDifficulty == 2)
    {
        noteSpeed = 130;
        min = 400;
        max = 1000;
        allowBomb = 1;
    }
    else if (selectedDifficulty == 3)
    {
        noteSpeed = 60;
        min = 200;
        max = 600;
        allowBomb = 1;
    }

    else if (selectedDifficulty == 4)
    {
        noteSpeed = 130;
        min = 400;
        max = 1000;
        allowBomb = 1;
    }

    while (1)
    {
        random(noteSpeed, allowBomb, selectedDifficulty);

        if (gameend != 0)
            break;

        int interval = min + (rand() % (max - min + 1));
        Sleep(interval);
    }

    if (gameend == 1)
    {
        game_end("GAME OVER");
    }

    else if (gameend == 2)
    {
        game_end("CLEAR!");

        if (selectedDifficulty == 1) easyClear = 1;      // EASY 클리어 -> ◇ 해금
        else if (selectedDifficulty == 2) normalClear = 1; // NORMAL 클리어 -> ♡ 해금
        else if (selectedDifficulty == 3) hardClear = 1;   // HARD 클리어 -> ♧ 해금
    }

    //마우스 모드 다시 키기
    hInput = mouse();

    //결과 화면에서 "다시하기" / "종료하기" 클릭 대기
    while (1)
    {
        ReadConsoleInput(hInput, &record, 1, &count);

        if (record.EventType == MOUSE_EVENT)
        {
            MOUSE_EVENT_RECORD mEvent = record.Event.MouseEvent;

            if (mEvent.dwEventFlags == 0 && (mEvent.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED))
            {
                int mouseX = mEvent.dwMousePosition.X;
                int mouseY = mEvent.dwMousePosition.Y;

                // "다시하기" 클릭
                if (mouseY == 15 && mouseX >= 10 && mouseX <= 30)
                {
                    goto restart;
                }
                // "종료하기" 클릭
                else if (mouseY == 18 && mouseX >= 10 && mouseX <= 30)
                {
                    return 0;
                }
            }
        }
    }

    return 0;
}