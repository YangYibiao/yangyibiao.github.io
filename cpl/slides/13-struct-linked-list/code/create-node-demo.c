/* create-node-demo.c: 现场演示 —— create_node 函数与 main 调用
   运行（macOS）: clang -std=c11 create-node-demo.c && ./a.out
   要点: create_node 返回结点地址；main 用头指针 head 接住它并释放. */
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
  head = create_node(10);            /* head 接住结点地址 */
  if (head == NULL) return 1;

  printf("%d\n", head->value);       /* 输出 10 */

  free(head);                        /* 用完释放 */
  return 0;
}
