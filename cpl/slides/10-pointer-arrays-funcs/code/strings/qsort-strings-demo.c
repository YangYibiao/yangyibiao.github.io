/* qsort-strings-demo.c: 排序字符串指针数组 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int cmp_str(const void *p, const void *q)
{
  const char **pp = (const char **)p;
  const char **qq = (const char **)q;
  return strcmp(*pp, *qq); // library function
}

int main(void)
{
  char *names[] = {"pear", "apple", "orange", "banana"};
  int n = sizeof(names) / sizeof(names[0]);
  printf("sizeof(names): %zu\n", sizeof(names));

  printf("sizeof(names[0]): %zu \n", sizeof(names[0]));

  // printf("names: %p\n", names);
  // printf("&names[0]: %p\n", &names[0]);
  // printf("&names[1]: %p\n", &names[1]);
  // printf("&names[2]: %p\n", &names[2]);
  // printf("&names[3]: %p\n\n", &names[3]);

  printf("names[0]: %p\n", names[0]);
  printf("names[1]: %p\n", names[1]);
  printf("names[2]: %p\n", names[2]);
  printf("names[3]: %p\n\n", names[3]);

  qsort(names, n, sizeof(names[0]), cmp_str);

  for (int i = 0; i < n; i++) {
    printf("%s\n", names[i]);
  }

  printf("names[0]: %p\n", names[0]);
  printf("names[1]: %p\n", names[1]);
  printf("names[2]: %p\n", names[2]);
  printf("names[3]: %p\n\n", names[3]);

  printf("&names[0]: %p\n", &names[0]);
  printf("&names[1]: %p\n", &names[1]);
  printf("&names[2]: %p\n", &names[2]);
  printf("&names[3]: %p\n\n", &names[3]);

  
  return 0;
}
