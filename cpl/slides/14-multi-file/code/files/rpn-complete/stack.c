/* stack.c: 栈的实现 */
#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

static int contents[STACK_SIZE];
static int top = 0;

void make_empty(void)
{
    top = 0;
}

int is_empty(void)
{
    return top == 0;
}

int is_full(void)
{
    return top == STACK_SIZE;
}

void push(int i)
{
    if (is_full()) {
        fprintf(stderr, "Error: stack overflow\n");
        exit(EXIT_FAILURE);
    }
    contents[top++] = i;
}

int pop(void)
{
    if (is_empty()) {
        fprintf(stderr, "Error: stack underflow\n");
        exit(EXIT_FAILURE);
    }
    return contents[--top];
}
