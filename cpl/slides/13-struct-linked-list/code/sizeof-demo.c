/* sizeof-demo.c: 查看结构体大小和成员偏移（对齐填充）
   运行: clang -std=c11 sizeof-demo.c && ./a.out
   说明: 偏移和 sizeof 与编译器/平台有关；x86-64 (macOS/Linux) 通常如下. */
#include <stdio.h>
#include <stddef.h>

#define NAME_LEN 25
#define NATION_LEN 15

struct player {
  char name[NAME_LEN + 1];
  int age;
  char gender;
  char sport;
  char nation[NATION_LEN + 1];
  int score;
};

int main(void)
{
  printf("sizeof(struct player) = %zu\n", sizeof(struct player));
  printf("name   @ %zu\n", offsetof(struct player, name));
  printf("age    @ %zu\n", offsetof(struct player, age));
  printf("gender @ %zu\n", offsetof(struct player, gender));
  printf("sport  @ %zu\n", offsetof(struct player, sport));
  printf("nation @ %zu\n", offsetof(struct player, nation));
  printf("score  @ %zu\n", offsetof(struct player, score));
  return 0;
}
