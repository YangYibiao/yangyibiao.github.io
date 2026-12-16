/* taskreset.c: 把任务记录文件里每个任务的 done 重置为 0
   文件 tasks.dat 按顺序存放 struct task 记录（二进制）。
   运行（macOS）: clang -std=c11 taskreset.c && ./a.out
   要点: "rb+" 读写；fread 读记录；rewind 回开头；fwrite 写回；fclose. */
#include <stdio.h>
#include <stdlib.h>

#define TITLE_LEN 25
#define MAX_TASKS 100

struct task {
  int id;
  char title[TITLE_LEN + 1];
  int priority;
  int done;
};

int main(void)
{
  struct task tasks[MAX_TASKS];
  int num_tasks;
  FILE *fp;

  if ((fp = fopen("tasks.dat", "rb+")) == NULL) {
    fprintf(stderr, "Can't open tasks file\n");
    exit(EXIT_FAILURE);
  }

  num_tasks = fread(tasks, sizeof(struct task), MAX_TASKS, fp);
  for (int i = 0; i < num_tasks; i++)
    tasks[i].done = 0;

  rewind(fp);
  fwrite(tasks, sizeof(struct task), num_tasks, fp);
  fclose(fp);
  return 0;
}
