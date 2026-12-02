/* qsort-strings-demo.c: 排序字符串指针数组 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int cmp_str(const void *p, const void *q)
{
  const char **pp = (const char **)p;
  const char **qq = (const char **)q;
  return strcmp(*pp, *qq);
}

int main(void)
{
  char *names[] = {"pear", "apple", "orange", "banana"};
  int n = sizeof(names) / sizeof(names[0]);

  printf("sizeof(names[0]): %zu \n", sizeof(names[0]));
  qsort(names, n, sizeof(names[0]), cmp_str);

  for (int i = 0; i < n; i++)
    printf("%s\n", names[i]);

  return 0;
}
