/* textfile-demo.c: 写文本文件，再读回（fopen / fprintf / fscanf / fclose）
   运行（macOS）: clang -std=c11 textfile-demo.c && ./a.out
   输出: 先写 players.txt，再逐行读回并打印 C罗 41 F / 梅西 39 F */
#include <stdio.h>

int main(void)
{
  // FILE *fp = fopen("players.txt", "w");
  // if (fp == NULL) {
  //   printf("打不开 players.txt\n");
  //   return 1;
  // }
  // fprintf(fp, "C罗 41 F\n");
  // fprintf(fp, "梅西 39 F\n");
  // fclose(fp);

  FILE *fp = fopen("players.txt", "r");
  if (fp == NULL) {
    printf("打不开 players.txt\n");
    return 1;
  }

  char name[32];
  int age;
  char sport;
  while (fscanf(fp, "%31s %d %c", name, &age, &sport) == 3)
    printf("%s %d %c\n", name, age, sport);

  fclose(fp);
  return 0;
}
