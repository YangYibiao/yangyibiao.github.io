/* create-demo.c: 现场演示 —— main 中如何存放链表（头指针 first）
   运行（macOS）: clang -std=c11 create-demo.c && ./a.out
   要点: 链表在 main 里就是一个头指针；first 指向第一个结点，NULL 表示空链表. */
#include <stdio.h>
#include <stdlib.h>

struct node {
  int value;
  struct node *next;
};

int main(void)
{
  struct node *first = NULL;   /* 空链表：first 不指向任何结点 */

  /* 创建第一个结点 */
  struct node *new_node = malloc(sizeof(struct node));
  if (new_node == NULL) {
    printf("内存不足\n");
    return 1;
  }
  new_node->value = 10;
  new_node->next = NULL;

  /* 把结点挂到链表：first 指向第一个结点 */
  first = new_node;

  printf("first->value = %d\n", first->value);
  printf("first == new_node: %s\n", first == new_node ? "是" : "否");
  printf("first->next == NULL: %s\n", first->next == NULL ? "是" : "否");

  /* 释放 */
  free(first);
  first = NULL;
  return 0;
}
