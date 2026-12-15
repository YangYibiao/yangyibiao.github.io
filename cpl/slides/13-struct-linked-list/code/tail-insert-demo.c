/* tail-insert-demo.c: 现场演示 —— main 中尾插，first 不变
   运行（macOS）: clang -std=c11 tail-insert-demo.c && ./a.out
   要点: 先找尾结点；空链表时新结点成为 first 指向的第一个结点. */
#include <stdio.h>
#include <stdlib.h>

struct node {
  int value;
  struct node *next;
};

int main(void)
{
  struct node *first = NULL;

  int vals[] = {10, 20, 30};
  for (int i = 0; i < 3; i++) {
    struct node *new_node = malloc(sizeof(struct node));
    if (new_node == NULL) return 1;
    new_node->value = vals[i];
    new_node->next = NULL;

    if (first == NULL) {
      first = new_node;        /* 空链表：新结点就是第一个结点 */
    } else {
      struct node *p = first;
      while (p->next != NULL)
        p = p->next;           /* 找尾 */
      p->next = new_node;      /* 接在末尾；first 不变 */
    }
  }

  printf("尾插 10、20、30 后: ");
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
