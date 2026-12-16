/* function-pointer-array-demo.c: 用编号选择函数 */
#include <stdio.h>

void square(int x)
{
  printf("square(%d) = %d\n", x, x * x);
}

void negate(int x)
{
  printf("negate(%d) = %d\n", x, -x);
}

void twice(int x)
{
  printf("twice(%d) = %d\n", x, 2 * x);
}

int main(void)
{
  void (*ops[3])(int) = {square, negate, twice};

  for (int i = 0; i < 3; i++)
    ops[i](3);

  return 0;
}
