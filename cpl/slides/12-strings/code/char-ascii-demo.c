/* char-ascii-demo.c: 字符、编码与 ASCII */
#include <stdio.h>

int main(void)
{
  char ch = 'A';

  printf("%c %d\n", ch, ch);  /* A 65 */
  printf("%c\n", ch + 1);     /* B */

  return 0;
}
