/* head-insert-demo.c: 现场演示 —— main 中头插，观察 first 的变化
   运行（macOS）: clang -std=c11 head-insert-demo.c && ./a.out
   要点: 头插后 first 总是指向新的第一个结点. */
#include <stdio.h>
#include <stdlib.h>

struct node {
  int value;
  struct node *next;
};

int main(void)
{
  struct node *first = NULL;   /* 空链表 */

  int vals[] = {10, 20};
  for (int i = 0; i < 2; i++) {
    struct node *new_node = malloc(sizeof(struct node));
    if (new_node == NULL) return 1;
    new_node->value = vals[i];
    new_node->next = first;    /* ① 接上旧链表 */
    first = new_node;          /* ② first 指向新结点 */
  }

  printf("头插 10、20 后: ");
  for (struct node *p = first; p != NULL; p = p->next)
    printf("%d ", p->value);
  printf("\n");

  /* 释放 */
  while (first != NULL) {
    struct node *p = first;
    first = first->next;
    free(p);
  }
  return 0;
}
