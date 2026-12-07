/* filter-array.c: 原地删除负数 */
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int n;

    scanf("%d", &n);

    int *a = malloc(n * sizeof(int));
    if (a == NULL) {
        printf("内存不足\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);

    int write = 0;
    for (int read = 0; read < n; read++) {
        if (a[read] >= 0)
            a[write++] = a[read];
    }

    for (int i = 0; i < write; i++)
        printf("%d ", a[i]);
    printf("\ncount = %d\n", write);

    free(a);
    a = NULL;
    return 0;
}
