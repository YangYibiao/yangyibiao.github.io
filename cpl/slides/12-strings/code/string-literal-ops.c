/* string-literal-ops.c: 字符串字面量当指针、当数组用 */
#include <stdio.h>

int main(void)
{
  char *p = "abc";

  printf("p       = %s\n", p);
  printf("p[1]    = %c\n", p[1]);
  printf("*(p+2)  = %c\n", *(p + 2));
  printf("abc[1]  = %c\n", "abc"[1]);

  return 0;
}
