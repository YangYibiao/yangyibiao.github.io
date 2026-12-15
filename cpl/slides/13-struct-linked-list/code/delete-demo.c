/* delete-demo.c: 现场演示 —— main 中删除结点，观察头指针 first 的变化
   运行（macOS）: clang -std=c11 delete-demo.c && ./a.out
   要点: 删除中间结点用 prev 绕过 cur；删除头结点要更新 first. */
#include <stdio.h>
#include <stdlib.h>

struct node {
  int value;
  struct node *next;
};

static void print_list(struct node *list)
{
  for (struct node *p = list; p != NULL; p = p->next)
    printf("%d ", p->value);
  printf("\n");
}

int main(void)
{
  /* 先尾插建 10 -> 20 -> 30 */
  struct node *first = NULL;
  int vals[] = {10, 20, 30};
  for (int i = 0; i < 3; i++) {
    struct node *new_node = malloc(sizeof(struct node));
    if (new_node == NULL) return 1;
    new_node->value = vals[i];
    new_node->next = NULL;
    if (first == NULL) {
      first = new_node;
    } else {
      struct node *p = first;
      while (p->next != NULL) p = p->next;
      p->next = new_node;
    }
  }

  printf("删除前: "); print_list(first);

  /* 删除中间结点 20：prev 绕过 cur */
  struct node *cur = first, *prev = NULL;
  while (cur != NULL && cur->value != 20) {
    prev = cur;
    cur = cur->next;
  }
  if (cur != NULL) {
    if (prev == NULL) first = cur->next;
    else prev->next = cur->next;
    free(cur);
  }
  printf("删除 20 后: "); print_list(first);

  /* 删除头结点 10：first 要后移 */
  cur = first; prev = NULL;
  while (cur != NULL && cur->value != 10) {
    prev = cur;
    cur = cur->next;
  }
  if (cur != NULL) {
    if (prev == NULL) first = cur->next;  /* 头结点：更新 first */
    else prev->next = cur->next;
    free(cur);
  }
  printf("删除头结点 10 后: "); print_list(first);

  /* 释放剩余结点 */
  while (first != NULL) {
    struct node *p = first;
    first = first->next;
    free(p);
  }
  return 0;
}
