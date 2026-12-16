/* delete-demo.c: 现场演示 —— main 中删除结点，观察头指针 head 的变化
   运行（macOS）: clang -std=c11 delete-demo.c && ./a.out
   要点: 删除中间结点用 prev 绕过 cur；删除头结点要更新 head. */
#include <stdio.h>
#include <stdlib.h>

struct node {
  int value;
  struct node *next;
};

static void print_list(struct node *head)
{
  for (struct node *p = head; p != NULL; p = p->next)
    printf("%d ", p->value);
  printf("\n");
}

struct node * remove_node(struct node *head, int key) {
  struct node *curr = head;
  struct node *prev = NULL;
  while (curr != NULL && curr->value != key) {
    prev = curr;     curr = curr->next;
  }

  // cur == NULL or cur->value == key;
  if (curr != NULL) {
    if (prev != NULL) {
      prev->next = curr->next;
    } else {
      head = curr->next;
    }
    free(curr);
    curr = NULL;
  }
  return head;
}

int main(void)
{
  /* 先尾插建 10 -> 20 -> 30 */
  struct node *head = NULL;
  int vals[] = {10, 20, 30};
  for (int i = 0; i < 3; i++) {
    struct node *new_node = malloc(sizeof(struct node));
    if (new_node == NULL) return 1;
    new_node->value = vals[i];
    new_node->next = NULL;
    if (head == NULL) {
      head = new_node;
    } else {
      struct node *p = head;
      while (p->next != NULL) p = p->next;
      p->next = new_node;
    }
  }

  printf("删除前: "); print_list(head);

  head = remove_node(head, 10);

  print_list(head);


  // /* 删除中间结点 20：prev 绕过 cur */
  // struct node *cur = head, *prev = NULL;
  // while (cur != NULL && cur->value != 20) {
  //   prev = cur;
  //   cur = cur->next;
  // }
  // if (cur != NULL) {
  //   if (prev == NULL) head = cur->next;
  //   else prev->next = cur->next;
  //   free(cur);
  // }
  // printf("删除 20 后: "); print_list(head);

  // /* 删除头结点 10：head 要后移 */
  // cur = head; prev = NULL;
  // while (cur != NULL && cur->value != 10) {
  //   prev = cur;
  //   cur = cur->next;
  // }
  // if (cur != NULL) {
  //   if (prev == NULL) head = cur->next;  /* 头结点：更新 head */
  //   else prev->next = cur->next;
  //   free(cur);
  // }
  // printf("删除头结点 10 后: "); print_list(head);

  // /* 释放剩余结点 */
  // while (head != NULL) {
  //   struct node *p = head;
  //   head = head->next;
  //   free(p);
  // }
  return 0;
}
