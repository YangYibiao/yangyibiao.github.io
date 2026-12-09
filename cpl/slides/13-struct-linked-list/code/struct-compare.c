/* struct-compare.c: 演示结构体能整体赋值、不能整体比较
   运行: clang -std=c11 struct-compare.c && ./a.out
   期望输出: a.name=C罗 a.score=900
             same
   说明: 下面注释掉的 if (a == b) 是编译错误 (GCC: invalid operands to binary '==');
         C 只提供整体赋值, 比较必须逐成员进行. */
#include <stdio.h>
#include <string.h>

#define NAME_LEN 25

struct player {
  char name[NAME_LEN + 1];
  int score;
};

int main(void)
{
  struct player a = {"C罗", 900}, b;

  b = a;                          /* OK: 整体赋值 (数组也一起复制) */
  printf("a.name=%s a.score=%d\n", a.name, a.score);

  /* if (a == b) printf("same\n");   编译错误: 结构体不能用 == 比较 */

  if (strcmp(a.name, b.name) == 0 && a.score == b.score) {
    printf("same\n");             /* 正确做法: 逐成员比较 */
  }
  return 0;
}
