/* pointer-to-pointer.c: 用 char ** 修改调用者的指针 */
#include <stdio.h>

void skip_spaces(char **pp)
{
  printf("pp: %p\n", pp);
  while (**pp == ' ') {
    printf("(inside while)%p: %c\n", *pp, **pp);
    (*pp)++;
  }
  printf("(outside while)%p: %c\n", *pp, **pp);

  printf("pp + 1: %p\n", pp + 1);
}

int main(void)
{
  char str[] = "   hello";
  char *p = str;

  printf("str: %p\np: %p\n", str, p);
  skip_spaces(&p);
  printf("main: %s\n", p);   /* hello */
  return 0;
}
