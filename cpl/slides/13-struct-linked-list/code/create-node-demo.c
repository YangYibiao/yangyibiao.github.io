/* create-node-demo.c: 现场演示 —— create_node 函数与 main 调用
   运行（macOS）: clang -std=c11 create-node-demo.c && ./a.out
   要点: create_node 返回结点地址；main 用头指针 head 接住它. */
#include <stdio.h>
#include <stdlib.h>

struct node {
  int value;
  struct node *next;
};

struct node *create_node(int value)
{
  struct node *p_node = malloc(sizeof(struct node));
  if (p_node == NULL)
    return NULL;
  p_node->value = value;
  p_node->next = NULL;
  return p_node;
}

int main(void)
{
  struct node *head = NULL;          /* 空链表 */
  head = create_node(10);            /* head 指向第一个结点 */
  if (head == NULL) return 1;

  struct node *second = create_node(20);
  if (second == NULL) {
    free(head);
    return 1;
  }
  second->next = head;               /* 把 20 接在 10 前面 */
  head = second;                     /* 更新头指针 */

  for (struct node *p = head; p != NULL; p = p->next)
    printf("%d -> ", p->value);
  printf("NULL\n");

  /* 释放：从头依次释放 */
  while (head != NULL) {
    struct node *p = head;
    head = head->next;
    free(p);
  }
  return 0;
}
