/* skeleton.c: 链表课堂编码骨架 (链表一 / 链表二 共用本文件)
 * 任务: 按注释分组, 只写各函数体, 不要改 main.
 *       链表一: 头插/尾插/打印/删除所有指定值; 链表二: 反转/合并两个有序链表.
 * 样例: main 的期望输出依次为 20 10 30 → 20 30 → 30 20.
 * 提示: 头插只需两条语句; 尾插先找尾; 删除要处理头结点; 反转先存 next 再改方向. */
#include <stdio.h>
#include <stdlib.h>

struct node {
  int value;
  struct node *next;
};

/* ===== 链表（一）: 头插、尾插、打印与删除 ===== */

/* 头插: 新建 value 为 n 的结点, 插到 head 开头, 返回新的头指针 */
struct node *insert_front(struct node *head, int n) {
  /* TODO */
}

/* 尾插: 新建 value 为 n 的结点, 接到 head 末尾, 返回头指针 */
struct node *append(struct node *head, int n) {
  /* TODO */
}

/* 从头到尾打印每个结点的 value */
void print_list(struct node *head) {
  /* TODO */
}

/* 删除链表中所有值为 n 的结点, 返回新的头指针 */
struct node *remove_all(struct node *head, int n) {
  /* TODO */
}

/* ===== 链表（二）: 反转与合并 ===== */

/* 反转链表, 返回新的头指针 */
struct node *reverse(struct node *head) {
  /* TODO */
}

/* 合并两个有序链表 (只改指针, 不新建结点), 返回合并后的头指针 */
struct node *merge_sorted(struct node *a, struct node *b) {
  /* TODO */
}

int main(void) {
  struct node *head = NULL;

  /* 链表（一）: 头插 10、20, 再尾插 30; 期望输出: 20 10 30 */
  head = insert_front(head, 10);
  head = insert_front(head, 20);
  head = append(head, 30);
  print_list(head);

  /* 链表（一）: 删除所有 10; 期望输出: 20 30 */
  head = remove_all(head, 10);
  print_list(head);

  /* 链表（二）: 反转; 期望输出: 30 20 */
  head = reverse(head);
  print_list(head);

  return 0;
}
