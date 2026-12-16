/* task-read-line.c: 自己实现逐字符读整行 —— 只补全 read_line */
#include <stdio.h>

int read_line(char str[], int n)
{
  /* TODO: 不跳过空白; 读到换行/EOF 停止; 最多存 n-1 个字符;
           超出部分丢弃; 末尾补 '\0'; 返回实际存储的字符数 */
  char ch;
  int i = 0;
  while ((ch = getchar()) != '\n' && ch != EOF) {
    if (i < n - 1) {
      *(str + i) = ch;
      i++;
    }
  }
  *(str + i) = '\0';
  return i;
}

int main(void)
{
  char line[10];
  int len;

  len = read_line(line, sizeof(line));
  printf("len = %d, str = [%s]\n", len, line);

  return 0;
}
