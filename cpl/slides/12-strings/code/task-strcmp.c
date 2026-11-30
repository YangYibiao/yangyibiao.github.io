/* task-strcmp.c: 自己实现 strcmp —— 只补全 my_strcmp 的函数体 */
#include <stdio.h>

int my_strcmp(const char *s1, const char *s2)
{
  /* TODO: 逐字符比较, 返回第一个不同字符的差值 */
  return 0;
}

int main(void)
{
  printf("abc vs abd: %d\n", my_strcmp("abc", "abd"));  /* < 0 */
  printf("abc vs abc: %d\n", my_strcmp("abc", "abc"));  /* 0 */
  printf("abd vs abc: %d\n", my_strcmp("abd", "abc"));  /* > 0 */

  return 0;
}
