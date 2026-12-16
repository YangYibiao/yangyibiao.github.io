/* task-grow-array.c: 读入到 0 为止，动态扩容 */
#include <stdio.h>
#include <stdlib.h>

int *read_until_zero(int *out_count)
{
    int capacity = 4;
    int count = 0;
    int *a = malloc(capacity * sizeof(int));
    if (a == NULL)
        return NULL;

    int x;
    while (scanf("%d", &x) == 1 && x != 0) {
        if (count == capacity) {
            int new_capacity = capacity * 2;
            int *new_a = malloc(new_capacity * sizeof(int));
            if (new_a == NULL) {
                free(a);
                return NULL;
            }

            for (int i = 0; i < count; i++)
                new_a[i] = a[i];

            free(a);                 /* 旧数组不再需要 */
            a = new_a;
            capacity = new_capacity;
        }
        a[count++] = x;
    }

    *out_count = count;
    return a;                        /* 最终由 main free */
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
