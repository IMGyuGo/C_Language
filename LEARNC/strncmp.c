/*
  strncmp - 앞 n글자만 비교하는 문자열 비교 함수
  #include <string.h>
  int strncmp(const char *s1, const char *s2, size_t n);
*/

#include <stdio.h>
#include <string.h>

/*
  매개변수:
  - s1, s2: 비교할 문자열
  - n: 최대 비교할 문자 개수 (앞에서 n글자만 비교)

  반환값:
  - 0        : 앞 n글자가 완전히 같음
  - 음수(<0) : s1이 s2보다 사전순으로 작음
  - 양수(>0) : s1이 s2보다 사전순으로 큼
*/

int main(void) {
  const char* a = "apple";
  const char* b = "application";
  const char* c = "apple";

  printf("strncmp(\"apple\", \"application\", 3) = %d  (앞 3글자 \"app\"만 비교)\n",
         strncmp(a, b, 3));   /* 0 - "app" == "app" */
  printf("strncmp(\"apple\", \"application\", 5) = %d  (앞 5글자 비교)\n",
         strncmp(a, b, 5));   /* 0 - "apple" == "apple" */
  printf("strncmp(\"apple\", \"application\", 6) = %d  (6글자째에서 차이)\n",
         strncmp(a, b, 6));   /* 음수 - 'e' < 'i' */

  printf("strncmp(\"apple\", \"apple\", 5) = %d  (완전 같음)\n",
         strncmp(a, c, 5));   /* 0 */

  printf("strncmp(\"abc\", \"abd\", 3) = %d  (c < d 이므로 음수)\n",
         strncmp("abc", "abd", 3));
  printf("strncmp(\"abd\", \"abc\", 3) = %d  (d > c 이므로 양수)\n",
         strncmp("abd", "abc", 3));

  return 0;
}
