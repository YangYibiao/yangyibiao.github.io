/* qsort-demo.c: 同一组数据，升序 / 降序 */
#include <stdio.h>
#include <stdlib.h>

int cmp_asc(const void *p, const void *q)
{
  int a = *(const int *)p, b = *(const int *)q;
  return (a > b) - (a < b);
}

int cmp_desc(const void *p, const void *q)
{
  int a = *(const int *)p, b = *(const int *)q;
  return (a < b) - (a > b);
}

void print_array(const int a[], int n)
{
  for (int i = 0; i < n; i++) {
    printf("%d ", a[i]);
  }
  printf("\n");
}

int main(void)
{
  int a[] = {5, 2, 9, 1, 8, 3};
  int n = sizeof(a) / sizeof(a[0]);

  printf("原数组: ");
  print_array(a, n);

  qsort(a, n, sizeof(a[0]), cmp_asc);
  printf("升序:   ");
  print_array(a, n);

  qsort(a, n, sizeof(a[0]), cmp_desc);
  printf("降序:   ");
  print_array(a, n);

  return 0;
}
