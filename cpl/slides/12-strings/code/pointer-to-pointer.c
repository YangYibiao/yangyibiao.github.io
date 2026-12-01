/* pointer-to-pointer.c: 用 char ** 修改调用者的指针 */
#include <stdio.h>

void skip_spaces(char **pp)
{
  while (**pp == ' ')
    (*pp)++;
}

int main(void)
{
  char str[] = "   hello";
  char *p = str;

  skip_spaces(&p);
  printf("%s\n", p);   /* hello */
  return 0;
}
