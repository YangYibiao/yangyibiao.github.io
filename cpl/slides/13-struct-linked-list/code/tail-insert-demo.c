/* tail-insert-demo.c: 现场演示 —— main 中尾插，head 不变
   运行（macOS）: clang -std=c11 tail-insert-demo.c && ./a.out
   要点: 先找尾结点；空链表时新结点成为 head 指向的第一个结点. */
#include <stdio.h>
#include <stdlib.h>

struct node {
  int value;
  struct node *next;
};

int main(void)
{
  struct node *head = NULL;

  int vals[] = {10, 20, 30};
  for (int i = 0; i < 3; i++) {
    struct node *new_node = malloc(sizeof(struct node));
    if (new_node == NULL) return 1;
    new_node->value = vals[i];
    new_node->next = NULL;

    if (head == NULL) {
      head = new_node;        /* 空链表：新结点就是第一个结点 */
    } else {
      struct node *p = head;
      while (p->next != NULL)
        p = p->next;           /* 找尾 */
      p->next = new_node;      /* 接在末尾；head 不变 */
    }
  }

  printf("尾插 10、20、30 后: ");
  for (struct node *p = head; p != NULL; p = p->next)
    printf("%d ", p->value);
  printf("\n");

  /* 释放 */
  while (head != NULL) {
    struct node *p = head;
    head = head->next;
    free(p);
  }
  return 0;
}
