/* tasklist-impl.c: 任务清单（结构体数组版）参考实现 */
#include <stdio.h>
#include <string.h>

#define TITLE_LEN 25
#define MAX_TASKS 100

struct task {
  int id;
  char title[TITLE_LEN + 1];
  int priority;
  int done;
};

struct task tasks[MAX_TASKS];
int num_tasks = 0;

int find_task(int id)
{
  for (int i = 0; i < num_tasks; i++) {
    if (tasks[i].id == id)
      return i;
  }
  return -1;
}

void add_task(void)
{
  int id, priority;
  char title[TITLE_LEN + 1];

  printf("Enter task id: ");
  scanf("%d", &id);

  if (find_task(id) != -1) {
    printf("Task already exists.\n");
    return;
  }
  if (num_tasks == MAX_TASKS) {
    printf("Task list is full.\n");
    return;
  }

  printf("Enter task title: ");
  scanf(" %25[^\n]", title);
  printf("Enter priority: ");
  scanf("%d", &priority);

  tasks[num_tasks].id = id;
  strcpy(tasks[num_tasks].title, title);
  tasks[num_tasks].priority = priority;
  tasks[num_tasks].done = 0;
  num_tasks++;
}

void search_task(void)
{
  int id;
  printf("Enter task id: ");
  scanf("%d", &id);

  int i = find_task(id);
  if (i == -1) {
    printf("Task not found.\n");
    return;
  }

  printf("ID: %d\n", tasks[i].id);
  printf("Title: %s\n", tasks[i].title);
  printf("Priority: %d\n", tasks[i].priority);
  printf("Status: %s\n", tasks[i].done ? "done" : "not done");
}

void complete_task(void)
{
  int id;
  printf("Enter task id: ");
  scanf("%d", &id);

  int i = find_task(id);
  if (i == -1) {
    printf("Task not found.\n");
    return;
  }
  tasks[i].done = 1;
}

void print_tasks(void)
{
  printf("ID   Title                 Priority   Status\n");
  for (int i = 0; i < num_tasks; i++) {
    printf("%-4d %-21s %-10d %s\n",
           tasks[i].id,
           tasks[i].title,
           tasks[i].priority,
           tasks[i].done ? "done" : "not done");
  }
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
