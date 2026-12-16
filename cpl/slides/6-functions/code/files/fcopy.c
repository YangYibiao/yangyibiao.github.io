/* fcopy.c: 把源文件复制到目标文件（二进制安全）
   运行（macOS）: clang -std=c11 fcopy.c -o fcopy && ./fcopy a.txt b.txt
   要点: 命令行两个参数；"rb"/"wb" 打开；逐个字符读到 EOF；两个文件都 fclose. */
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
  FILE *source_fp, *dest_fp;
  int ch;

  if (argc != 3) {
    fprintf(stderr, "用法: fcopy 源文件 目标文件\n");
    exit(EXIT_FAILURE);
  }

  if ((source_fp = fopen(argv[1], "rb")) == NULL) {
    fprintf(stderr, "打不开 %s\n", argv[1]);
    exit(EXIT_FAILURE);
  }

  if ((dest_fp = fopen(argv[2], "wb")) == NULL) {
    fprintf(stderr, "打不开 %s\n", argv[2]);
    fclose(source_fp);
    exit(EXIT_FAILURE);
  }

  while ((ch = getc(source_fp)) != EOF)
    putc(ch, dest_fp);

  fclose(source_fp);
  fclose(dest_fp);
  printf("复制完成\n");
  return 0;
}
