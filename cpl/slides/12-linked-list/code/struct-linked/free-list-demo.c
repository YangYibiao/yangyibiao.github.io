/* free-list-demo.c: 现场演示 —— free_list 释放整条链表
   运行（macOS）: clang -std=c11 free-list-demo.c && ./a.out
   要点: 先保存 next 的地址，再 free 当前结点；释放后 head 置 NULL. */
#include <stdio.h>
#include <stdlib.h>

struct node {
  int value;
  struct node *next;
};

struct node *create_node(int value)
{
  struct node *p = malloc(sizeof(struct node));
  if (p == NULL) return NULL;
  p->value = value;
  p->next = NULL;
  return p;
}

void free_list(struct node *head)
{
  while (head != NULL) {
    struct node *p = head;   /* 用 p 记住当前结点的地址 */
    head = head->next;       /* ① 先保存下一个结点的地址 */
    printf("free %d @ %p\n", p->value, (void *)p);
    free(p);                 /* ② 再释放当前结点 */
  }
}

int main(void)
{
  struct node *head = create_node(10);
  if (head == NULL) return 1;
  head->next = create_node(20);
  if (head->next == NULL) { free(head); return 1; }
  head->next->next = create_node(30);
  if (head->next->next == NULL) { free_list(head); return 1; }

  printf("释放前: ");
  for (struct node *p = head; p != NULL; p = p->next)
    printf("%d ", p->value);
  printf("\n");

  free_list(head);
  head = NULL;               /* 防止野指针 */
  printf("释放后: head = %p\n", (void *)head);
  return 0;
}
