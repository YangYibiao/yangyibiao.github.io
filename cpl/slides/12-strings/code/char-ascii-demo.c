/* char-ascii-demo.c: 字符、编码与 ASCII */
#include <stdio.h>

int main(void)
{
  char ch = 'A';

  printf("%c %d\n", ch, ch);  /* A 65 */
  printf("%c\n", ch + 1);     /* B */

  /* 0 / '\0' / '0' 的打印效果 */
  printf("[%c]\n", 0);        /* []: NUL, 终端不可见 */
  printf("[%c]\n", '\0');     /* []: 空字符, 终端不可见 */
  printf("[%d]\n", '\0');     /* 0: 空字符的编码 */
  printf("[%c]\n", '0');      /* [0]: 字符 0, 编码 48 */

  return 0;
}
