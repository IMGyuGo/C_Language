/*
  C struct, typedef 상세 정리
  - 구조체와 typedef의 기본부터 활용까지
*/

#include <stdio.h>
#include <string.h>

/* ========== 1. struct 기본 ==========
   struct: 서로 다른 타입의 데이터를 하나로 묶는 사용자 정의 타입
   - 여러 멤버(변수)를 하나의 묶음으로 관리
   - 메모리에 멤버들이 연속적으로 배치됨
*/

void section1_basic_struct(void) {
  printf("=== 1. struct 기본 ===\n");

  /* struct 정의: 설계도만 있고 아직 변수는 아님 */
  struct Point {
    int x;
    int y;
  };

  /* struct 변수 선언 및 초기화 */
  struct Point p1 = { 10, 20 };
  struct Point p2;
  p2.x = 100;
  p2.y = 200;

  printf("p1: (%d, %d)\n", p1.x, p1.y);
  printf("p2: (%d, %d)\n", p2.x, p2.y);
  printf("\n");
}

/* ========== 2. typedef란? ==========
   typedef: 타입에 별칭(이름)을 붙여서 간단히 쓸 수 있게 함
   - struct Point 대신 Point만 써도 됨
   - 가독성 향상, 타이핑 감소
*/

/* typedef로 struct에 별칭 붙이기 (전역에서 정의) */
typedef struct Point2 {
  int x;
  int y;
} Point2;   /* Point2 = "struct Point2"의 별칭 */

typedef struct {
  char name[32];
  int age;
} Person;   /* 이름 없는 struct에 Person이라는 별칭 */

void section2_typedef(void) {
  printf("=== 2. typedef ===\n");

  /* 이제 struct 키워드 없이 사용 가능 */
  Point2 pt = { 5, 15 };
  Person p = { "홍길동", 25 };

  printf("Point2: (%d, %d)\n", pt.x, pt.y);
  printf("Person: %s, %d세\n", p.name, p.age);
  printf("\n");
}

/* ========== 3. struct 크기와 메모리 ========== */
void section3_sizeof(void) {
  printf("=== 3. struct 크기 (sizeof) ===\n");

  struct Data {
    char c;   /* 1 byte */
    int i;    /* 4 bytes - 패딩으로 인해 c 뒤에 3 byte 빈 공간 */
    double d; /* 8 bytes */
  };

  struct Data d;
  printf("sizeof(struct Data) = %zu\n", sizeof(d));
  printf("  (패딩: 메모리 정렬을 위해 빈 공간이 생길 수 있음)\n");
  printf("\n");
}

/* ========== 4. struct와 포인터 ========== */
typedef struct {
  int id;
  char name[32];
} Student;

void section4_struct_pointer(void) {
  printf("=== 4. struct와 포인터 ===\n");

  Student s = { 1, "김철수" };
  Student* ps = &s;

  /* 포인터로 멤버 접근: (*ps).name 또는 ps->name */
  printf("(*ps).id = %d\n", (*ps).id);
  printf("ps->name = %s\n", ps->name);   /* -> 가 더 자주 사용됨 */

  ps->id = 2;
  strcpy(ps->name, "이영희");
  printf("수정 후: id=%d, name=%s\n", ps->id, ps->name);
  printf("\n");
}

/* ========== 5. struct와 함수 ========== */
typedef struct {
  float width;
  float height;
} Rectangle;

float area(Rectangle r) {
  return r.width * r.height;
}

void scale(Rectangle* r, float factor) {
  r->width *= factor;
  r->height *= factor;
}

void section5_struct_and_function(void) {
  printf("=== 5. struct와 함수 ===\n");

  Rectangle rect = { 3.0f, 4.0f };
  printf("넓이: %.1f\n", area(rect));

  scale(&rect, 2.0f);   /* 2배 확대 */
  printf("확대 후: %.1f x %.1f, 넓이=%.1f\n", rect.width, rect.height, area(rect));
  printf("\n");
}

/* ========== 6. 중첩 struct ========== */
typedef struct {
  int hour;
  int minute;
} Time;

typedef struct {
  char title[64];
  Time startTime;
  Time endTime;
} Schedule;

void section6_nested_struct(void) {
  printf("=== 6. 중첩 struct ===\n");

  Schedule s;
  strcpy(s.title, "회의");
  s.startTime.hour = 9;
  s.startTime.minute = 30;
  s.endTime.hour = 10;
  s.endTime.minute = 45;

  printf("%s: %d:%02d ~ %d:%02d\n",
         s.title,
         s.startTime.hour, s.startTime.minute,
         s.endTime.hour, s.endTime.minute);
  printf("\n");
}

/* ========== 7. typedef의 다른 활용 ========== */
typedef int Integer;           /* int의 별칭 */
typedef unsigned long ulong;   /* unsigned long의 별칭 */
typedef int* IntPtr;           /* int* 의 별칭 (주의: 가독성 떨어질 수 있음) */

void section7_typedef_other(void) {
  printf("=== 7. typedef 기타 활용 ===\n");

  Integer n = 42;
  ulong u = 1000UL;
  IntPtr ip = &n;

  printf("Integer n = %d\n", n);
  printf("ulong u = %lu\n", u);
  printf("*ip = %d\n", *ip);
  printf("\n");
}

/* ========== 8. struct 배열 ========== */
void section8_struct_array(void) {
  printf("=== 8. struct 배열 ===\n");

  Point2 pts[] = { {1, 2}, {3, 4}, {5, 6} };
  int n = sizeof(pts) / sizeof(pts[0]);

  for (int i = 0; i < n; i++) {
    printf("pts[%d] = (%d, %d)\n", i, pts[i].x, pts[i].y);
  }
  printf("\n");
}

/* ========== main ========== */
int main(void) {
  section1_basic_struct();
  section2_typedef();
  section3_sizeof();
  section4_struct_pointer();
  section5_struct_and_function();
  section6_nested_struct();
  section7_typedef_other();
  section8_struct_array();
  return 0;
}
