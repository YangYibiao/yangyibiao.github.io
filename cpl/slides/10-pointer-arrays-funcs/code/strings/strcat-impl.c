/* strcat-impl.c: strcat 参考实现 */
#include <stdio.h>

char *my_strcat(char *dest, const char *src)
{
  char *d = dest;

  while (*d != '\0')
    d++;
  while ((*d++ = *src++) != '\0')
    ;
  return dest;
}

int main(void)
{
  char dst[64] = "Hello";

  my_strcat(dst, ", world");
  printf("%s\n", dst);

  my_strcat(dst, "!");
  printf("%s\n", dst);

  return 0;
}
