/* athletelist.c: 运动员名单（结构体数组版）—— 只写五个函数体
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
   提示: 用 find_athlete 按姓名查找, 返回数组下标, 找不到返回 -1;
         添加前先判重、再判数组是否已满 (num_athletes == MAX_ATHLETES). */
#include <stdio.h>
#include <string.h>

#define NAME_LEN 25
#define NATION_LEN 15
#define MAX_ATHLETES 100

struct athlete {
  char name[NAME_LEN + 1];
  int age;
  char gender;   /* 'M' / 'F' */
  char sport;    /* 'T' / 'F' / 'S' / 'K' / 'B' */
  char nation[NATION_LEN + 1];
  int score;
};

struct athlete athletes[MAX_ATHLETES];
int num_athletes = 0;

/* 按姓名查找: 找到返回下标, 找不到返回 -1 */
int find_athlete(const char *name)
{
  /* TODO: 遍历 athletes[0..num_athletes-1], 用 strcmp 比较 name */
  return -1;
}

/* 添加一个新运动员 */
void add_athlete(void)
{
  /* TODO: 读姓名; find_athlete 判重; 判满; 读 age/gender/sport/nation/score;
           num_athletes++ */
}

/* 按姓名搜索并打印 */
void search_athlete(void)
{
  /* TODO: 读姓名; find_athlete; 找到打印所有字段, 否则 "Athlete not found." */
}

/* 按姓名更新积分 */
void update_score(void)
{
  /* TODO: 读姓名; find_athlete; 读增量; athletes[i].score += delta */
}

/* 打印全部运动员 */
void print_athletes(void)
{
  /* TODO: 表头 + 逐行打印 name、age、gender、sport、nation、score */
}

int main(void)
{
  char code;

  for (;;) {
    printf("Enter operation code: ");
    scanf(" %c", &code);
    switch (code) {
      case 'a': add_athlete(); break;
      case 's': search_athlete(); break;
      case 'u': update_score(); break;
      case 'p': print_athletes(); break;
      case 'q': return 0;
      default:  printf("Illegal code\n");
    }
    printf("\n");
  }
}
