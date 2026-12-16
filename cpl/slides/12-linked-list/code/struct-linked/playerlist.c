/* playerlist.c: 运动员名单（结构体数组版）—— 只写五个函数体
   任务: 支持 a 添加 / s 搜索 / u 更新积分 / p 打印 / q 退出
   样例: 按提示逐项输入（操作码 a/s/u/p/q，字段各占一行）
         a
         C罗
         41
         M
         F
         葡萄牙
         900
         s
         C罗
         u
         C罗
         10
         p
         q
   提示: 用 find_player 按姓名查找, 返回数组下标, 找不到返回 -1;
         添加前先判重、再判数组是否已满 (num_players == MAX_PLAYERS). */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define NAME_LEN 25
#define NATION_LEN 15
#define MAX_PLAYERS 100

struct player {
  char name[NAME_LEN + 1];
  int age;
  char gender;   /* 'M' / 'F' */
  char sport;    /* 'T' / 'F' / 'S' / 'K' / 'B' */
  char nation[NATION_LEN + 1];
  int score;
};

struct player players[MAX_PLAYERS];
int num_players = 0;

/* 按姓名查找: 找到返回下标, 找不到返回 -1 */
int find_player(const char *name)
{
  /* TODO: 遍历 players[0..num_players-1], 用 strcmp 比较 name */
  for (int i = 0; i < num_players; i++) {
    if (strcmp(players[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

/* 添加一个新运动员 */
void add_player(void)
{
  /* TODO: 读姓名; find_player 判重; 判满; 读 age/gender/sport/nation/score;
           num_players++ */
}

/* 按姓名搜索并打印 */
void search_player(void)
{
  /* TODO: 读姓名; find_player; 找到打印所有字段, 否则 "Player not found." */
}

/* 按姓名更新积分 */
void update_score(void)
{
  /* TODO: 读姓名; find_player; 读增量; players[i].score += delta */
}

/* 打印全部运动员 */
void print_players(void)
{
  /* TODO: 表头 + 逐行打印 name、age、gender、sport、nation、score */
}

int main(void)
{
  char code;

  char *name = malloc(25);
  scanf(" %25[^\n]", name);
  if (find_player(name) == -1) {
    printf("%s is not in players\n", name);
    return 0;
  }
  
  for (;;) {
    printf("Enter operation code: ");
    scanf(" %c", &code);
    switch (code) {
      case 'a': add_player(); break;
      case 's': search_player(); break;
      case 'u': update_score(); break;
      case 'p': print_players(); break;
      case 'q': return 0;
      default:  printf("Illegal code\n");
    }
    printf("\n");
  }
  return 0;
}
