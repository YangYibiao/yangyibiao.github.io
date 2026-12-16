/* strcpy-impl.c: strcpy 参考实现 */
#include <stdio.h>

char *my_strcpy(char *dest, const char *src)
{
  char *d = dest;

  while ((*d++ = *src++) != '\0')
    ;
  return dest;
}

int main(void)
{
  char dst[32];

  my_strcpy(dst, "hello");
  printf("%s\n", dst);

  my_strcpy(dst, "");
  printf("[%s]\n", dst);

  return 0;
}
