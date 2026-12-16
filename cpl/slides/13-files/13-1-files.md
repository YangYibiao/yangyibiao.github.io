---
password: "***REMOVED***"
presentation:
  margin: 0
  center: false
  transition: "convex"
  enableSpeakerNotes: true
  slideNumber: "c/t"
  navigationMode: "linear"
---

@import "../css/font-awesome-4.7.0/css/font-awesome.css"
@import "../css/theme/solarized.css"
@import "../css/logo.css"
@import "../css/font.css"
@import "../css/color.css"
@import "../css/margin.css"
@import "../css/table.css"
@import "../css/main.css"
@import "../plugin/zoom/zoom.js"
@import "../plugin/customcontrols/plugin.js"
@import "../plugin/customcontrols/style.css"
@import "../plugin/chalkboard/plugin.js"
@import "../plugin/chalkboard/style.css"
@import "../plugin/menu/menu.js"
@import "../js/anychart/anychart-core.min.js"
@import "../js/anychart/anychart-venn.min.js"
@import "../js/anychart/pastel.min.js"
@import "../js/anychart/venn-ml.js"
@import "https://cdn.bootcdn.net/ajax/libs/jquery/3.5.0/jquery.js"

<!-- slide data-notes="" -->

<div class="bottom20"></div>

# 智能程序设计（C语言）

<hr class="width50 center">

## 文件操作

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)

<!-- slide data-notes="" -->

##### 本讲路线图：打开 → 读写 → 关闭

---

<div style="font-size:0.7em;line-height:1.5;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
文件程序都遵循同一套路：<b>fopen 得到 FILE* → 检查 NULL → 读写 → fclose</b>.
</div>

<div style="display:flex;align-items:stretch;gap:14px;margin-top:12px;">

<div style="flex:1;padding:10px 12px;background:#f7f9fc;border:2px solid #268bd2;border-radius:8px;">
<div class="col-label">① 打开 / 关闭</div>
<code>fopen</code> / <code>fclose</code><br>
模式 <code>r / w / a / b</code><br>
检查返回值 <code>NULL</code>
</div>

<div style="flex:1;padding:10px 12px;background:#fdf6e3;border:2px solid #b58900;border-radius:8px;">
<div class="col-label">② 读写</div>
文本: <code>fprintf/fscanf</code><br>
行: <code>fgets/fputs</code><br>
字符: <code>fgetc/fputc</code><br>
块: <code>fread/fwrite</code>
</div>

<div style="flex:1;padding:10px 12px;background:#eef4e6;border:2px solid #859900;border-radius:8px;">
<div class="col-label">③ 定位与检查</div>
<code>fseek / ftell / rewind</code><br>
用返回值判断结束<br>
不要 <code>while (!feof(fp))</code>
</div>

</div>

<div style="margin-top:12px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
本讲演示: <code>textfile-demo.c</code> (文本读写) → <code>fcopy.c</code> (文件复制) → <code>taskreset.c</code> (二进制记录更新).
</div>

</div>

---

<!-- slide data-notes="" -->

##### 文件与流: FILE* 是文件的句柄

---

<div style="font-size:0.7em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
数据只在内存里，程序退出就没了；文件让数据<b>持久化</b>。C 通过“流”访问文件，程序里用 <code>FILE *</code> 表示一个流.
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:10px;">

<div style="flex:1.05;min-width:0;">

```C
#include <stdio.h>

FILE *fp;                  /* 文件指针（句柄） */
fp = fopen("in.txt", "r"); /* 打开文件，得到 FILE* */
```

<div style="margin-top:6px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>标准流（程序启动时已打开，不用 fopen/fclose）:</b><br>
<code>stdin</code> 标准输入（默认键盘）<br>
<code>stdout</code> 标准输出（默认屏幕）<br>
<code>stderr</code> 标准错误（默认屏幕）
</div>

</div>

<div style="flex:0.95;min-width:0;">

<div style="padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>FILE * 是什么？</b><br>
它是 C 标准库给“流”的一个<b>句柄</b>：后续的读写函数（<code>fprintf</code>、<code>fscanf</code>、<code>fgets</code>、<code>fgetc</code>…）都要通过它操作文件.<br>
<code>fopen</code> 打开文件得到 <code>FILE *</code>；<code>fclose</code> 关闭它.
</div>

<div style="margin-top:8px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> 文件读写函数的第一个/某个参数通常就是 <code>FILE *</code>；<code>FILE *</code> 来自 <code>fopen</code>（或标准流）.
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 输入输出重定向（了解）

---

<div style="font-size:0.7em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>重定向是 shell / 操作系统的功能</b>：在程序启动前把标准输入/输出改接到文件；程序代码不用改，也不需要 <code>fopen/fclose</code>.
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:10px;">

<div style="flex:1.05;min-width:0;">

```console
$ ./prog < in.txt          # 标准输入改为 in.txt
$ ./prog > out.txt         # 标准输出改为 out.txt
$ ./prog < in.txt > out.txt
$ ./prog > out.txt         # stderr 仍输出到屏幕
```

</div>

<div style="flex:0.95;min-width:0;">

<table style="width:100%;border-collapse:collapse;font-size:0.92em;">
<tr><th style="padding:3px 5px;border-bottom:1px solid #d6d6c8;text-align:left;">符号</th><th style="padding:3px 5px;border-bottom:1px solid #d6d6c8;text-align:left;">改变哪个流</th><th style="padding:3px 5px;border-bottom:1px solid #d6d6c8;text-align:left;">程序里的函数</th></tr>
<tr><td style="padding:3px 5px;"><code>&lt;</code></td><td style="padding:3px 5px;"><code>stdin</code></td><td style="padding:3px 5px;"><code>scanf/getchar</code></td></tr>
<tr><td style="padding:3px 5px;"><code>&gt;</code></td><td style="padding:3px 5px;"><code>stdout</code></td><td style="padding:3px 5px;"><code>printf/putchar</code></td></tr>
</table>

<div style="margin-top:6px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键: 重定向 ≠ <code>FILE *</code> 文件操作</b><br>
重定向由 shell 发起，程序仍用 <code>scanf/printf</code>；<br>
<code>FILE *</code> 是程序里 <code>fopen</code> 主动打开文件，用 <code>fprintf/fscanf/fgets</code> 等读写.
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 文本文件 vs 二进制文件

---

<div style="font-size:0.68em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
两种存法：文本按字符存，人能直接读；二进制按字节存，适合记录/结构体.
</div>

<div style="display:flex;align-items:flex-start;gap:16px;margin-top:9px;">

<div style="flex:1;padding:8px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>文本文件</b><br>
数字 32767 存成字符 <code>"32767"</code>（5 字节）<br>
读写函数: <code>fprintf/fscanf</code>、<code>fgets/fputs</code>、<code>fgetc/fputc</code><br>
打开模式不带 b: <code>"r" "w" "a"</code>
</div>

<div style="flex:1;padding:8px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>二进制文件</b><br>
32767 按整数二进制存（<code>short</code> 2 字节；<code>int</code> 通常 4 字节）<br>
读写函数: <code>fread/fwrite</code> 读写数组/结构体<br>
打开模式带 b: <code>"rb" "wb" "rb+"</code>
</div>

</div>

<div style="margin-top:8px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> 打开模式要和读写方式匹配；文件复制用 <code>"rb"/"wb"</code> 最安全（文本和二进制都能原样复制）.
</div>

</div>

---

<!-- slide data-notes="" -->

##### fopen / fclose: 打开与关闭

---

<div style="font-size:0.72em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
用 <code>fopen</code> 打开文件得到 <code>FILE *</code>；用完必须 <code>fclose</code>.
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:10px;">

<div style="flex:1.1;min-width:0;">

```C
FILE *fp = fopen("in.txt", "r");
if (fp == NULL) {
    printf("Can't open file\n");
    return 1;
}

/* 用 fp 读写 ... */

fclose(fp);
```

</div>

<div style="flex:0.9;min-width:0;">

- <code>fopen(name, mode)</code>：成功返回 <code>FILE *</code>，失败返回 <code>NULL</code>
- <b>打开后必须检查 <code>fp == NULL</code></b>
- 文件名可以带路径: <code>fopen("data/in.txt", "r")</code>
- <code>fclose(fp)</code>：关闭并刷新缓冲；成功返回 0，失败返回 <code>EOF</code>

<div style="margin-top:8px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> 打开检查 NULL；用完 fclose；已关闭的 <code>FILE *</code> 不能再用.
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 打开模式: r / w / a / +

---

<div style="font-size:0.66em;line-height:1.4;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
模式决定：能读还是写、文件不存在怎么办、原内容是否保留.
</div>

<table style="width:100%;border-collapse:collapse;margin-top:6px;font-size:0.95em;">
<tr><th style="padding:2px 6px;border-bottom:1px solid #d6d6c8;text-align:left;">模式</th><th style="padding:2px 6px;border-bottom:1px solid #d6d6c8;text-align:left;">含义</th></tr>
<tr><td style="padding:2px 6px;"><code>"r"</code></td><td style="padding:2px 6px;">读；文件必须存在</td></tr>
<tr><td style="padding:2px 6px;"><code>"w"</code></td><td style="padding:2px 6px;">写；不存在则创建，<b>存在则清空为 0 字节</b></td></tr>
<tr><td style="padding:2px 6px;"><code>"a"</code></td><td style="padding:2px 6px;">追加；不存在则创建，写入总在末尾</td></tr>
<tr><td style="padding:2px 6px;"><code>"r+"</code> / <code>"w+"</code> / <code>"a+"</code></td><td style="padding:2px 6px;">读写（r+ 文件必须存在；w+ 清空；a+ 追加）</td></tr>
</table>

<div style="margin-top:5px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
二进制模式在模式串中加 <code>b</code>：<code>"rb" "wb" "ab" "rb+" "wb+" "ab+"</code>.
</div>

<div style="margin-top:5px;padding:4px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>重点:</b> <code>"w"</code> 打开瞬间清空原文件；只想追加用 <code>"a"</code>；原地更新已有文件用 <code>"r+"/"rb+"</code>.
</div>

```C
FILE *fp = fopen("grades.txt", "w");  /* 旧内容立即被清空! */
```

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-files/code/files/wtrunc.c" style="display:inline-block;margin-top:6px;padding:4px 11px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 wtrunc.c</a>

</div>

---

<!-- slide data-notes="" -->

##### 格式化文本读写: fprintf / fscanf

---

<div style="font-size:0.7em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
用法和 <code>printf / scanf</code> 一样，只是在第一个参数多一个流 <code>FILE *</code>.
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:10px;">

<div style="flex:1.15;min-width:0;">

```C
fprintf(fp, "%s %d %c\n", name, age, sport);
fscanf(fp, "%31s %d %c", name, &age, &sport);
```

</div>

<div style="flex:0.85;min-width:0;">

- <code>fprintf</code>：返回写入的字符数；出错返回负值
- <code>fscanf</code>：返回成功匹配并赋值的项数；第一次转换前遇到末尾/错误返回 <code>EOF</code>
- 写文本文件常用 <code>fprintf</code>；读回常用 <code>fscanf</code>

<div style="margin-top:8px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> 检查 <code>fscanf</code> 返回值是否等于期望项数（3 项就写 <code>== 3</code>）.
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 演示: 写文件再读回（textfile-demo.c）

---

<div class="demo-textfile" style="font-size:0.62em;line-height:1.4;text-align:left;">
<style>.demo-textfile pre code{font-size:13px!important;line-height:1.15!important;max-height:none!important;overflow:visible!important;}</style>

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.2;min-width:0;">

```C
#include <stdio.h>

int main(void)
{
  FILE *fp = fopen("players.txt", "w");
  if (fp == NULL) { printf("打不开\n"); return 1; }
  fprintf(fp, "C罗 41 F\n");
  fprintf(fp, "梅西 39 F\n");
  fclose(fp);

  fp = fopen("players.txt", "r");
  if (fp == NULL) { printf("打不开\n"); return 1; }
  char name[32];
  int age; char sport;
  while (fscanf(fp, "%31s %d %c",
                name, &age, &sport) == 3)
    printf("%s %d %c\n", name, age, sport);
  fclose(fp);
  return 0;
}
```

</div>

<div style="flex:0.8;min-width:0;">

<div class="col-label">运行结果</div>

```text
C罗 41 F
梅西 39 F
```

<div style="margin-top:6px;padding:5px 8px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b><br>
① 写用 <code>"w"</code>，读用 <code>"r"</code><br>
② 两次 fopen 都检查 <code>NULL</code><br>
③ 写完先 <code>fclose</code>，再重新 <code>fopen</code> 读<br>
④ 循环条件 <code>fscanf(...) == 3</code>
</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-files/code/files/textfile-demo.c" style="display:inline-block;margin-top:6px;padding:4px 11px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 textfile-demo.c</a>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 按行读写文本: fgets / fputs

---

<div style="font-size:0.7em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<code>fgets</code> 读一行文本，<code>fputs</code> 写字符串（不额外加换行）.
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:10px;">

<div style="flex:1.1;min-width:0;">

```C
char line[100];
while (fgets(line, sizeof(line), fp) != NULL) {
    /* line 可能包含结尾的 '\n' */
    printf("%s", line);
}
```

</div>

<div style="flex:0.9;min-width:0;">

- <code>fgets(line, n, fp)</code>：最多读 n-1 个字符；读到 <code>'\n'</code> 会保留；到达末尾/出错返回 <code>NULL</code>
- <code>fputs(str, fp)</code>：写入字符串，<b>不会</b>自动加 <code>'\n'</code>（<code>puts</code> 会）
- 去掉行尾换行：找到 <code>'\n'</code> 改写为 <code>'\0'</code>
- 不要用 <code>gets</code>（C11 已移除）

<div style="margin-top:8px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> 循环条件写 <code>fgets(...) != NULL</code>.
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 按字符读写: fgetc / fputc

---

<div style="font-size:0.7em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
逐个字符读写，文本/二进制流都可用；用 <code>EOF</code> 判断结束.
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:10px;">

<div style="flex:1.1;min-width:0;">

```C
int ch;                    /* 必须是 int! */
while ((ch = fgetc(fp)) != EOF) {
    fputc(ch, out);
}
```

</div>

<div style="flex:0.9;min-width:0;">

- <code>fgetc(fp)</code>：返回字符（<code>unsigned char</code> 转 <code>int</code>）或 <code>EOF</code>（负整数）
- <code>fputc(ch, fp)</code>：写入一个字符
- <code>getchar()</code> / <code>putchar(c)</code> 是 stdin / stdout 版本
- 不能用 <code>char</code> 接收（无法区分 EOF）

<div style="margin-top:8px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> 用 <code>int</code> 接收；循环条件 <code>!= EOF</code>.
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 演示: 文件复制（fcopy.c）

---

<div class="demo-fcopy" style="font-size:0.62em;line-height:1.35;text-align:left;">
<style>.demo-fcopy pre code{font-size:13px!important;line-height:1.15!important;max-height:none!important;overflow:visible!important;}</style>

<div style="display:flex;align-items:flex-start;gap:16px;">

<div style="flex:1.35;min-width:0;">

```C
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
  FILE *source_fp, *dest_fp;
  int ch;

  if (argc != 3) {
    fprintf(stderr, "用法: fcopy 源 目标\n");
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
```

</div>

<div style="flex:0.9;min-width:0;">

<div class="col-label">运行</div>

```console
$ ./fcopy a.txt b.txt
复制完成
```

- <code>"rb"</code>/<code>"wb"</code> 二进制模式，文本/二进制都能原样复制
- 逐字符读到 <code>EOF</code>——文件循环的标准写法
- 两个 <code>fopen</code> 都判错；两个文件都 <code>fclose</code>

<div style="margin-top:6px;padding:5px 8px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> <code>int ch</code>；<code>getc(...) != EOF</code>；打开失败/关闭都要处理.
</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-files/code/files/fcopy.c" style="display:inline-block;margin-top:6px;padding:4px 11px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 fcopy.c</a>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 二进制块读写: fread / fwrite

---

<div style="font-size:0.68em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
一次读写一整块（数组/结构体记录）；主要用于二进制文件.
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:10px;">

<div style="flex:1.15;min-width:0;">

```C
size_t fread(void *ptr, size_t size,
             size_t nmemb, FILE *fp);
size_t fwrite(const void *ptr, size_t size,
              size_t nmemb, FILE *fp);
```

```C
struct player a[10];
n = fread(a, sizeof(a[0]), 10, fp);
fwrite(a, sizeof(a[0]), n, fp);
```

</div>

<div style="flex:0.85;min-width:0;">

- 参数：数组地址、每个元素字节数、元素个数、文件指针
- 返回值：实际读/写的元素个数；应检查是否等于预期
- 用二进制模式打开：<code>"rb"/"wb"/"rb+"</code>

<div style="margin-top:8px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> <code>sizeof(a[0])</code> + 元素个数；检查返回值.
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 文件定位: fseek / ftell / rewind

---

<div style="font-size:0.68em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
每个流有“文件位置”；读写后自动前进。需要跳转或回到开头时用定位函数.
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:10px;">

<div style="flex:1.15;min-width:0;">

```C
fseek(fp, offset, SEEK_SET);  /* 从开头 */
fseek(fp, offset, SEEK_CUR);  /* 从当前位置 */
fseek(fp, offset, SEEK_END);  /* 从末尾 */
long pos = ftell(fp);         /* 当前位置 */
rewind(fp);                   /* 回到开头 */
```

</div>

<div style="flex:0.85;min-width:0;">

- <code>fseek(fp, 0L, SEEK_END)</code> 到末尾；<code>fseek(fp, -10L, SEEK_CUR)</code> 往回 10 字节
- <code>rewind(fp)</code> 等价于 <code>fseek(fp, 0L, SEEK_SET)</code>
- fseek 出错返回非零

<div style="margin-top:8px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> 读完要重写同一文件，先 <code>rewind</code>；用 <code>"rb+"</code> 读写模式.
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 演示: 重置任务状态文件（taskreset.c）

---

<div class="demo-taskreset" style="font-size:0.62em;line-height:1.35;text-align:left;">
<style>.demo-taskreset pre code{font-size:13px!important;line-height:1.15!important;max-height:none!important;overflow:visible!important;}</style>

<div style="display:flex;align-items:flex-start;gap:16px;">

<div style="flex:1.35;min-width:0;">

```C
#include <stdio.h>
#include <stdlib.h>

#define TITLE_LEN 25
#define MAX_TASKS 100

struct task {
  int id;
  char title[TITLE_LEN + 1];
  int priority;
  int done;
};

int main(void)
{
  struct task tasks[MAX_TASKS];
  int num_tasks;
  FILE *fp;

  if ((fp = fopen("tasks.dat", "rb+")) == NULL) {
    fprintf(stderr, "Can't open tasks file\n");
    exit(EXIT_FAILURE);
  }
  num_tasks = fread(tasks, sizeof(struct task),
                    MAX_TASKS, fp);
  for (int i = 0; i < num_tasks; i++)
    tasks[i].done = 0;
  rewind(fp);
  fwrite(tasks, sizeof(struct task), num_tasks, fp);
  fclose(fp);
  return 0;
}
```

</div>

<div style="flex:0.9;min-width:0;">

<div class="col-label">要做什么</div>

把 <code>tasks.dat</code> 中每条记录的 <code>done</code> 清零.

```text
运行前: 1 复习指针 2 1  2 写报告 1 0
运行后: 1 复习指针 2 0  2 写报告 1 0
```

- <code>"rb+"</code> 打开可读写的二进制文件
- <code>fread</code> 读入记录，返回记录数
- <code>rewind</code> 回到开头，<code>fwrite</code> 写回
- <code>fclose</code> 关闭

<div style="margin-top:6px;padding:5px 8px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> <code>fread</code> 返回数量；写回前 <code>rewind</code>；最后 <code>fclose</code>.
</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-files/code/files/taskreset.c" style="display:inline-block;margin-top:6px;padding:4px 11px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 taskreset.c</a>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 读取检查: 看返回值，不要 while (!feof(fp))

---

<div style="font-size:0.66em;line-height:1.4;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
读取是否成功，<b>看读取函数的返回值</b>，不是看 <code>feof</code>.
</div>

<table style="width:100%;border-collapse:collapse;margin-top:6px;font-size:0.95em;">
<tr><th style="padding:2px 6px;border-bottom:1px solid #d6d6c8;text-align:left;">函数</th><th style="padding:2px 6px;border-bottom:1px solid #d6d6c8;text-align:left;">成功</th><th style="padding:2px 6px;border-bottom:1px solid #d6d6c8;text-align:left;">结束 / 失败</th></tr>
<tr><td style="padding:2px 6px;"><code>fscanf</code></td><td style="padding:2px 6px;">匹配项数</td><td style="padding:2px 6px;"><code>EOF</code> 或少于期望</td></tr>
<tr><td style="padding:2px 6px;"><code>fgets</code></td><td style="padding:2px 6px;">缓冲区地址</td><td style="padding:2px 6px;"><code>NULL</code></td></tr>
<tr><td style="padding:2px 6px;"><code>fgetc</code></td><td style="padding:2px 6px;">字符</td><td style="padding:2px 6px;"><code>EOF</code></td></tr>
<tr><td style="padding:2px 6px;"><code>fread</code></td><td style="padding:2px 6px;">读到的元素数</td><td style="padding:2px 6px;">0 或少于预期</td></tr>
</table>

<div style="margin-top:5px;padding:4px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>错误写法:</b> <code>while (!feof(fp)) { ch = fgetc(fp); putchar(ch); }</code><br>
feof 要等一次读取失败后才变真，循环会多跑一次，输出旧数据/EOF.
</div>

```C
/* 正确: 用读取函数的返回值控制循环 */
while ((ch = fgetc(fp)) != EOF) putchar(ch);
while (fgets(line, sizeof(line), fp) != NULL) { ... }
```

<div style="margin-top:5px;padding:4px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<code>feof(fp)</code> / <code>ferror(fp)</code> 用于失败后判断原因：feof 到末尾，ferror 读写出错；匹配失败两者都不置位.
</div>

</div>

---

<!-- slide data-notes="" -->

##### 课堂编码

---

==现场演示== (在 skeleton.c 中完成):

1. `int count_lines(const char *filename)`: 用 `fgetc` 统计文件中的换行符个数; 文件打不开返回 -1

2. `void print_numbered(const char *filename)`: 用 `fgets` 逐行读文件, 每行前打印行号 (样例: `1 abc`)

3. 挑战: `int sum_ints(const char *filename)`: 用 `fscanf` 读文件中的所有整数并求和

<span class="blue">:fa-lightbulb-o:</span> 提示: 用读取函数的返回值判断循环是否结束, 不要用 `while (!feof(fp))`

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-files/code/files/skeleton.c" style="display:inline-block;margin-top:8px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 skeleton.c (框架已备好)</a>

<!-- slide data-notes="" -->

##### 课堂小测

---

**1. 概念**: `fopen("data.txt", "r")` 与 `"w"` 有什么区别？各自返回什么？

**2. 概念**: `fgetc` / `fputc` 的返回值为什么是 `int` 而不是 `char`？

**3. 代码阅读**: `in.txt` 的内容为两行 `abc`、`def`, 下面的循环输出什么？

```C
char line[100];
while (fgets(line, sizeof(line), fp) != NULL)
  fprintf(stdout, "%s", line);
```

**4. 纠错**: 下面的循环有什么问题？应如何修改？

```C
while (!feof(fp)) {
  ch = fgetc(fp);
  putchar(ch);
}
```

<!-- slide data-notes="" -->

<div class="bottom20"></div>

<hr class="width50 center">

## 未完待续

---

