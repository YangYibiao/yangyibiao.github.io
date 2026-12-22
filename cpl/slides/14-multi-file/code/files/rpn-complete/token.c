/* token.c: 从标准输入读取 RPN 的下一个记号 */
#include <ctype.h>
#include <stdio.h>
#include "token.h"

int get_token(void)
{
    int ch;

    while ((ch = getchar()) != EOF && isspace(ch))
        ;

    if (ch == EOF)
        return EOF;

    if (isdigit(ch)) {
        int value = ch - '0';
        while ((ch = getchar()) != EOF && isdigit(ch))
            value = value * 10 + (ch - '0');
        if (ch != EOF)
            ungetc(ch, stdin);
        return value;
    }

    return ch;
}
