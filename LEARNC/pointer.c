/*
  C 포인터 상세 정리
  - 각 예시를 한 단계씩 분석
  #include <stdio.h>
*/

#include <stdio.h>
#include <string.h>

/* ========== 1. 포인터란? ==========
   포인터: "메모리 주소를 저장하는 변수"
   - 변수는 메모리 한 칸을 차지하고, 그 칸에는 "주소"가 있다.
   - 포인터 변수는 "다른 변수의 주소"를 값으로 가진다.
   - 타입: "가리키는 대상의 타입*"  예) int* → int를 가리키는 포인터
*/

void section1_basic(void) {
  printf("=== 1. 기본: 주소와 포인터 ===\n");

  int a = 10;        /* int 변수 a, 값은 10 */
  int* p = &a;       /* p는 "a의 주소"를 저장 */

  /* & : "주소 연산자" → 변수의 메모리 주소를 구함 */
  printf("a의 값:    %d\n", a);      /* 10 */
  printf("a의 주소:  %p\n", (void*)&a);
  printf("p가 가진 값(즉 a의 주소): %p\n", (void*)p);

  /* * : "역참조(포인터 따라가기)" → 그 주소에 있는 값을 읽거나 씀 */
  printf("*p (p가 가리키는 곳의 값): %d\n", *p);   /* 10 */

  *p = 20;           /* p가 가리키는 곳(a)에 20을 씀 */
  printf("*p = 20 한 뒤 a: %d\n", a);   /* 20 */
  printf("\n");
}

/* ========== 2. 포인터 선언 해부 ========== */
void section2_declaration(void) {
  printf("=== 2. 포인터 선언 분석 ===\n");

  int  x = 1;
  int* px;           /* px는 "int를 가리키는 포인터" 타입 */
  px = &x;

  double d = 3.14;
  double* pd = &d;   /* pd는 "double을 가리키는 포인터" */

  /* 읽는 법: "pd는 double* 타입" = "pd는 double을 가리키는 포인터"
     *pd 하면 double 값이 나옴 */
  printf("x=%d, *px=%d\n", x, *px);
  printf("d=%.2f, *pd=%.2f\n", d, *pd);

  /* 포인터 크기: 보통 4 또는 8 바이트 (시스템에 따라) */
  printf("sizeof(px)=%zu, sizeof(pd)=%zu (주소 저장용)\n", sizeof(px), sizeof(pd));
  printf("\n");
}

/* ========== 3. NULL 포인터 ========== */
void section3_null(void) {
  printf("=== 3. NULL 포인터 ===\n");

  int* p = NULL;     /* "아무것도 가리키지 않음"을 나타내는 값 */

  /* NULL인 포인터를 *p 로 쓰면 안 됨 (미정의 동작/크래시) */
  if (p != NULL) {
    printf("*p = %d\n", *p);
  } else {
    printf("p는 NULL이라 역참조하지 않음\n");
  }
  printf("\n");
}

/* ========== 4. 포인터와 함수 (값에 의한 호출 vs 주소 전달) ========== */
void swap_wrong(int a, int b) {
  int t = a;
  a = b;
  b = t;   /* 바뀌는 건 복사본뿐. 호출한 쪽의 변수는 그대로 */
}

void swap_right(int* a, int* b) {
  int t = *a;
  *a = *b;
  *b = t;   /* "a가 가리키는 곳"과 "b가 가리키는 곳"의 값을 바꿈 */
}

void section4_function(void) {
  printf("=== 4. 함수에 주소 전달 (포인터로 값 바꾸기) ===\n");

  int x = 1, y = 2;
  swap_wrong(x, y);
  printf("swap_wrong(1,2) 후: x=%d, y=%d (안 바뀜)\n", x, y);

  swap_right(&x, &y);   /* 주소를 넘겨야 실제 변수가 바뀜 */
  printf("swap_right(&x,&y) 후: x=%d, y=%d (바뀜)\n", x, y);
  printf("\n");
}

/* ========== 5. 포인터와 배열 ==========
   배열 이름은 "첫 원소의 주소"로 쓰일 수 있다 (decay).
   arr[i] 와 *(arr + i) 는 같은 의미.
*/
void section5_array(void) {
  printf("=== 5. 포인터와 배열 ===\n");

  int arr[] = { 10, 20, 30 };
  int* p = arr;   /* arr는 &arr[0] 와 같은 의미 (배열 → 첫 원소 주소) */

  printf("arr[0]=%d, *p=%d, *(arr+0)=%d\n", arr[0], *p, *(arr + 0));
  printf("arr[1]=%d, *(p+1)=%d, *(arr+1)=%d\n", arr[1], *(p + 1), *(arr + 1));

  /* p + 1 은 "다음 int 위치"로 이동 (주소가 int 크기만큼 증가) */
  printf("arr 주소 %p, arr+1 주소 %p (차이: sizeof(int))\n",
         (void*)arr, (void*)(arr + 1));
  printf("\n");
}

/* ========== 6. 포인터 연산 (포인터 + 정수) ========== */
void section6_pointer_arithmetic(void) {
  printf("=== 6. 포인터 연산 ===\n");

  int a[] = { 100, 200, 300, 400 };
  int* p = a;

  /* p + n : "p가 가리키는 타입" 크기 * n 만큼 주소가 증가 */
  printf("*p       = %d (a[0])\n", *p);
  printf("*(p+1)   = %d (a[1])\n", *(p + 1));
  printf("*(p+3)   = %d (a[3])\n", *(p + 3));

  p = p + 2;   /* p가 이제 a[2]를 가리킴 */
  printf("p += 2 후 *p = %d\n", *p);

  /* p - q : 같은 배열 안에서만 의미 있음, "원소 개수 차이" */
  int* q = a;
  printf("p - q (원소 개수 차이) = %td\n", p - q);
  printf("\n");
}

/* ========== 7. 포인터와 문자열 ========== */
void section7_string(void) {
  printf("=== 7. 포인터와 문자열 ===\n");

  /* 문자열 리터럴: 읽기 전용 메모리에 있음. 타입은 char[] 이지만 상수처럼 씀 */
  const char* s = "hello";
  /* s는 'h'의 주소. s[0], *s 는 'h'. 끝은 '\0' */

  printf("s = \"%s\"\n", s);
  printf("s[0]=%c, *s=%c, s[4]=%c\n", s[0], *s, s[4]);

  /* 배열로 선언하면 스택에 복사됨, 수정 가능(하지만 리터럴 대입이 아님) */
  char buf[] = "world";
  buf[0] = 'W';   /* OK */
  printf("buf = \"%s\"\n", buf);

  /* 포인터로 문자열 순회 */
  const char* p = "abc";
  while (*p != '\0') {
    printf("[%c] ", *p);
    p++;
  }
  printf("\n\n");
}

/* ========== 8. 이중 포인터 (pointer to pointer) ========== */
void section8_double_pointer(void) {
  printf("=== 8. 이중 포인터 (int**) ===\n");

  int v = 42;
  int* p = &v;      /* p는 v의 주소를 가짐 */
  int** pp = &p;    /* pp는 p의 주소를 가짐 */

  printf("v=%d\n", v);
  printf("*p=%d (p가 가리키는 값 = v)\n", *p);
  printf("**pp=%d (pp→p→v)\n", **pp);

  /* **pp = 100 하면 v가 100으로 바뀜 */
  **pp = 100;
  printf("**pp=100 후 v=%d\n", v);
  printf("\n");
}

/* ========== 9. 포인터와 const ========== */
void section9_const(void) {
  printf("=== 9. const와 포인터 ===\n");

  int a = 1, b = 2;

  /* const int* p : "가리키는 값"을 바꿀 수 없음 */
  const int* p = &a;
  /* *p = 2;  오류 */
  p = &b;   /* OK: p가 가리키는 대상(주소)은 바꿀 수 있음 */

  /* int* const q : q 자체(주소 값)를 바꿀 수 없음 */
  int* const q = &a;
  *q = 99;   /* OK: 가리키는 곳의 값은 변경 가능 */
  /* q = &b;  오류 */

  printf("const int* p → 가리키는 값 수정 불가, p 재대입 가능\n");
  printf("int* const q → q 재대입 불가, *q 수정 가능\n");
  printf("\n");
}

/* ========== 10. 자주 하는 실수 정리 ========== */
void section10_pitfalls(void) {
  printf("=== 10. 주의할 점 요약 ===\n");

  /* (1) 초기화 안 한 포인터 역참조 */
  /* int* p; *p = 1;  → 미정의 동작 */

  /* (2) 지역 배열의 주소 반환 */
  /* char* bad() { char s[] = "hi"; return s; }  → s는 함수 끝나면 없어짐 */

  /* (3) NULL 역참조 */
  /* int* p = NULL; printf("%d", *p);  → 크래시 */

  /* (4) 배열 범위 밖 접근 */
  /* int a[3]; *(a+10) = 0;  → 버퍼 오버플로우 */

  printf("1. 쓰기 전에 포인터를 반드시 유효한 주소로 초기화\n");
  printf("2. 지역 배열 주소를 반환하지 말 것\n");
  printf("3. NULL 체크 후 역참조\n");
  printf("4. 배열/버퍼 범위 안에서만 접근\n");
  printf("\n");
}

int main(void) {
  section1_basic();
  section2_declaration();
  section3_null();
  section4_function();
  section5_array();
  section6_pointer_arithmetic();
  section7_string();
  section8_double_pointer();
  section9_const();
  section10_pitfalls();
  printf("=== 포인터 예시 끝 ===\n");
  return 0;
}
