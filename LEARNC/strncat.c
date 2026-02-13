/*
  strncat - 앞 n글자만 붙이는 문자열 연결 함수
  #include <string.h>
  char *strncat(char *dest, const char *src, size_t n);
*/

#include <stdio.h>
#include <string.h>

/*
  매개변수:
  - dest: 결과가 저장될 문자열 버퍼 (충분한 크기 필요, '\0' 뒤에 붙음)
  - src:  붙일 문자열
  - n:    src에서 최대 몇 글자까지 붙일지

  반환값: dest 포인터

  동작:
  - dest의 끝('\0' 위치)부터 src의 문자를 최대 n개 복사한 뒤 맨 끝에 '\0' 추가
  - src가 n글자보다 짧으면 src 끝까지만 붙이고 '\0'으로 종료
  - dest 버퍼 크기가 (기존 길이 + n + 1) 이상이어야 안전
*/

int main(void) {
  char buf[32];

  /* 예제 1: 정확히 n글자만 붙이기 */
  strcpy(buf, "Hello");
  strncat(buf, " World!!!", 6);   /* " World" 만 붙임 (공백 포함 6글자) */
  printf("\"Hello\" + strncat(..., \" World!!!\", 6) => \"%s\"\n", buf);
  /* 결과: "Hello World" */

  /* 예제 2: n이 src 길이보다 큰 경우 → src 전체 붙음 */
  strcpy(buf, "Hi");
  strncat(buf, " C", 10);         /* " C" 2글자만 있으므로 2글자만 붙음 */
  printf("\"Hi\" + strncat(..., \" C\", 10) => \"%s\"\n", buf);
  /* 결과: "Hi C" */

  /* 예제 3: n=0 이면 아무것도 안 붙음 */
  strcpy(buf, "Start");
  strncat(buf, "END", 0);
  printf("\"Start\" + strncat(..., \"END\", 0) => \"%s\"\n", buf);
  /* 결과: "Start" */

  return 0;
}
