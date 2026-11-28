/* tasklist.c: 课程任务清单 (结构体数组版) —— 只写五个函数体
   任务: 支持 a 添加 / s 搜索 / c 完成 / p 打印 / q 退出
   样例: 依次输入
         a 1 复习指针 2
         s 1
         c 1
         p
         q
   提示: 用 find_task 按任务编号查找, 返回数组下标, 找不到返回 -1;
         添加前先判重、再判数组是否已满 (num_tasks == MAX_TASKS). */
#include <stdio.h>

#define TITLE_LEN 25
#define MAX_TASKS 100

struct task {
  int id;
  char title[TITLE_LEN + 1];
  int priority;   /* 1 高, 2 中, 3 低 */
  int done;       /* 0 未完成, 1 已完成 */
};

struct task tasks[MAX_TASKS];
int num_tasks = 0;

/* 按任务编号查找: 找到返回下标, 找不到返回 -1 */
int find_task(int id)
{
  /* TODO: 遍历 tasks[0..num_tasks-1] */
  return -1;
}

/* 添加一个新任务 */
void add_task(void)
{
  /* TODO: 判重 (find_task != -1)、判满 (num_tasks == MAX_TASKS);
           读入 id、title、priority; 新任务 done = 0; num_tasks++ */
}

/* 按编号搜索并打印 */
void search_task(void)
{
  /* TODO: 读 id; find_task; 找到打印 title、priority、done, 否则 "Task not found." */
}

/* 按编号把任务标记为完成 */
void complete_task(void)
{
  /* TODO: 读 id; find_task; 找到则 tasks[i].done = 1, 否则 "Task not found." */
}

/* 打印全部任务 */
void print_tasks(void)
{
  /* TODO: 表头 + 逐行打印 id、title、priority、done */
}

int main(void)
{
  char code;

  for (;;) {
    printf("Enter operation code: ");
    scanf(" %c", &code);
    switch (code) {
      case 'a': add_task(); break;
      case 's': search_task(); break;
      case 'c': complete_task(); break;
      case 'p': print_tasks(); break;
      case 'q': return 0;
      default:  printf("Illegal code\n");
    }
    printf("\n");
  }
}
