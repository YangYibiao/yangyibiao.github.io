/* string-literal-ops.c: 字符串字面量当指针、当数组用 */
#include <stdio.h>

int main(void)
{
  char *p = "abc";
  char arr[] = "abc";
  // char arr[4] = {'a', 'b', 'c', '\0'};

  printf("p       = %s\n", p);
  printf("p[1]    = %c\n", p[1]);
  printf("*(p+2)  = %c\n", *(p + 2));
  printf("abc[1]  = %c\n", "abc"[1]);
  // *p = 'A';
  arr[0] = 'A';
  printf("%s", arr);

  return 0;
}
