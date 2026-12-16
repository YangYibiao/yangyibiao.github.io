/* argv-demo.c: 打印 argc 与 argv */
#include <stdio.h>

// void printargv(char **pp, int n) {
//   for (int i = 0; i < n; i++) {
//     printf("argv[%d] = \"%s\"\n", i, pp[i]);
//   }
// }

int main(int argc, char *argv[])
{
  printf("number of arguments (including program name): %d\n", argc);
  // printargv(argv, argc);

  for (int i = 0; i < argc; i++)
    printf("argv[%d] = \"%s\"\n", i, argv[i]);

  return 0;
}
