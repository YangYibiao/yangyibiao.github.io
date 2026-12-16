/* pointer-to-pointer-bug.c: 按值传递指针的局限 */
#include <stdio.h>

void skip_spaces(char *q)
{
  while (*q == ' ')
    q++;
  printf("skip: %s\n", q);
}

int main(void)
{
  char str[] = "   hello";
  char *p = str;

  skip_spaces(p);
  printf("main: %s\n", p);
  return 0;
}
