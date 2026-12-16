/* enum-demo.c: 枚举值与名字的对应（运动员运动类型） */
#include <stdio.h>

enum sport {
    TENNIS = 'T',
    FOOTBALL = 'F',
    SWIMMING = 'S',
    SKIING = 'K',
    BASKETBALL = 'B'
};

const char *sport_name(enum sport s)
{
    switch (s) {
    case TENNIS:     return "TENNIS";
    case FOOTBALL:   return "FOOTBALL";
    case SWIMMING:   return "SWIMMING";
    case SKIING:     return "SKIING";
    case BASKETBALL: return "BASKETBALL";
    }
    return "UNKNOWN";
}

int main(void)
{
    enum sport all[] = {TENNIS, FOOTBALL, SWIMMING, SKIING, BASKETBALL};

    for (int i = 0; i < 5; i++)
        printf("%c -> %s\n", all[i], sport_name(all[i]));

    return 0;
}
