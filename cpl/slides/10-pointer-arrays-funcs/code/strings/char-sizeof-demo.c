/* char-sizeof-demo.c: sizeof 字符常量、char 变量与字符串字面量 */
#include <stdio.h>

int main(void)
{
  char ch = 'a';

  printf("sizeof(char) = %zu\n", sizeof(char));
  printf("sizeof(ch)   = %zu\n", sizeof(ch));
  printf("sizeof('a')  = %zu\n", sizeof('a'));
  printf("sizeof(\"a\")  = %zu\n", sizeof("a"));
  printf("sizeof(0)    = %zu\n", sizeof(0));

  return 0;
}
