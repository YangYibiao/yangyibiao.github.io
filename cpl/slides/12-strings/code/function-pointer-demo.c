/* function-pointer-demo.c: 用函数指针调用 square */
#include <stdio.h>

double square(double x)
{
  return x * x;
}

int main(void)
{
  double (*f)(double) = square;  /* 函数名就是地址 */

  printf("%.2f\n", (*f)(3.0));  /* 9.00 */
  printf("%.2f\n", (*f)(4.0));  /* 16.00 */
  /* 也可以写 f(3.0), 与 (*f)(3.0) 等价 */
  return 0;
}
