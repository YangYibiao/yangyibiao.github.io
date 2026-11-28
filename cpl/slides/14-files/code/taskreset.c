/* taskreset.c: 把任务记录文件里每个任务的 done 重置为 0
   文件 tasks.dat 按顺序存放 struct task 记录 (二进制).
   任务:
     1. 用 "rb+" 打开 tasks.dat
     2. 用 fread 把记录读入数组, 得到记录数
     3. 把每条记录的 done 置 0
     4. 用 rewind 回到文件开头, 再用 fwrite 写回
   提示: fread 返回实际读到的记录数; rewind(fp) 等价于 fseek(fp, 0L, SEEK_SET). */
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

  /* TODO: 以 "rb+" 打开 tasks.dat, 判 NULL */
  /* TODO: fread 读入记录, 结果存入 num_tasks */
  /* TODO: 循环把 tasks[i].done 置 0 */
  /* TODO: rewind, fwrite 写回, fclose */
  return 0;
}
