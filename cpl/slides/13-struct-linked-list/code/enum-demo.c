/* enum-demo.c: 枚举值与名字的对应 */
#include <stdio.h>

enum suit { CLUBS, DIAMONDS, HEARTS, SPADES };

const char *suit_name(enum suit s)
{
    switch (s) {
    case CLUBS:    return "CLUBS";
    case DIAMONDS: return "DIAMONDS";
    case HEARTS:   return "HEARTS";
    case SPADES:   return "SPADES";
    }
    return "UNKNOWN";
}

int main(void)
{
    for (int i = CLUBS; i <= SPADES; i++)
        printf("%d -> %s\n", i, suit_name((enum suit)i));

    return 0;
}
