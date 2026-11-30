/* strcmp-impl.c: strcmp 参考实现 */
#include <stdio.h>

int my_strcmp(const char *s1, const char *s2)
{
  while (*s1 != '\0' && *s1 == *s2) {
    s1++;
    s2++;
  }
  return (unsigned char)*s1 - (unsigned char)*s2;
}

int main(void)
{
  printf("abc vs abd: %d\n", my_strcmp("abc", "abd"));
  printf("abc vs abc: %d\n", my_strcmp("abc", "abc"));
  printf("abd vs abc: %d\n", my_strcmp("abd", "abc"));

  return 0;
}
