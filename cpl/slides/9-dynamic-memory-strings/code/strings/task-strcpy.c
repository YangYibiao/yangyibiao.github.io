/* task-strcpy.c: 自己实现 strcpy —— 只补全 my_strcpy 的函数体 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *my_strcpy(char *dest, const char *src)
{
  /* TODO: 把 src 复制到 dest, 包括结尾的 '\0' */
  char *p = dest;
  while ((*dest++ = *src++));
  return p;
}

int main(void)
{
  char *dst;

  dst = malloc(100*sizeof(char));

  printf("%s\n", my_strcpy(dst, "hello"));
  printf("%d\n", strlen(my_strcpy(dst, "hello")));       /* hello */

  my_strcpy(dst, "");
  printf("[%s]\n", dst);     /* [] */

  return 0;
}
