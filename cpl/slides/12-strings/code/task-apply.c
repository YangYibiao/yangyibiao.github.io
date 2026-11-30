/* task-apply.c: 把函数应用到数组每个元素 —— 只补全 apply 的函数体 */
#include <stdio.h>

void apply(int a[], int n, int (*f)(int))
{
  /* TODO: 遍历 a[0..n-1], 把 a[i] 替换成 f(a[i]) */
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
