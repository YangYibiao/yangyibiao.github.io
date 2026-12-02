/* qsort-impl.c: qsort 的简化参考实现 */
#include <stdio.h>

static void swap_bytes(void *a, void *b, size_t n)
{
  unsigned char *p = a, *q = b;
  while (n--) {
    unsigned char t = *p;
    *p++ = *q;
    *q++ = t;
  }
}

void my_qsort(void *base, size_t nmemb, size_t size,
              int (*cmp)(const void *, const void *))
{
  unsigned char *a = base;
  size_t pivot, i, j;

  if (nmemb < 2) return;
  pivot = nmemb - 1;
  i = 0;

  for (j = 0; j < pivot; j++) {
    if (cmp(a + j * size, a + pivot * size) < 0) {
      swap_bytes(a + i * size, a + j * size, size);
      i++;
    }
  }
  swap_bytes(a + i * size, a + pivot * size, size);

  my_qsort(a, i, size, cmp);
  my_qsort(a + (i + 1) * size, nmemb - i - 1, size, cmp);
}

int cmp_int(const void *p, const void *q)
{
  int a = *(const int *)p;
  int b = *(const int *)q;
  return (a > b) - (a < b);
}

int main(void)
{
  int a[] = {5, 2, 9, 1, 8, 3};
  int n = sizeof(a) / sizeof(a[0]);

  my_qsort(a, n, sizeof(a[0]), cmp_int);
  for (int i = 0; i < n; i++)
    printf("%d ", a[i]);
  printf("\n");
  return 0;
}
