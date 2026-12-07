/* task-filter-array.c: 原地删除负数
   任务: 读入 n, 用 malloc 申请 n 个 int, 再读入 n 个整数;
         原地删除所有负数(不能新建数组), 保持剩余元素相对顺序;
         输出剩余元素和个数, 最后 free.
   样例输入:
   8
   3 -1 5 -2 -7 4 0 -3
   样例输出:
   3 5 4 0
   count = 4
   提示: read 负责扫描, write 指向下一个保留位置; 遇到负数跳过.
   在 TODO 处补完代码. */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n;
    scanf("%d", &n);

    int *a = NULL;

    /* TODO: 用 malloc 申请 n 个 int, 并检查 NULL */

    /* TODO: 读入 n 个整数 */
    /* TODO: 原地删除负数, 用 write 记录保留位置 */
    /* TODO: 输出前 write 个元素和 count */
    printf("\n");

    /* TODO: free(a); a = NULL; */
    return 0;
}
