/* count-spaces-impl.c: 统计空格数的两种参考实现 */
#include <stdio.h>

int count_spaces_index(const char s[])
{
  int count = 0;

  for (int i = 0; s[i] != '\0'; i++) {
    if (s[i] == ' ')
      count++;
  }
  return count;
}

int count_spaces_pointer(const char *s)
{
  int count = 0;

  for (; *s != '\0'; s++) {
    if (*s == ' ')
      count++;
  }
  return count;
}

int main(void)
{
  const char *tests[] = {"a b c", "hello", ""};
  int i;

  for (i = 0; i < 3; i++)
    printf("\"%s\" -> %d / %d\n", tests[i],
           count_spaces_index(tests[i]),
           count_spaces_pointer(tests[i]));

  return 0;
}
