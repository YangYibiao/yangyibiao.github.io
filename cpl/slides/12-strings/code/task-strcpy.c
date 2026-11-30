/* task-strcpy.c: 自己实现 strcpy —— 只补全 my_strcpy 的函数体 */
#include <stdio.h>

char *my_strcpy(char *dest, const char *src)
{
  /* TODO: 把 src 复制到 dest, 包括结尾的 '\0' */
  return dest;
}

int main(void)
{
  char dst[32];

  my_strcpy(dst, "hello");
  printf("%s\n", dst);       /* hello */

  my_strcpy(dst, "");
  printf("[%s]\n", dst);     /* [] */

  return 0;
}
