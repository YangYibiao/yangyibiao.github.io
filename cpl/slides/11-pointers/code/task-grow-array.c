/* task-grow-array.c: 读入到 0 为止，动态扩容
   任务: 实现 read_until_zero.
   要求:
   - 初始容量为 4, malloc 后检查 NULL
   - 读整数直到 0 (0 不保存)
   - 容量满时: malloc 一个双倍大小的新数组, 复制旧元素,
     然后 free 旧数组, 再继续追加
   - 函数返回最终数组, 通过 out_count 返回元素个数
   - 最终数组由 main free; 扩容失败要清理并返回 NULL
   不要使用 realloc，练习“新 malloc + 复制 + free 旧”.
   样例输入: 3 5 8 0
   样例输出: 3 5 8
             count = 3 */
#include <stdio.h>
#include <stdlib.h>

int *read_until_zero(int *out_count)
{
    /* TODO: 初始 malloc(4 * sizeof(int)), 检查 NULL */
    /* TODO: 读入直到 0; 满时 malloc 新数组、复制、free 旧数组 */
    /* TODO: 设置 *out_count, 返回数组 */
    return NULL;
}

int main(void)
{
    int count;
    int *a = read_until_zero(&count);
    if (a == NULL) {
        printf("内存不足\n");
        return 1;
    }

    for (int i = 0; i < count; i++)
        printf("%d ", a[i]);
    printf("\ncount = %d\n", count);

    free(a);
    a = NULL;
    return 0;
}
