/* read-line-impl.c: read_line 参考实现 */
#include <stdio.h>

int read_line(char str[], int n)
{
  int ch, i = 0;

  while ((ch = getchar()) != '\n' && ch != EOF) {
    if (i < n - 1)
      str[i++] = ch;
  }
  str[i] = '\0';
  return i;
}

int main(void)
{
  char line[10];
  int len = read_line(line, sizeof(line));

  printf("len = %d, str = [%s]\n", len, line);
  return 0;
}
