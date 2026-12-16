/* integrate-demo.c: 同一个 integrate，传入不同函数 */
#include <stdio.h>

double square(double x)
{
  return x * x;
}

double cube(double x)
{
  return x * x * x;
}

double integrate(double (*f)(double), double a, double b)
{
  int n = 1000;
  double h = (b - a) / n;
  double sum = 0.5 * (f(a) + f(b));

  for (int i = 1; i < n; i++)
    sum += f(a + i * h);

  return sum * h;
}

int main(void)
{
  printf("square: %.4f\n", integrate(square, 0.0, 1.0));
  printf("cube:   %.4f\n", integrate(cube, 0.0, 1.0));
  return 0;
}
