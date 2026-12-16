/* create-demo.c: 现场演示 —— main 中如何存放链表（头指针 head）
   运行（macOS）: clang -std=c11 create-demo.c && ./a.out
   要点: 链表在 main 里就是一个头指针；head 指向第一个结点，NULL 表示空链表. */
#include <stdio.h>
#include <stdlib.h>

struct node {
  int value;
  struct node *next;
};

struct node* insert_head(struct node *head, struct node *nnode);

int main(void)
{
  struct node *head = NULL;   /* 空链表：head 不指向任何结点 */
  int values[] = {1, 2, 3, 4, 5, 6, 7};

  for (int i = sizeof(values) / sizeof(values[0]) - 1; i >=0; i--) {
    struct node *ptr_node = malloc(sizeof(struct node));
    ptr_node->value = values[i];
    ptr_node->next = head;
    head = ptr_node;
  }

  struct node *tail = head;
  while (tail != NULL && tail->next != NULL) {
    tail = tail->next;
  }
  tail->next = head; // 变成循环链表

  struct node *iter = tail;
  while (iter->next != iter) {
    for (int i = 1; i <= 2; i++) {
      iter = iter->next;
    }
    struct node *dead = iter->next;
    printf("kill: %d\n", dead->value);
    iter->next = iter->next->next;
    free(dead);
  }

  printf("Alive node is: %d\n", iter->value);
  return 0;
}

void free_list(struct node *head) {
  while (head != NULL) {
    struct node *p = head;
    head = head->next;
    free(p); p = NULL;
  }
}