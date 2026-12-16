/* union-demo.c: 演示 union 共用内存（int 与 char[4]）
   运行（macOS）: clang -std=c11 union-demo.c && ./a.out
   x86-64 小端下: sizeof = 4; u.i = 0x44434241 时字节为 'A' 'B' 'C' 'D'. */
#include <stdio.h>

union value {
    int i; // 4B
    char c[4]; // 4B
};

int main(void)
{
    union value u;

    printf("sizeof(union value) = %zu\n", sizeof(union value));

    u.i = 0x44434241;
    printf("u.i = %d\n", u.i);
    printf("u.i = 0x%08X\n", u.i);
    printf("chars: %c %c %c %c\n", u.c[0], u.c[1], u.c[2], u.c[3]);
    printf("bytes: 0x%02X 0x%02X 0x%02X 0x%02X\n",
           (unsigned char)u.c[0], (unsigned char)u.c[1],
           (unsigned char)u.c[2], (unsigned char)u.c[3]);

    u.c[0] = 'W';
    printf("after c[0]='W': u.i = 0x%08X\n", u.i);

    return 0;
}
