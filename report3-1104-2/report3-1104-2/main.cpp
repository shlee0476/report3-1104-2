#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h> // rand(), srand() 사용
#include <time.h>   // time() 사용

#define MAX_ATTEMPTS 10 // 최대 시도 횟수
#define MIN_RANGE 1     // 최소 범위
#define MAX_RANGE 100   // 최대 범위

// ------------------- 함수 선언 -------------------
// 1. 목표 숫자를 무작위로 생성하는 함수
int generate_target_number(int min, int max);

// 2. 게임 플레이를 진행하는 함수
void play_game(int target);
// -----------------------------------------------

int main() {
    int target_number;

    // 난수 생성기 초기화: 현재 시간을 시드로 사용하여 매번 다른 무작위 수열 생성
    srand(time(NULL));

    printf("****************************************\n");
    printf("숫자 맞히기 게임 (UP/DOWN) \n");
    printf("****************************************\n");
    printf("저는 %d부터 %d 사이의 숫자를 생각했습니다.\n", MIN_RANGE, MAX_RANGE);
    printf("최대 %d번 안에 맞춰보세요!\n\n", MAX_ATTEMPTS);

    // 목표 숫자 생성 (함수 사용)
    target_number = generate_target_number(MIN_RANGE, MAX_RANGE);

    // 게임 시작 (함수 사용)
    play_game(target_number);

    return 0;
}

// 1. 목표 숫자를 무작위로 생성하는 함수 정의
int generate_target_number(int min, int max) {
    // rand() % (max - min + 1) + min 공식으로 범위 내의 난수 생성
    return (rand() % (max - min + 1)) + min;
}

// 2. 게임 플레이를 진행하는 함수 정의
void play_game(int target) {
    int guess; // 사용자의 추측값
    int attempts; // 시도 횟수

    // **반복문 (for) 사용**: 최대 시도 횟수만큼 반복
    for (attempts = 1; attempts <= MAX_ATTEMPTS; attempts++) {
        printf("--- %d번째 시도 ---\n", attempts);
        printf("숫자를 입력하세요 (%d ~ %d): ", MIN_RANGE, MAX_RANGE);

        // 입력값 검증을 위한 반복문 (입력이 유효할 때까지 반복)
        do {
            if (scanf("%d", &guess) != 1) {
                printf("유효하지 않은 입력입니다. 정수를 다시 입력하세요: ");
                // 입력 버퍼 비우기 (잘못된 문자열 입력 시 무한 루프 방지)
                while (getchar() != '\n');
            }
            else {
                break; // 유효한 정수 입력 시 do-while 탈출
            }
        } while (1); // **반복문 (do-while) 사용**

        // **선택문 (if-else if-else) 사용**: 추측값과 목표값 비교 및 힌트 제공
        if (guess < target) {
            printf(" UP! 더 큰 숫자를 입력하세요.\n\n");
        }
        else if (guess > target) {
            printf(" DOWN! 더 작은 숫자를 입력하세요.\n\n");
        }
        else {
            // 정답을 맞춘 경우 (반복문 즉시 종료)
            printf("\n 축하합니다! %d번 만에 정답(%d)을 맞추셨습니다!\n", attempts, target);
            return; // 함수를 즉시 종료하여 게임 끝
        }
    }

    // 반복문이 끝날 때까지 정답을 못 맞춘 경우
    printf("\n 실패! %d번 안에 정답을 맞추지 못했습니다.\n", MAX_ATTEMPTS);
    printf("정답은 바로 %d였습니다.\n", target);
}