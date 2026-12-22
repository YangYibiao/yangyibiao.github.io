/* calc.c: RPN 计算器主程序
   输入形如 "30 5 - 7 *"，读到 EOF 后输出栈顶结果. */
#include <stdio.h>
#include "stack.h"
#include "token.h"

int main(void)
{
    int token, op1, op2;

    while ((token = get_token()) != EOF) {
        if (token == '+' || token == '-' || token == '*' || token == '/') {
            op2 = pop();
            op1 = pop();
            switch (token) {
            case '+': push(op1 + op2); break;
            case '-': push(op1 - op2); break;
            case '*': push(op1 * op2); break;
            case '/':
                if (op2 == 0) {
                    fprintf(stderr, "Error: divide by zero\n");
                    return 1;
                }
                push(op1 / op2);
                break;
            }
        } else {
            push(token);
        }
    }

    if (!is_empty())
        printf("%d\n", pop());

    return 0;
}
