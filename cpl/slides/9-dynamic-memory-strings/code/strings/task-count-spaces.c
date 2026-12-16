/* task-count-spaces.c: 下标版与指针版统计空格 —— 补全两个函数 */
#include <stdio.h>

int count_spaces_index(const char s[])
{
  /* TODO: 用 s[i] 遍历到 '\0', 统计空格 */
  int cnt = 0;
  int i = 0;
  while (s[i]) {
    if (s[i] == ' ') cnt++;
    i++;
  }
  return cnt;
}

int count_spaces_pointer(const char *s)
{
  /* TODO: 用 *s 遍历到 '\0', 统计空格 */
  int cnt = 0;
  while (*s) {
    if (*s == ' ') cnt++;
    s++;
  }
  return cnt;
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
