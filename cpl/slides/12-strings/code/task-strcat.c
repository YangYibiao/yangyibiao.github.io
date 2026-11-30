/* task-strcat.c: 自己实现 strcat —— 只补全 my_strcat 的函数体 */
#include <stdio.h>

char *my_strcat(char *dest, const char *src)
{
  /* TODO: 先找到 dest 末尾的 '\0', 再把 src 逐字符接上 */
  return dest;
}

int main(void)
{
  char dst[64] = "Hello";

  my_strcat(dst, ", world");
  printf("%s\n", dst);       /* Hello, world */

  my_strcat(dst, "!");
  printf("%s\n", dst);       /* Hello, world! */

  return 0;
}
