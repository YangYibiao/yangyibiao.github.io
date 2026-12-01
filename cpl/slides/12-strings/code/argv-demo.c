/* argv-demo.c: 打印 argc 与 argv */
#include <stdio.h>

int main(int argc, char *argv[])
{
  printf("number of arguments (including program name): %d\n", argc);

  for (int i = 0; i < argc; i++)
    printf("argv[%d] = \"%s\"\n", i, argv[i]);

  return 0;
}
