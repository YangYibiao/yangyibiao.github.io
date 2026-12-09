/* sizeof-node.c: 查看 struct node 的大小和成员偏移（对齐填充）
   运行: clang -std=c11 sizeof-node.c && ./a.out
   x86-64 下通常: sizeof = 16, value @ 0, next @ 8 (中间 4B 填充). */
#include <stdio.h>
#include <stddef.h>

struct node {
  int value;
  struct node *next;
};

int main(void)
{
  printf("sizeof(struct node) = %zu\n", sizeof(struct node));
  printf("value @ %zu\n", offsetof(struct node, value));
  printf("next  @ %zu\n", offsetof(struct node, next));
  return 0;
}
