/* create-demo.c: 现场演示 —— main 中如何存放链表（头指针 head）
   运行（macOS）: clang -std=c11 create-demo.c && ./a.out
   要点: 链表在 main 里就是一个头指针；head 指向第一个结点，NULL 表示空链表. */
#include <stdio.h>
#include <stdlib.h>

struct node {
  int value;
  struct node *next;
};

int main(void)
{
  struct node *head = NULL;   /* 空链表：head 不指向任何结点 */

  /* 创建第一个结点 */
  struct node *new_node = malloc(sizeof(struct node));
  if (new_node == NULL) {
    printf("内存不足\n");
    return 1;
  }
  new_node->value = 10;
  new_node->next = NULL;

  /* 把结点挂到链表：head 指向第一个结点 */
  head = new_node;

  printf("head->value = %d\n", head->value);
  printf("head == new_node: %s\n", head == new_node ? "是" : "否");
  printf("head->next == NULL: %s\n", head->next == NULL ? "是" : "否");

  /* 释放 */
  free(head);
  head = NULL;
  return 0;
}
