#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define BAD_MAX(a, b) a > b ? a : b

int main(void)
{
    int p = 3, q = 5, r = 1, s = 2;
    int x = MAX(p + q, r + s);

    int i = 1, j = 2;
    x = MAX(i++, j);          /* i++ 会被展开两次 */

    x = 8 / BAD_MAX(2, 4);    /* 没有括号, 运算顺序被改变 */

    return 0;
}
