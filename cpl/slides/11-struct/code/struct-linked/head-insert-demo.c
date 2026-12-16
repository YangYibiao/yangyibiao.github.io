/* head-insert-demo.c: 现场演示 —— main 中头插，观察 head 的变化
   运行（macOS）: clang -std=c11 head-insert-demo.c && ./a.out
   要点: 头插后 head 总是指向新的第一个结点. */
#include <stdio.h>
#include <stdlib.h>

struct node {
  int value;
  struct node *next;
};

struct node * create_node(int value) {
  struct node *p_node = malloc(sizeof(struct node));
  p_node->value = value;
  p_node->next = NULL;
  printf("[create_node]address of new node: %p\n", p_node);
  return p_node;
}

void print_list(struct node *head) {
  struct node *p_iter = head;
  while (p_iter != NULL) {
    printf("[%d, %p]\n", p_iter->value, p_iter->next);
    p_iter = p_iter->next;
  }
}
struct node *insert(struct node *head, struct node *new_node) {
  new_node->next = head;
  return new_node;
}

struct node *append(struct node *head, struct node *new_node) {
  if (head == NULL) {
    head = new_node;
    return head;
  }

  struct node *p_iter = head;
  while (p_iter->next != NULL) {
    p_iter = p_iter->next;
  }

  p_iter->next = new_node;
  return head;
}

int main(void)
{
  struct node *head = NULL;   /* 空链表 */
  int values[] = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100};

  for (int i = 0; i < sizeof(values) / sizeof(values[0]); i++) {
    printf("head: %p\n", head);
    struct node *new_node = create_node(values[i]);
    head = insert(head, new_node);
    // head = append(head, new_node);
  }

  print_list(head);
  
  // /* 释放 */
  // while (head != NULL) {
  //   struct node *p = head;
  //   head = head->next;
  //   free(p);
  // }
  return 0;
}
