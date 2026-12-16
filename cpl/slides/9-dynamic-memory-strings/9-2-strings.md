---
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
<style>.reveal pre code{max-height:none!important;overflow:visible!important}.small-code pre{font-size:1em!important}</style>

# 智能程序设计（C语言）

<hr class="width50 center">

## 指针与字符串

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)



<!-- slide data-notes="" -->

##### 提纲

---

- 字符串字面量与存储

- 字符串变量: 字符数组 vs 字符指针

- 字符串的读写

- 字符串库函数: strcpy 与 strlen

- 任务: 自己实现 strlen

- 更多库函数与综合案例

---


<!-- slide data-notes="" -->

##### 本讲分层：核心、机动与自学

---

<div style="display:flex;align-items:flex-start;gap:28px;font-size:0.8em;line-height:1.55;text-align:left;">

<div style="flex:1;">

<div style="font-weight:700;color:#268bd2;margin-bottom:4px;">核心（课堂必讲）</div>

- 先回忆字符与 ASCII；字符串字面量、存储
- 字符数组 vs 字符指针
- `printf`/`puts`/`scanf`/`getchar`
- 小任务: `read_line`
- 小任务: `count_spaces`
- `strcpy`/`strlen`（课堂）
- 任务: 自己实现 `strcpy` / `strlen`

</div>

<div style="flex:1;">

<div style="font-weight:700;color:#859900;margin-bottom:4px;">机动 / 自学（不占主线）</div>

- **机动**: `strcat` / `strcmp` 任务（当堂或课后）
- 现场演示: 字面量、初始化、数组 vs 指针
- `gets` / `fgets` 读整行（自学）
- `remind.c`: 一个月的提醒列表
- 字符串惯用法: 搜索结尾与复制
- 字符串数组

</div>

</div>

<div style="margin-top:10px;padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;font-size:0.75em;line-height:1.45;">
<b>取舍:</b> 先保证核心概念和 `strcpy`/`strlen` 任务；`strcat`/`strcmp` 作为机动任务，当堂有余量就当堂写，没有就课后完成。
</div>

---


<!-- slide data-notes="" -->

##### 先回忆: 字符、编码与 ASCII

---

<div style="font-size:0.72em;line-height:1.5;text-align:left;">

**一句话**: 字符是给人看的符号；计算机里只能存整数；ASCII 就是“符号 ↔ 整数”的对照表。

<div style="display:flex;justify-content:center;align-items:stretch;gap:12px;margin-top:12px;text-align:center;">

<div style="flex:1;padding:9px 10px;background:#dceaf5;border-left:5px solid #268bd2;border-radius:7px;">
<div style="color:#586e75;font-size:0.85em;">写的字符</div>
<div style="font-family:Menlo,monospace;font-size:1.5em;font-weight:700;color:#073642;">'A'</div>
</div>

<div style="align-self:center;color:#268bd2;font-size:1.5em;">→</div>

<div style="flex:1;padding:9px 10px;background:#f5e7c8;border-left:5px solid #b58900;border-radius:7px;">
<div style="color:#586e75;font-size:0.85em;">ASCII 编码</div>
<div style="font-family:Menlo,monospace;font-size:1.5em;font-weight:700;color:#073642;">65</div>
</div>

<div style="align-self:center;color:#b58900;font-size:1.5em;">→</div>

<div style="flex:1;padding:9px 10px;background:#e4f0d9;border-left:5px solid #859900;border-radius:7px;">
<div style="color:#586e75;font-size:0.85em;">char 里存的</div>
<div style="font-family:Menlo,monospace;font-size:1.5em;font-weight:700;color:#073642;">65</div>
</div>

</div>

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:14px;">

<div style="flex:1;">

**代码验证**

```C
char ch = 'A';
printf("%c %d\n", ch, ch);  /* A 65 */
printf("%c\n", ch + 1);     /* B */
```

<div style="margin-top:6px;">
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/char-ascii-demo.c" style="display:inline-block;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 在 VS Code 中打开 char-ascii-demo.c</a>
</div>

- `'A'` 是字符常量，值是整数 65
- `%c` 把 65 当字符打印；`%d` 直接打印 65
- `'0'` 是字符, 编码 48；`'\0'` 是空字符, 编码 ==0==；整数 `0` 不是字符

</div>

<div style="flex:1;">

**ASCII 规律**

<table style="width:100%;border-collapse:collapse;font-size:0.92em;">
<tr style="color:#586e75;"><th style="text-align:left;padding:2px 5px;border-bottom:1px solid #d6d6c8;">字符</th><th style="text-align:left;padding:2px 5px;border-bottom:1px solid #d6d6c8;">编码</th></tr>
<tr><td style="padding:2px 5px;">空格</td><td style="padding:2px 5px;">32</td></tr>
<tr><td style="padding:2px 5px;"><code>'0'</code> ~ <code>'9'</code></td><td style="padding:2px 5px;">48 ~ 57</td></tr>
<tr><td style="padding:2px 5px;"><code>'A'</code> ~ <code>'Z'</code></td><td style="padding:2px 5px;">65 ~ 90</td></tr>
<tr><td style="padding:2px 5px;"><code>'a'</code> ~ <code>'z'</code></td><td style="padding:2px 5px;">97 ~ 122</td></tr>
</table>

- 数字、字母都是连续编码
- 小写字母比大写字母大 32

</div>

</div>

</div>

---


<!-- slide data-notes="" -->

##### 字符串字面量: 双引号 + '\0'

---

<div style="font-size:0.74em;line-height:1.45;text-align:left;">

**定义**: ==字符串字面量==就是双引号括起来的字符序列；它本身是一个==只读字符数组==。

<div style="margin-top:8px;margin-left:32px;margin-right:32px;padding:6px 10px;background:#eef4e6;border-left:5px solid #859900;border-radius:5px;">
长度 n 的字符串字面量占 ==n+1== 字节：n 个字符 + 一个结尾空字符 `'\0'`。
</div>

<div style="display:flex;align-items:stretch;gap:24px;margin-top:12px;margin-left:32px;margin-right:32px;">

<div style="flex:1;padding:8px 12px;background:#f7f9fc;border-left:5px solid #268bd2;border-radius:6px;">
<div style="font-weight:700;color:#075985;margin-bottom:5px;"><code>"abc"</code>: 3 个字符, 4 字节</div>
<div style="display:flex;gap:3px;align-items:flex-end;font-family:Menlo,monospace;">
<span style="padding:3px 8px;background:#dceaf5;border:1px solid #268bd2;border-radius:3px;">a</span>
<span style="padding:3px 8px;background:#dceaf5;border:1px solid #268bd2;border-radius:3px;">b</span>
<span style="padding:3px 8px;background:#dceaf5;border:1px solid #268bd2;border-radius:3px;">c</span>
<span style="padding:3px 8px;background:#f5e7c8;border:1px solid #b58900;border-radius:3px;color:#8a5a00;">\0</span>
</div>
<div style="margin-top:4px;">`sizeof("abc")` = ==4==</div>
</div>

<div style="flex:1;padding:8px 12px;background:#fafaf7;border-left:5px solid #93a1a1;border-radius:6px;">
<div style="font-weight:700;color:#586e75;margin-bottom:5px;"><code>""</code>: 0 个字符, 1 字节</div>
<div style="display:flex;gap:3px;align-items:flex-end;font-family:Menlo,monospace;">
<span style="padding:3px 8px;background:#f5e7c8;border:1px solid #b58900;border-radius:3px;color:#8a5a00;">\0</span>
</div>
<div style="margin-top:4px;">`sizeof("")` = ==1==</div>
</div>

</div>

<div style="margin-top:10px;margin-left:32px;margin-right:32px;padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;font-size:0.92em;">
<b>为什么用 `'\0'` 结尾？</b> C 字符串函数通常只拿到首地址，没有单独的长度参数，于是约定扫描到值为 0 的字节就停止。`'\0'` 的 ASCII 编码是 0，不是字符 `'0'`（48）。
</div>

<div style="margin-top:6px;margin-left:32px;margin-right:32px;font-size:0.88em;color:#586e75;">
代价：字符串中不能包含 0 字节；求长度要扫描；数组必须多留 1 个字节。
</div>

</div>

---


<!-- slide data-notes="" -->

##### 字符串字面量: 指针和数组都能用

---

<div style="font-size:0.76em;line-height:1.5;text-align:left;">

<div style="margin-left:32px;margin-right:32px;padding:8px 12px;background:#eef4e6;border-left:5px solid #859900;border-radius:6px;">
<b>本页结论:</b> 字符串字面量本身是字符数组；在表达式里它会转换成指向首字符的 <code>char *</code>，所以既能赋给指针，也能取下标。
</div>

<div style="display:flex;align-items:stretch;gap:24px;margin-top:14px;margin-left:32px;margin-right:32px;">

<div style="flex:1;padding:10px 14px;background:#f7f9fc;border-left:5px solid #268bd2;border-radius:7px;">

<div style="font-size:1.12em;font-weight:700;color:#075985;margin-bottom:6px;">当指针用</div>

```C
char *p = "abc";   /* p 指向 'a' */
printf("%s", p);   /* abc */
```

- `p` 保存首字符地址
- `p + 1` 指向 `'b'`
- `p[i]` 等价于 `*(p + i)`

</div>

<div style="flex:1;padding:10px 14px;background:#f5e7c8;border-left:5px solid #b58900;border-radius:7px;">

<div style="font-size:1.12em;font-weight:700;color:#8a5a00;margin-bottom:6px;">当数组用</div>

```C
char ch = "abc"[1];      /* 'b' */
printf("%c", "abc"[2]);  /* c */
```

- `"abc"[i]` 等价于 `*("abc" + i)`
- 字面量本身不需要先赋给变量
- 下标从 0 开始

</div>

</div>

<div style="margin-top:12px;margin-left:32px;margin-right:32px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;font-size:0.95em;">
==只读==: 字面量通常放在只读区；`p[0] = 'A'` 或 `"abc"[0] = 'A'` 都是未定义行为。
</div>

<div style="margin-top:8px;margin-left:32px;margin-right:32px;">
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/string-literal-ops.c" style="display:inline-block;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 在 VS Code 中打开 string-literal-ops.c</a>
</div>



</div>

---


<!-- slide data-notes="" -->

##### 字符串字面量 vs 字符常量: "a" 与 'a'

---

<div style="font-size:0.7em;line-height:1.45;text-align:left;">

<div style="margin-bottom:8px;color:#586e75;font-size:0.9em;">
上一页的 <code>p = "abc"</code> 说明指针可以指向字面量；这一页只比较单个字符的两种写法。
</div>

<div style="display:flex;align-items:stretch;gap:20px;margin-left:32px;margin-right:32px;">

<div style="flex:1;padding:10px 14px;background:#dceaf5;border-left:6px solid #268bd2;border-radius:7px;">

<div style="font-size:1.15em;font-weight:700;color:#075985;margin-bottom:4px;"><code>"a"</code> 字符串字面量</div>

<div style="display:flex;gap:3px;align-items:flex-end;margin:8px 0;font-family:Menlo,monospace;">
<span style="padding:4px 9px;background:#fff;border:1px solid #268bd2;border-radius:3px;">a</span>
<span style="padding:4px 9px;background:#f5e7c8;border:1px solid #b58900;border-radius:3px;color:#8a5a00;">\0</span>
</div>

- 类型：==`char[2]`==
- 内容：`'a'` + `'\0'`
- `sizeof("a")` = ==2==
- 在表达式里转换成 `char *`

</div>

<div style="flex:1;padding:10px 14px;background:#f5e7c8;border-left:6px solid #b58900;border-radius:7px;">

<div style="font-size:1.15em;font-weight:700;color:#8a5a00;margin-bottom:4px;"><code>'a'</code> 字符常量</div>

<div style="margin:8px 0;font-family:Menlo,monospace;font-size:1.4em;font-weight:700;color:#073642;">
'a' = 97
</div>

- 类型：==`int`==
- 值：==97==（ASCII 编码）
- `sizeof('a')` = `sizeof(int)`，常见为 ==4==；`char ch = 'a'; sizeof(ch)` 才是 1
- 它只是一个整数，==不是字符串==

</div>

</div>



<div style="margin-top:8px;margin-left:32px;margin-right:32px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;font-size:0.9em;">
<code>printf("%s", "a");</code> 合法；<code>printf("%c", 'a');</code> 合法；<code>printf("%s", 'a');</code> 错误——`%s` 需要 <code>char *</code>，而 <code>'a'</code> 是整数。
</div>

</div>



<div style="margin-top:10px;margin-left:32px;margin-right:32px;">
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/char-sizeof-demo.c" style="display:inline-block;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 在 VS Code 中打开 char-sizeof-demo.c</a>
</div>

---


<!-- slide data-notes="" -->##### 字符串字面量: sizeof 与 strlen 现场演示

---

**本页验证**: `sizeof` 数字节, `strlen` 数字符——两者不相等.

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.7em;line-height:1.5;text-align:left;">

<div style="flex:1.15;">

<div class="col-label">完整代码 · string-literal.c</div>

<style>.strlit-code pre code{font-size:16px;line-height:1.3;}</style>

<div class="strlit-code">

```C{.line-numbers}
#include <stdio.h>
#include <string.h>

int main(void)
{
    char *p = "abc";
    char ch = "abc"[1];

    printf("p = %s, p[1] = %c\n", p, p[1]);
    printf("ch = %c\n", ch);
    printf("sizeof(\"abc\") = %zu\n", sizeof("abc"));   /* 4: 含 '\0' */
    printf("strlen(\"abc\") = %zu\n", strlen("abc"));   /* 3: 不含 '\0' */
    printf("one\ntwo\n");
    return 0;
}
```

</div>

<div style="margin-top:8px;">
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/string-literal.c" style="display:inline-block;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.95em;text-decoration:none;">⚡ 在 VS Code 中打开 string-literal.c (现场演示)</a>
</div>

</div>

<div style="flex:0.85;font-size:0.92em;line-height:1.6;">

<div class="col-label">运行结果</div>

```text
p = abc, p[1] = b
ch = b
sizeof("abc") = 4
strlen("abc") = 3
one
two
```

<div style="margin-top:8px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #268bd2;border-radius:4px;">
- `sizeof("abc")` = 4: 含结尾 `'\0'`
- `strlen("abc")` = 3: 不含 `'\0'`
- `"abc"[1]` 就是字符 `'b'`
</div>

</div>

</div>

---
<!-- slide data-notes="" -->

##### 初始化字符串变量: 恰好、过短、过长

---

<div style="font-size:0.8em;">
字符数组容量 = 最大字符数 + 1，多出的 1 个字节留给 `'\0'`。<br>
声明时可以直接用字符串初始化. 编译器把 `"June 14"` 当作==字符数组初始化式==的缩写, 并自动补上空字符.
</div>

<div style="display:grid;grid-template-columns:1fr 1fr 1fr;gap:18px;align-items:start;margin:0 2rem;">

<div>
<div style="font-size:0.8em;color:#268bd2;"><strong>恰好</strong></div>

<div style="font-size:0.64em;">

```C
char date1[8] = "June 14";
```

</div>

<img src="figs/14-3.png" style="width:100%;height:auto;">

<div style="font-size:0.68em;">7 个字符 + 1 个空字符, 正好填满 8 字节.</div>
</div>

<div>
<div style="font-size:0.8em;color:#268bd2;"><strong>过短</strong></div>

<div style="font-size:0.64em;">

```C
char date2[9] = "June 14";
```

</div>

<img src="figs/14-4.png" style="width:100%;height:auto;">

<div style="font-size:0.68em;">空间有富余, 编译器补足额外的空字符.</div>
</div>

<div>
<div style="font-size:0.8em;color:#268bd2;"><strong>过长</strong></div>

<div style="font-size:0.64em;">

```C
char date3[7] = "June 14";
```

</div>

<img src="figs/14-5.png" style="width:100%;height:auto;">

<div style="font-size:0.68em;">初始化式不能长于数组, 但可以一样长; 没有空间存空字符, 不能当字符串用.</div>
</div>

</div>

<!-- slide data-notes="" -->##### char date3[7] = "June 14" 不是字符串: 现场演示

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.7em;line-height:1.5;text-align:left;">

<div style="flex:1.15;">

<div class="col-label">完整代码 · string-init-demo.c</div>

<style>.strinit-code pre code{font-size:15px;line-height:1.25;}</style>

<div class="strinit-code">

```C{.line-numbers}
#include <stdio.h>
#include <string.h>

int main(void)
{
    char date1[8] = "June 14";   /* 恰好: 7 个字符 + '\0' */
    char date3[7] = "June 14";   /* 没有空间存 '\0' */

    printf("date1: sizeof = %zu, strlen = %zu, s = %s\n",
           sizeof(date1), strlen(date1), date1);

    printf("date3: sizeof = %zu\n", sizeof(date3));
    printf("date3 的 7 个字节: ");
    for (int i = 0; i < 7; i++)
        printf("%c", date3[i]);
    printf("\n");

    /* 下面两个操作都要求 date3 以 '\0' 结尾; 否则是未定义行为 */
    printf("strlen(date3) = %zu\n", strlen(date3));
    printf("date3 as string: %s\n", date3);

    return 0;
}
```

</div>

<div style="margin-top:8px;">
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/string-init-demo.c" style="display:inline-block;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.95em;text-decoration:none;">⚡ 在 VS Code 中打开 string-init-demo.c (现场演示)</a>
</div>

</div>

<div style="flex:0.85;font-size:0.9em;line-height:1.55;">

<div class="col-label">本机运行结果</div>

```text
date1: sizeof = 8, strlen = 7, s = June 14
date3: sizeof = 7
date3 的 7 个字节: June 14
strlen(date3) = 8
date3 as string: June 14k
```

<div style="margin-top:8px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #268bd2;border-radius:4px;">
- `date1[8]` 有 7 个字符 + `'\0'`: `strlen = 7`, `%s` 正常.
- `date3[7]` 只存下 7 个字符, ==没有 `'\0'`==: 作为普通数组, `date3[0]`～`date3[6]` 仍可正常读写.
- 但 `%s`/`strlen` 要求字符串以 `'\0'` 结尾, 所以它们会越过数组继续读, 是未定义行为.
- 本机 `strlen(date3) = 8`, `%s` 多打印了一个字符; 结果依环境而变, 可能更多或崩溃.
- 编译器会警告 `initializer-string ... too long`——这正是“不是字符串”的信号.
</div>

</div>

</div>

---
<!-- slide data-notes="" -->

##### 字符数组 vs 字符指针: 复制还是指向

---

<div style="font-size:0.74em;line-height:1.45;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1;">

**数组: 复制一份字符**

```C
char a[] = "abc";   /* 初始化, 不是赋值 */
```

- `a` 是 `char[4]`，内容是 `'a','b','c','\0'`
- `a[0] = 'A';` 合法
- `a = "xyz";` ==非法==——数组不能整体赋值

</div>

<div style="flex:1;">

**指针: 指向字面量**

```C
char *p = "abc";    /* p 指向 'a' */
```

- `p` 是指针变量，保存字面量首字符的地址
- `p[0] = 'A';` ==未定义行为==——字面量通常只读
- `p = "xyz";` 合法——改的是 p 的指向

</div>

</div>

<table style="width:100%;margin:4px 0 0;border-collapse:collapse;font-size:0.85em;">
<tr style="color:#586e75;">
<th style="text-align:left;padding:4px 7px;border-bottom:1px solid #d6d6c8;">对比</th>
<th style="text-align:left;padding:4px 7px;border-bottom:1px solid #d6d6c8;"><code>char a[] = "abc"</code></th>
<th style="text-align:left;padding:4px 7px;border-bottom:1px solid #d6d6c8;"><code>char *p = "abc"</code></th>
</tr>
<tr><td style="padding:4px 7px;">存什么</td><td style="padding:4px 7px;">自己的 4 字节数组</td><td style="padding:4px 7px;">字面量首字符的地址</td></tr>
<tr><td style="padding:4px 7px;">改内容</td><td style="padding:4px 7px;color:#859900;">可以</td><td style="padding:4px 7px;color:#dc322f;">不可（未定义行为）</td></tr>
<tr><td style="padding:4px 7px;">整体重新赋值</td><td style="padding:4px 7px;color:#dc322f;"><code>a = "xyz"</code> 不行</td><td style="padding:4px 7px;color:#859900;"><code>p = "xyz"</code> 可以</td></tr>
<tr><td style="padding:4px 7px;"><code>sizeof</code></td><td style="padding:4px 7px;">4</td><td style="padding:4px 7px;">指针大小（常见 8）</td></tr>
</table>

<div style="margin-top:6px;display:flex;align-items:center;gap:10px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;font-size:0.88em;line-height:1.35;">
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/string-array-vs-pointer.c" style="display:inline-block;padding:4px 11px;background:#268bd2;color:#fff;border-radius:6px;font-size:16px;text-decoration:none;white-space:nowrap;">⚡ 现场演示: 复制 vs 指向</a>
<span>整体复制用 <code>strcpy(a, "xyz")</code>；演示先改 <code>a[0]</code>，再改 <code>p</code> 的指向。</span>
</div>

</div>

---


<!-- slide data-notes="" -->##### 字符数组 vs 字符指针: 运行结果对比

---

**本页对比**: 数组内容可以改; 指针指向字面量时不能改内容.

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.7em;line-height:1.5;text-align:left;">

<div style="flex:1.15;">

<div class="col-label">完整代码 · string-array-vs-pointer.c</div>

<style>.strarr-code pre code{font-size:15px;line-height:1.25;}</style>

<div class="strarr-code">

```C{.line-numbers}
#include <stdio.h>
#include <string.h>

int main(void)
{
    char s[] = "abc";
    char *p = "abc";

    printf("s = %s, sizeof(s) = %zu, strlen(s) = %zu\n", s, sizeof(s), strlen(s));
    printf("p = %s, sizeof(p) = %zu, strlen(p) = %zu\n", p, sizeof(p), strlen(p));

    s[0] = 'A';                 /* 可以: s 是自己的数组 */
    printf("s[0] = 'A' 后: %s\n", s);

    /* p[0] = 'A';  错误: p 指向只读的字符串字面量 */

    printf("s 的地址 = %p\n", (void *)s);
    printf("p 的值   = %p\n", (void *)p);
    return 0;
}
```

</div>

<div style="margin-top:8px;">
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/string-array-vs-pointer.c" style="display:inline-block;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.95em;text-decoration:none;">⚡ 在 VS Code 中打开 string-array-vs-pointer.c (现场演示)</a>
</div>

</div>

<style>#strarr-res pre code{font-size:13.5px;line-height:1.3;}</style>
<div id="strarr-res" style="flex:0.85;font-size:0.9em;line-height:1.55;">

<div class="col-label">运行结果</div>

```text
s = abc, sizeof(s) = 4, strlen(s) = 3
p = abc, sizeof(p) = 8, strlen(p) = 3
s[0] = 'A' 后: Abc
s 的地址 = 0x...
p 的值   = 0x...
```

<div style="margin-top:8px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #268bd2;border-radius:4px;">
- `sizeof(s) = 4`: 数组本身, 含结尾 `'\0'`
- `sizeof(p) = 8`: 指针变量 (64 位)
- `s[0]` 可以改; `p` 指向只读的字面量, 不能改
</div>

</div>

</div>

---
<!-- slide data-notes="" -->

##### 写字符串: printf 与 puts

---

<div style="font-size:0.8em;line-height:1.5;text-align:left;">

<style>#write-str pre code{font-size:17px!important;line-height:1.35!important;}</style>
<div id="write-str" class="code-pane code-md" style="margin-bottom:12px;">

```C
char str[] = "Are we having fun yet?";

printf("%.6s\n", str);   /* Are we */
puts(str);                /* 整串 + 换行 */
```

</div>

<div style="display:flex;align-items:stretch;gap:20px;">

<div style="flex:1;padding:10px 14px;background:#f7f9fc;border-left:5px solid #268bd2;border-radius:6px;">

<div style="font-weight:700;color:#268bd2;margin-bottom:6px;">printf: 控制打印长度</div>

- `%.ps` 中的 `p` 是==最多打印的字符数==
- `printf("%.6s\n", str);` 只打印前 6 个字符：

```text
Are we
```

</div>

<div style="flex:1;padding:10px 14px;background:#f6f9f1;border-left:5px solid #859900;border-radius:6px;">

<div style="font-weight:700;color:#859900;margin-bottom:6px;">puts: 打印整串并换行</div>

- `puts(str);` 打印整个字符串
- 自动追加换行，等价于 `printf("%s\n", str);`

```text
Are we having fun yet?
```

</div>

</div>

</div>

---


<!-- slide data-notes="" -->

##### printf 字段宽度: %ms 与 %m.ps

---

<div style="font-size:0.75em;line-height:1.5;text-align:left;">

<div style="margin-left:32px;margin-right:32px;padding:8px 12px;background:#eef4e6;border-left:5px solid #859900;border-radius:6px;">
<b>三个部分:</b> <code>m</code> 是最小字段宽度；<code>-</code> 表示左对齐；<code>.p</code> 表示最多打印 p 个字符。
</div>

<div style="display:flex;align-items:stretch;gap:24px;margin-top:14px;margin-left:32px;margin-right:32px;">

<div style="flex:1;padding:10px 14px;background:#f7f9fc;border-left:5px solid #268bd2;border-radius:7px;">

<div style="font-weight:700;color:#075985;margin-bottom:6px;">宽度与对齐</div>

```C
printf("|%10s|", str);   /* 右对齐 */
printf("|%-10s|", str);  /* 左对齐 */
```

- `%10s`: 字段至少 10 个字符，内容在右边
- `%-10s`: 字段至少 10 个字符，内容在左边
- 内容比 10 长时，==不会截断==，字段自动变宽

</div>

<div style="flex:1;padding:10px 14px;background:#f5e7c8;border-left:5px solid #b58900;border-radius:7px;">

<div style="font-weight:700;color:#8a5a00;margin-bottom:6px;">宽度 + 精度</div>

```C
printf("|%10.6s|", str);
```

- 先取字符串前 6 个字符
- 再放进宽度至少为 10 的字段
- `.p` 才会截断；`m` 只负责最小宽度

</div>

</div>

<div style="margin-top:12px;margin-left:32px;margin-right:32px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;font-size:0.9em;">
记忆: <code>m</code> 管“占多宽”，<code>-</code> 管“靠哪边”，<code>.p</code> 管“打印几个字符”。
</div>

</div>

---


<!-- slide data-notes="" -->

##### 读字符串: scanf 的边界

---

<div style="font-size:0.8em;line-height:1.5;text-align:left;">

<div style="padding:8px 12px;background:#eef4e6;border-left:5px solid #859900;border-radius:6px;">
<b>结论:</b> <code>scanf("%s")</code> 会跳过前导空白，读到下一个空白为止。它适合读==一个单词==，不适合读整行。
</div>

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:14px;">

<div style="flex:1;">

```C
char str[20];

scanf("%s", str);     /* 读到空白为止 */
scanf("%19s", str);   /* 加上限: 最多19字符 */
```

- 空格、制表、换行都会让它停止
- 末尾自动写入 `'\0'`
- `%s` 不检查目标数组大小；要写宽度 `%19s`
- 读不了 `"hello world"` 这样的整行

</div>

<div style="flex:1;padding:8px 12px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:5px;">

<b>输入缓冲区</b>

```text
输入: 10 20↵
缓冲区: '1' '0' ' ' '2' '0' '\n'
```

- 第一个 `scanf` 拿走 `10`，留下空格和 `20`
- 第二个 `scanf` 跳过空格，接着读 `20`
- `%c` 不跳过空白，会读到上面的 `'\n'`

</div>

</div>

<div style="margin-top:10px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;font-size:0.9em;">
读整行需要 <code>fgets</code>；它和已废弃的 <code>gets</code> 放在选学页。
</div>

</div>

---


<!-- slide data-notes="" -->

##### 课堂编码: 实现 read_line

---

<div id="task-read-line" style="font-size:0.68em;line-height:1.4;text-align:left;">

<style>#task-read-line pre code{font-size:0.88em!important;line-height:1.3!important;}#task-read-line .col-label{font-size:0.84em;font-weight:700;}</style>

<div style="padding:7px 12px;background:#eef4e6;border-left:5px solid #859900;border-radius:6px;">
<b>函数:</b> <code>int read_line(char str[], int n);</code><br>
<b>任务:</b> 逐字符读一行到 <code>str</code>；不跳过开头空白；换行/EOF 停止且不存换行；最多存 <code>n-1</code> 个字符，多余丢弃；末尾补 <code>'\0'</code>；返回实际字符数。
</div>

<div style="margin-top:7px;padding:5px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>EOF:</b> 输入结束标记（End Of File）；Ctrl-D / Ctrl-Z 产生，<code>getchar()</code> 返回它（<code>int</code>）。
</div>

<div style="display:flex;align-items:flex-start;gap:26px;margin-top:10px;">

<div style="flex:1.08;">

<div class="col-label">样例</div>

```text
输入 "hello world" -> 返回 11
输入 "abcdefghij" (n = 10) -> "abcdefghi", 返回 9
```

<div class="col-label" style="margin-top:8px;">函数框架</div>

```C{.line-numbers}
int read_line(char str[], int n)
{
  /* TODO: 逐字符读入, 控制长度和结尾 */
  return 0;
}
```

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/task-read-line.c" style="display:inline-block;margin-top:6px;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.86em;text-decoration:none;">⚡ 打开 task-read-line.c (骨架)</a>

</div>

<div style="flex:0.92;">

<div style="padding:8px 12px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>完成标准:</b>
<div>· 换行/EOF 时停止，换行不存入</div>
<div>· 最多存 <code>n-1</code> 个字符，最后补 <code>'\0'</code></div>
<div>· 超长输入的多余字符被丢弃</div>
<div>· 返回实际存入的字符数</div>
</div>

</div>

</div>

</div>

---


<!-- slide data-notes="" -->

##### read_line: 参考实现

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.7em;line-height:1.5;text-align:left;">

<div style="flex:1.15;">

<div class="col-label">read_line</div>

```C{.line-numbers}
int read_line(char str[], int n)
{
  int ch, i = 0;

  while ((ch = getchar()) != '\n' && ch != EOF) {
    if (i < n - 1)
      str[i++] = ch;
  }
  str[i] = '\0';
  return i;
}
```

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/read-line-impl.c" style="display:inline-block;margin-top:6px;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 在 VS Code 中打开 read-line-impl.c</a>

</div>

<div style="flex:1;">

- `getchar` 每次读一个字符
- 换行或 EOF 停止循环；换行符不存入
- `i < n - 1` 给结尾 `'\0'` 留位置
- 超出容量的字符读入后直接丢弃
- 循环结束补 `'\0'`，返回实际存储字符数

</div>

</div>

---


<!-- slide data-notes="" -->

##### 课堂编码: 统计字符串中的空格

---

<div id="task-count-spaces" style="font-size:0.66em;line-height:1.45;text-align:left;">

<style>#task-count-spaces pre code{font-size:14px!important;line-height:1.25!important;}</style>

**函数**: `int count_spaces_index(const char s[]);`（下标版）和 `int count_spaces_pointer(const char *s);`（指针版）。

**任务**: 分别用下标和指针统计字符串中的空格数；不得调用库函数。

样例: `"a b c"` → 2；`"hello"` → 0；`""` → 0。

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:10px;">

<div style="flex:1;">

<div class="col-label">函数框架</div>

```C{.line-numbers}
int count_spaces_index(const char s[]);
int count_spaces_pointer(const char *s);
```

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/task-count-spaces.c" style="display:inline-block;margin-top:6px;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 在 VS Code 中打开 task-count-spaces.c (骨架)</a>

</div>

<div style="flex:1;">

<div style="padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>完成标准:</b>
<div>· 下标版用 <code>s[i]</code> 遍历</div>
<div>· 指针版用 <code>*s</code> 遍历</div>
<div>· 两版结果一致，都不调用库函数</div>
</div>

</div>

</div>

</div>

---


<!-- slide data-notes="" -->

##### count_spaces: 参考实现

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.65em;line-height:1.5;text-align:left;">

<div style="flex:1.15;">

<div class="col-label">两种版本</div>

```C{.line-numbers}
int count_spaces_index(const char s[])
{
  int count = 0;
  for (int i = 0; s[i] != '\0'; i++)
    if (s[i] == ' ')
      count++;
  return count;
}

int count_spaces_pointer(const char *s)
{
  int count = 0;
  for (; *s != '\0'; s++)
    if (*s == ' ')
      count++;
  return count;
}
```

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/count-spaces-impl.c" style="display:inline-block;margin-top:6px;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 在 VS Code 中打开 count-spaces-impl.c</a>

</div>

<div style="flex:1;">

- 下标版：`s[i]` 取字符，`i++` 前进
- 指针版：`*s` 取字符，`s++` 前进
- 两版都以 `'\0'` 为结束条件
- `const char *` 表示不修改原字符串
- 指针版少一个下标变量，本质仍是逐字符扫描

</div>

</div>

---


<!-- slide data-notes="" -->

##### 课堂编码 1/4: strcpy

---

<div id="task-strcpy" style="font-size:0.65em;line-height:1.5;text-align:left;">

<style>#task-strcpy pre code{font-size:14px!important;line-height:1.25!important;}</style>

**函数**: `char *my_strcpy(char *dest, const char *src);`

**任务**: 把 `src` 复制到 `dest`（包括结尾的 `'\0'`），返回 `dest`；不得调用库函数 `strcpy`。

样例:

```text
my_strcpy(dst, "hello") -> hello
my_strcpy(dst, "")      -> 空串
```

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:8px;">

<div style="flex:1;">

<div class="col-label">函数框架</div>

```C{.line-numbers}
char *my_strcpy(char *dest, const char *src)
{
  /* TODO: 逐字符复制, 包括 '\0' */
  return dest;
}
```

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/task-strcpy.c" style="display:inline-block;margin-top:6px;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 在 VS Code 中打开 task-strcpy.c (骨架)</a>

</div>

<div style="flex:1;">

<div style="padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>完成标准:</b>
<div>· 不调用库函数 <code>strcpy</code></div>
<div>· 循环到 <code>'\0'</code> 被复制为止</div>
<div>· 返回 dest，能处理空串</div>
</div>

</div>

</div>

</div>

---


<!-- slide data-notes="" -->

##### strcpy: 参考实现

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.65em;line-height:1.5;text-align:left;">

<div style="flex:1.15;">

<div class="col-label">my_strcpy</div>

```C{.line-numbers}
char *my_strcpy(char *dest, const char *src)
{
  char *d = dest;

  while ((*d++ = *src++) != '\0')
    ;
  return dest;
}
```

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/strcpy-impl.c" style="display:inline-block;margin-top:6px;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 在 VS Code 中打开 strcpy-impl.c</a>

</div>

<div style="flex:1;">

- `*d++ = *src++`：先复制当前字符，再让两个指针后移
- 赋值表达式的值就是刚复制的字符：复制到 `'\0'` 时循环结束，`'\0'` 也已经被写入
- 返回 `dest`，支持链式使用
- 调用者必须保证 `dest` 空间足够

</div>

</div>

---


<!-- slide data-notes="" -->

##### 课堂编码 2/4: strlen

---

<div id="task-strlen" style="font-size:0.65em;line-height:1.5;text-align:left;">

<style>#task-strlen pre code{font-size:14px!important;line-height:1.25!important;}</style>

**函数**: `int my_strlen_index(const char *s);` 和 `int my_strlen_pointer(const char *s);`

**任务**: 返回字符串长度（不包含结尾 `'\0'`），分别用下标版和指针版实现；不得调用库函数 `strlen`。

样例:

```text
"abc"         -> 3
""            -> 0
"hello world" -> 11
```

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:8px;">

<div style="flex:1;">

<div class="col-label">函数框架</div>

```C{.line-numbers}
int my_strlen_index(const char *s) { /* TODO */ }
int my_strlen_pointer(const char *s) { /* TODO */ }
```

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/task-strlen.c" style="display:inline-block;margin-top:6px;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 在 VS Code 中打开 task-strlen.c (骨架)</a>

</div>

<div style="flex:1;">

<div style="padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>完成标准:</b>
<div>· 下标版用 <code>s[i]</code> 数到 <code>'\0'</code></div>
<div>· 指针版用 <code>*p</code> 走到 <code>'\0'</code></div>
<div>· 空串返回 0，且不调用库函数</div>
</div>

</div>

</div>

</div>

---


<!-- slide data-notes="" -->

##### strlen: 参考实现

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.65em;line-height:1.5;text-align:left;">

<div style="flex:1.15;">

<div class="col-label">两种版本</div>

```C{.line-numbers}
int my_strlen_index(const char *s)
{
  int n = 0;
  while (s[n] != '\0')
    n++;
  return n;
}

int my_strlen_pointer(const char *s)
{
  const char *p = s;
  while (*p != '\0')
    p++;
  return (int)(p - s);
}
```

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/strlen-impl.c" style="display:inline-block;margin-top:6px;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 在 VS Code 中打开 strlen-impl.c</a>

</div>

<div style="flex:1;">

- 下标版和指针版本质相同：都在找 `'\0'` 的位置
- 指针版用 `p - s` 得到走过的元素个数，即长度
- `const char *` 表示函数不会修改字符串
- 返回类型用 `int` 便于 `%d` 打印；库函数 strlen 返回 `size_t`

</div>

</div>

---


<!-- slide data-notes="" -->

##### 接下来：机动任务与选学内容

---

下面几页不占主线，课堂可按时间安排：

- **机动任务**: `strcat` / `strcmp` 任务与参考实现（当堂有余量就当堂写，否则课后完成）
- `remind.c`: 结构化的提醒列表
- 字符串惯用法: 搜索结尾与复制
- 字符串数组

<div class="tip">
<span class="label">课堂建议</span>
`strcat` / `strcmp` 不要求当堂讲完：有时间就当堂写，没时间就课后完成；其余页面可演示或课后阅读。
</div>

---


<!-- slide data-notes="" -->

##### 读整行: gets 与 fgets（自学/选学）

---

<div style="font-size:0.68em;line-height:1.4;text-align:left;">

<div style="padding:8px 12px;background:#fff4f2;border-left:5px solid #dc322f;border-radius:6px;">
<b>结论:</b> 不要用 <code>gets</code>——不检查缓冲区大小，C11 已从标准中移除。读整行用 <code>fgets</code>。
</div>

<div style="display:flex;align-items:stretch;gap:18px;margin-top:6px;">

<div style="flex:1;padding:8px 12px;background:#fff4f2;border-left:5px solid #dc322f;border-radius:6px;">

<div style="font-weight:700;color:#dc322f;margin-bottom:5px;">gets: 危险</div>

```C
char line[100];
gets(line);   /* 已废弃 */
```

- 不检查数组大小，输入过长会溢出
- 会丢弃换行符
- 不要在新代码中使用

</div>

<div style="flex:1;padding:8px 12px;background:#eef4e6;border-left:5px solid #859900;border-radius:6px;">

<div style="font-weight:700;color:#4d6b00;margin-bottom:5px;">fgets: 带上限</div>

```C
fgets(line, sizeof(line), stdin);
```

- 最多读 `sizeof(line)-1` 个字符
- 读入换行符时，换行符也会存入
- 读完整行后需要手动去掉 `'\n'`

</div>

</div>

<div style="margin-top:5px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:5px;">

去掉末尾换行：

```C
size_t len = strlen(line);
if (len > 0 && line[len - 1] == '\n')
  line[len - 1] = '\0';
```

需要 `#include <string.h>`；`strlen` 的返回值是 `size_t`。

</div>

</div>

---


<!-- slide data-notes="" -->

##### 课堂编码 3/4: strcat（机动）

---

<div id="task-strcat" style="font-size:0.65em;line-height:1.5;text-align:left;">

<style>#task-strcat pre code{font-size:14px!important;line-height:1.25!important;}</style>

**函数**: `char *my_strcat(char *dest, const char *src);`

**任务**: 把 `src` 接到 `dest` 的末尾，返回 `dest`；不得调用库函数 `strcat`。调用者负责保证 `dest` 空间足够。

样例:

```text
dst = "Hello"
my_strcat(dst, ", world") -> "Hello, world"
```

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:8px;">

<div style="flex:1;">

<div class="col-label">函数框架</div>

```C{.line-numbers}
char *my_strcat(char *dest, const char *src)
{
  /* TODO: 先找到 dest 的 '\0', 再复制 src */
  return dest;
}
```

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/task-strcat.c" style="display:inline-block;margin-top:6px;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 在 VS Code 中打开 task-strcat.c (骨架)</a>

</div>

<div style="flex:1;">

<div style="padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>完成标准:</b>
<div>· 先走到 dest 末尾，不能覆盖原串</div>
<div>· 把 src 连同 `'\0'` 一起接到末尾</div>
<div>· 返回 dest，不调用库函数</div>
</div>

</div>

</div>

</div>

---


<!-- slide data-notes="" -->

##### strcat: 参考实现

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.65em;line-height:1.5;text-align:left;">

<div style="flex:1.15;">

<div class="col-label">my_strcat</div>

```C{.line-numbers}
char *my_strcat(char *dest, const char *src)
{
  char *d = dest;

  while (*d != '\0')
    d++;
  while ((*d++ = *src++) != '\0')
    ;
  return dest;
}
```

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/strcat-impl.c" style="display:inline-block;margin-top:6px;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 在 VS Code 中打开 strcat-impl.c</a>

</div>

<div style="flex:1;">

- 第一个循环把 `d` 移到目标串末尾
- 第二个循环与 strcpy 相同：复制 src，包括 `'\0'`
- 返回 `dest`；空间不足会越界，调用者负责容量
- `dest` 和 `src` 不应重叠

</div>

</div>

---


<!-- slide data-notes="" -->

##### 课堂编码 4/4: strcmp（机动）

---

<div id="task-strcmp" style="font-size:0.65em;line-height:1.5;text-align:left;">

<style>#task-strcmp pre code{font-size:14px!important;line-height:1.25!important;}</style>

**函数**: `int my_strcmp(const char *s1, const char *s2);`

**任务**: 按字典序比较两个字符串：`s1 < s2` 返回负数，相等返回 0，`s1 > s2` 返回正数；不得调用库函数 `strcmp`。

样例:

```text
my_strcmp("abc", "abd") -> 负数
my_strcmp("abc", "abc") -> 0
my_strcmp("abd", "abc") -> 正数
```

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:8px;">

<div style="flex:1;">

<div class="col-label">函数框架</div>

```C{.line-numbers}
int my_strcmp(const char *s1, const char *s2)
{
  /* TODO: 找到第一个不同字符, 返回差值 */
  return 0;
}
```

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/task-strcmp.c" style="display:inline-block;margin-top:6px;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 在 VS Code 中打开 task-strcmp.c (骨架)</a>

</div>

<div style="flex:1;">

<div style="padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>完成标准:</b>
<div>· 逐字符比较，直到不同或遇到 `'\0'`</div>
<div>· 返回第一个不同字符的差值（用 `unsigned char`）</div>
<div>· 相等时返回 0，不调用库函数</div>
</div>

</div>

</div>

</div>

---


<!-- slide data-notes="" -->

##### strcmp: 参考实现

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.65em;line-height:1.5;text-align:left;">

<div style="flex:1.15;">

<div class="col-label">my_strcmp</div>

```C{.line-numbers}
int my_strcmp(const char *s1, const char *s2)
{
  while (*s1 != '\0' && *s1 == *s2) {
    s1++;
    s2++;
  }
  return (unsigned char)*s1 - (unsigned char)*s2;
}
```

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/strcmp-impl.c" style="display:inline-block;margin-top:6px;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 在 VS Code 中打开 strcmp-impl.c</a>

</div>

<div style="flex:1;">

- 循环在“遇到结尾”或“字符不同”时停止
- 返回第一个不同字符的差值：负数/0/正数
- 转成 `unsigned char` 再相减，避免有符号字符的负数影响比较
- 不要写 `if (s1 == s2)`，那比较的是指针地址

</div>

</div>

---


<!-- slide data-notes="" -->

##### remind.c: 按月维护提醒列表（演示）

---

<div style="display:grid;grid-template-columns:1.12fr 1fr;gap:22px;align-items:start;">

<div style="font-size:0.60em;">

```
输入日期和提醒: 24 妈妈的生日
输入日期和提醒: 5 18:00 与朋友聚餐
输入日期和提醒: 26 看电影
输入日期和提醒: 7 10:30 看牙医
输入日期和提醒: 12 交作业
输入日期和提醒: 5 上课
输入日期和提醒: 12 上课
输入日期和提醒: 0

日期  提醒
  5 上课
  5 18:00 与朋友聚餐
  7 10:30 看牙医
 12 上课
 12 交作业
 24 妈妈的生日
 26 看电影
```

</div>

<div style="font-size:0.72em;">

`remind.c` 维护一个月的每日提醒列表: 用户逐条输入"日期 + 提醒", 输入 0 结束, 程序按日期排序打印全部提醒.

总体策略:

- 读入一系列日期和提醒;
- 按日期有序存储;
- 显示.

日期用 `scanf`, 整行提醒用 `read_line`: 排序要比较日期, 读提醒要保留空格.

</div>

</div>

<!-- slide data-notes="" -->

##### remind.c: 插入排序实现（演示参考）

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div class="small-code" style="flex:1.42;min-width:0;font-size:0.55em;">

```C{.line-numbers}
#define MAX_REMIND 50
#define MSG_LEN 60
char reminders[MAX_REMIND][MSG_LEN + 3];
char day_str[3], msg_str[MSG_LEN + 1];
int day, i, j, num_remind = 0;

for (;;) {
  scanf("%2d", &day);               /* 读日期 */
  if (day == 0) break;              /* 0 结束 */
  sprintf(day_str, "%2d", day);
  read_line(msg_str, MSG_LEN + 1);

  for (i = 0; i < num_remind; i++)  /* 找插入位置 */
    if (strcmp(day_str, reminders[i]) < 0) break;
  for (j = num_remind; j > i; j--)  /* 从后往前腾位 */
    strcpy(reminders[j], reminders[j - 1]);
  strcpy(reminders[i], day_str);    /* 放入日期 */
  strcat(reminders[i], msg_str);    /* 拼上提醒 */
  num_remind++;
}
```

</div>

<div style="flex:1;min-width:0;font-size:0.60em;">

下面是 `main` 的核心代码 (节选), 完整程序见 `code/remind.c`.

- `reminders` 是二维字符数组, 每一行存"日期 + 提醒".
- 日期先用 `sprintf` 格式化成两位字符串, 再与提醒拼接.
- 插入时从后向前腾出位置, 保持按日期有序.
- 使用 `strcmp`、`strcpy`、`strcat`, 需要 `#include <string.h>`.
- 最后的按顺序打印循环省略了, 见 `remind.c`：`for (i = 0; i < num_remind; i++) printf(" %s\n", reminders[i]);`

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/9-dynamic-memory-strings/code/strings/remind.c" style="display:inline-block;margin-top:5px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 在 VS Code 中打开 remind.c</a>

</div>

</div>

<!-- slide data-notes="" -->


##### 字符串惯用法: 搜索结尾与复制（选学）

---

**两个惯用法**: 一直走到 `'\0'`; 边走边复制.

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.7em;line-height:1.5;text-align:left;">

<div style="flex:1.1;">

<div class="col-label">1. 搜索结尾: strlen 的写法</div>

```C{.line-numbers}
size_t strlen(const char *s)
{
  size_t n = 0;

  for (; *s; s++)
    n++;

  return n;
}
```

- `*s != '\0'`、`*s != 0`、`*s` 三种条件等价
- `n` 直接在声明时初始化为 0
- 循环结束时 `s` 走过整个字符串

</div>

<div style="flex:1;">

<div class="col-label">2. 边走边复制: strcpy 的写法</div>

```C
while ((*s1++ = *s2++))
  ;
```

- `*s2` 赋给 `*s1`，然后两个指针后移
- 赋值结果就是刚复制的字符
- 复制到 `'\0'` 时循环结束，`'\0'` 也已经写入

<div style="margin-top:8px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
这两个惯用法就是前面自己实现 strlen / strcpy 的“最短版本”。
</div>

</div>

</div>

---


<!-- slide data-notes="" -->

##### 字符串数组: 二维数组 vs 指针数组（选学）

---

**两种组织方式**: 二维字符数组 vs 字符指针数组.

<div style="display:grid;grid-template-columns:1.12fr 1fr;gap:22px;align-items:start;">

<div style="font-size:0.76em;">

二维字符数组, 每行一个字符串:

```C
char planets[][8] = {"Mercury", "Venus", "Earth",
                     "Mars", "Jupiter", "Saturn",
                     "Uranus", "Neptune", "Pluto"};
```

行数可以省略, 但必须指定列数.

用==指针数组==模拟不规则数组:

```C
char *planets[] = {"Mercury", "Venus", "Earth",
                   "Mars", "Jupiter", "Saturn",
                   "Uranus", "Neptune", "Pluto"};
```

每个元素是一个指针, 指向对应字符串字面量; 各行长度可以不同.

</div>

<div style="text-align:center;">

<img src="figs/14-10.png" style="height:250px;max-width:100%;">

<div style="font-size:0.66em;text-align:left;margin-top:4px;">

二维数组每行按最长的字符串分配, 大量空字符被浪费; 字符串长短不一时, 用==指针数组==模拟不规则数组.

</div>

</div>

</div>

<!-- slide data-notes="" -->

##### 课堂小测

---

<p style="margin:0.25rem 2rem;"><strong>1. 概念：</strong> <code>"abc"</code> 和 <code>'a'</code> 的区别是什么？<code>"abc"</code> 在内存里占几个字节？</p>

<p style="margin:0.25rem 2rem;"><strong>2. 概念：</strong> <code>char s[] = "hello";</code> 与 <code>char *p = "hello";</code> 有什么区别？</p>

<p style="margin:0.25rem 2rem;"><strong>3. 代码阅读：</strong> 下面的程序输出什么？</p>

<div style="font-size:0.72em;">

```C
char s1[20] = "abc", s2[] = "def";
strcpy(s1, s2);
strcat(s1, "ghi");
printf("%s %d\n", s1, (int)strlen(s1));
```

</div>

<p style="margin:0.25rem 2rem;"><strong>4. 纠错：</strong> 下面的代码有两处错误，找出来并改正。</p>

<div style="font-size:0.72em;">

```C
char s[3];
strcpy(s, "abc");

char *p;
strcpy(p, "hi");
```

</div>

---


<!-- slide data-notes="" -->

#####

---

<div class="bottom20"></div>

<hr class="width50 center">

## 未完待续

---


