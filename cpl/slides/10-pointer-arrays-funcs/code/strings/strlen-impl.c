/* strlen-impl.c: strlen 参考实现 (下标版 + 指针版) */
#include <stdio.h>

int my_strlen_index(const char *s)
{
  int n = 0;

  while (s[n] != '\0')
    n++;
  return n;
}

int my_strlen_pointer(const char *s)
{
  const char *p = s;

  while (*p != '\0')
    p++;
  return (int)(p - s);
}

int main(void)
{
  const char *tests[] = {"abc", "", "hello world"};
  int i;

  for (i = 0; i < 3; i++)
    printf("\"%s\" = %d / %d\n", tests[i],
           my_strlen_index(tests[i]), my_strlen_pointer(tests[i]));
  return 0;
}
