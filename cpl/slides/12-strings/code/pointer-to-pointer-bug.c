/* pointer-to-pointer-bug.c: 按值传递指针的局限 */
#include <stdio.h>

void skip_spaces(char *p)
{
  while (*p == ' ')
    p++;
  printf("%s\n", p);
}

int main(void)
{
  char str[] = "   hello";
  char *p = str;

  skip_spaces(p);
  printf("%s\n", p);
  return 0;
}
