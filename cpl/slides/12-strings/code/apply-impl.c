/* apply-impl.c: apply 的参考实现 */
#include <stdio.h>

void apply(int a[], int n, int (*f)(int))
{
  for (int i = 0; i < n; i++)
    a[i] = f(a[i]);
}

int square(int x)
{
  return x * x;
}

int negate(int x)
{
  return -x;
}

int main(void)
{
  int a[5] = {1, 2, 3, 4, 5};
  int i;

  apply(a, 5, square);
  for (i = 0; i < 5; i++)
    printf("%d ", a[i]);
  printf("\n");

  apply(a, 5, negate);
  for (i = 0; i < 5; i++)
    printf("%d ", a[i]);
  printf("\n");

  return 0;
}
