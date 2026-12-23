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

# 智能程序设计（C语言）

<hr class="width50 center">

## 多文件组织

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)



<!-- slide data-notes="" -->

##### 本讲路线图：预处理 → 分文件 → 构建

---

<div style="font-size:0.7em;line-height:1.5;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
多文件程序的核心：<b>头文件放声明，.c 放定义；每个 .c 单独编译，链接器把它们拼起来</b>.
</div>

<div style="display:flex;align-items:stretch;gap:14px;margin-top:12px;">

<div style="flex:1;padding:10px 12px;background:#f7f9fc;border:2px solid #268bd2;border-radius:8px;">
<div class="col-label">① 预处理与宏</div>
<code>#define</code> 文本替换<br>
带参宏<br>
<code>#include</code> 插入文件
</div>

<div style="flex:1;padding:10px 12px;background:#fdf6e3;border:2px solid #b58900;border-radius:8px;">
<div class="col-label">② 多文件与头文件</div>
<code>foo.c</code> / <code>foo.h</code><br>
函数原型 / 共享宏 / 类型<br>
<code>static</code> / <code>extern</code> / 头文件保护
</div>

<div style="flex:1;padding:10px 12px;background:#eef4e6;border:2px solid #859900;border-radius:8px;">
<div class="col-label">③ 构建与运行</div>
编译 <code>.c</code> → <code>.o</code><br>
链接 → 可执行文件<br>
<code>makefile</code> / 运行 RPN 计算器
</div>

</div>

<div style="margin-top:12px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
演示例：RPN 计算器（逆波兰表示法，即后缀表达式） <code>calc.c</code> + <code>stack.c/.h</code> + <code>token.c/.h</code> + <code>Makefile</code>；最后运行 <code>./calc</code> 得到 <code>175</code>.
</div>

</div>

---

<!-- slide data-notes="" -->

##### 预处理与宏: 编译前的文本替换

---

<div class="pp-demo" style="font-size:0.66em;line-height:1.42;text-align:left;">

<style>.pp-demo pre code{font-size:14px!important;line-height:1.22!important;}</style>

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
编译前的<b>预处理</b>阶段处理 <code>#</code> 开头的命令：<code>#include</code> 插入文件，<code>#define</code> 做<b>纯文本替换</b>，<code>#ifndef</code> 做条件编译.
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:8px;">

<div style="flex:1.05;min-width:0;">

<div class="col-label">celsius.c（预处理前）</div>

```C
#define FREEZING_PT 32.0
#define SCALE_FACTOR (5.0 / 9.0)

double to_celsius(double fahr)
{
  return (fahr - FREEZING_PT) * SCALE_FACTOR;
}
```

<div style="margin-top:6px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>现场演示:</b> <code>clang -E -P celsius.c</code>（<code>-E</code> 只做预处理，<code>-P</code> 去掉行号标记）
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/14-multi-file/code/files/celsius.c" style="display:inline-block;margin-left:6px;padding:3px 9px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.9em;text-decoration:none;">⚡ 打开 celsius.c</a>
</div>

</div>

<div style="flex:0.95;min-width:0;">

<div class="col-label">预处理后（宏已替换）</div>

```console
$ clang -E -P celsius.c
double to_celsius(double fahr)
{
  return (fahr - 32.0) * (5.0 / 9.0);
}
```

<div style="margin-top:6px;padding:5px 8px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> <code>#define</code> 只做文本替换，不是变量、没有类型；宏行末<b>不能加分号</b>.<br>
<b>易错:</b> <code>#define N = 100</code>（多等号）；<code>#define N 100;</code>（多分号）.
</div>

</div>

</div>

<div style="margin-top:7px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
宏名习惯全大写；所有“异常”现象都源于“纯文本替换”——预处理后的代码里 <code>FREEZING_PT</code>/<code>SCALE_FACTOR</code> 已经不在了.
</div>

</div>

---

<!-- slide data-notes="" -->

##### 带参宏: 括号与副作用

---

<div style="font-size:0.68em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
带参宏也是<b>文本替换</b>：参数原样替换到宏体里，不先求值，也没有类型.
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:9px;">

<div style="flex:1.1;min-width:0;">

```C
#define MAX(a, b) ((a) > (b) ? (a) : (b))

x = MAX(p + q, r + s);
/* 展开: x = ((p + q) > (r + s) ? (p + q) : (r + s)); */
```

</div>

<div style="flex:0.9;min-width:0;">

- <b>每个参数和整个宏体都要加括号</b>；`MAX(x & 1, y)` 不加括号会改变运算顺序
- 实参原样替换：`MAX(i++, j)` 可能让 `i++` 执行两次 → <b>不要传带副作用的实参</b>
- 宏名与左括号之间<b>不能有空格</b>：`MAX (a,b)` 会被当成无参宏

<div style="margin-top:7px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> 加括号；避免副作用；名字和 <code>(</code> 紧挨着.
</div>

<div style="margin-top:7px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>现场演示:</b> <code>clang -E -P macro-args.c</code> 观察带参宏展开结果
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/14-multi-file/code/files/macro-args.c" style="display:inline-block;margin-left:6px;padding:3px 9px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.9em;text-decoration:none;">⚡ 打开 macro-args.c</a>
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 演示: 带参宏的展开结果

---

<div class="pp-demo" style="font-size:0.64em;line-height:1.38;text-align:left;">

<style>.pp-demo pre code{font-size:14px!important;line-height:1.22!important;}</style>

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
带参宏把实参<b>原样文本替换</b>进宏体：<code>MAX(i++, j)</code> 展开后 <code>i++</code> 出现两次；<code>BAD_MAX</code> 不加括号会改变运算顺序.
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:8px;">

<div style="flex:1;min-width:0;">

<div class="col-label">macro-args.c（预处理前）</div>

```C
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define BAD_MAX(a, b) a > b ? a : b

int main(void)
{
    int p = 3, q = 5, r = 1, s = 2;
    int x = MAX(p + q, r + s);

    int i = 1, j = 2;
    x = MAX(i++, j);       /* i++ 会被展开两次 */

    x = 8 / BAD_MAX(2, 4); /* 运算顺序被改变 */
    return 0;
}
```

</div>

<div style="flex:1;min-width:0;">

<div class="col-label">预处理后（<code>clang -E -P</code>）</div>

```console
$ clang -E -P macro-args.c
int main(void)
{
    int p = 3, q = 5, r = 1, s = 2;
    int x = ((p + q) > (r + s) ? (p + q) : (r + s));
    int i = 1, j = 2;
    x = ((i++) > (j) ? (i++) : (j));
    x = 8 / 2 > 4 ? 2 : 4;
    return 0;
}
```

</div>

</div>

<div style="margin-top:7px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>现场演示:</b> <code>clang -E -P macro-args.c</code>
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/14-multi-file/code/files/macro-args.c" style="display:inline-block;margin-left:6px;padding:3px 9px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.9em;text-decoration:none;">⚡ 打开 macro-args.c</a>
</div>

<div style="margin-top:5px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>看输出:</b> <code>MAX(i++, j)</code> 展开后 <code>i++</code> 出现两次；<code>BAD_MAX</code> 那行变成 <code>8 / 2 > 4 ? 2 : 4</code>.
</div>

</div>

---

<!-- slide data-notes="" -->

##### 多文件组织: 为什么拆、怎么拆

---

<div style="font-size:0.64em;line-height:1.4;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
把相关函数和变量放进同一个 <code>.c</code>；对外提供的函数在 <code>.h</code> 中声明原型；<code>main</code> 单独一个文件. 好处：结构清晰、可单独编译、便于复用.
</div>

<div style="display:flex;align-items:flex-start;gap:16px;margin-top:7px;">

<div style="flex:1;min-width:0;">

- 每个对外函数的文件 <code>foo.c</code> 配一个同名 <code>foo.h</code>：放原型、共享宏/类型
- 只在 <code>foo.c</code> 内部用的函数加 <code>static</code>，<b>不写进</b> <code>foo.h</code>
- <code>foo.c</code> 也 <code>#include "foo.h"</code>，让编译器核对原型与定义
- 只有 <code>main</code> 的文件通常不需要头文件

<div style="margin-top:5px;padding:4px 8px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<code>calc.c → stack.h, token.h</code><br>
<code>stack.c → stack.h</code>；<code>token.c → token.h</code>
</div>

</div>

<div style="flex:1;min-width:0;text-align:center;">
<svg viewBox="0 0 400 180" style="display:block;width:100%;max-width:520px;height:auto;margin:0 auto;" role="img" aria-label="RPN 计算器拆分为三个源文件">
  <defs>
    <marker id="mf-src-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="200" y="14" font-size="11" fill="#586e75" text-anchor="middle">RPN 计算器: 按功能拆成三个源文件</text>

    <rect x="140" y="26" width="120" height="44" rx="6" fill="#dceaf5" stroke="#268bd2" stroke-width="2"/>
    <text x="200" y="45" font-size="12.5" font-weight="700" fill="#073642" text-anchor="middle">calc.c</text>
    <text x="200" y="61" font-size="9" fill="#586e75" text-anchor="middle">main · 主循环</text>

    <rect x="10" y="100" width="120" height="50" rx="6" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="70" y="119" font-size="12" font-weight="700" fill="#073642" text-anchor="middle">token.c</text>
    <text x="70" y="136" font-size="9.5" fill="#586e75" text-anchor="middle">get_token()</text>

    <rect x="252" y="94" width="138" height="76" rx="6" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="321" y="112" font-size="12" font-weight="700" fill="#073642" text-anchor="middle">stack.c</text>
    <text x="321" y="128" font-size="9.5" fill="#586e75" text-anchor="middle">push / pop / ...</text>
    <text x="321" y="145" font-size="8.5" fill="#93a1a1" text-anchor="middle">表示栈的变量</text>
    <text x="321" y="160" font-size="8.5" fill="#93a1a1" text-anchor="middle">(contents/top) 也放这里</text>

    <line x1="160" y1="70" x2="72" y2="98" stroke="#268bd2" stroke-width="1.6" marker-end="url(#mf-src-arrow)"/>
    <line x1="240" y1="70" x2="322" y2="92" stroke="#268bd2" stroke-width="1.6" marker-end="url(#mf-src-arrow)"/>
    <text x="103" y="87" font-size="8.5" fill="#268bd2" text-anchor="middle">调用</text>
    <text x="297" y="87" font-size="8.5" fill="#268bd2" text-anchor="middle">调用</text>
    <text x="200" y="174" font-size="9" fill="#586e75" text-anchor="middle">每个 .c 单独编译; 相关的函数和变量放在一起</text>
  </g>
</svg>
</div>

</div>

<div style="margin-top:5px;padding:4px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> 头文件放<b>声明</b>，<code>.c</code> 放<b>定义</b>；头文件不单独编译，随包含它的 <code>.c</code> 一起编译.
</div>

</div>

---

<!-- slide data-notes="" -->

##### 头文件与 #include

---

<div style="font-size:0.64em;line-height:1.42;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<code>#include</code> 把文件内容插入当前位置：<code>#include "stack.h"</code> 先搜源文件目录，<code>#include &lt;stdio.h&gt;</code> 搜系统头文件目录. 自己写的头文件用双引号.<br><b>头文件保护：</b>代码中的 <code>#ifndef STACK_H / #define STACK_H / #endif</code> 用于防止同一个头文件被重复包含，下一页详讲.
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:8px;">

<div style="flex:1.1;min-width:0;">

```C
/* stack.h */
#ifndef STACK_H
#define STACK_H

#define STACK_SIZE 100

void make_empty(void);
int is_empty(void);
void push(int i);
int pop(void);

#endif
```

</div>

<div style="flex:0.9;min-width:0;">

<div style="padding:5px 8px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>头文件 .h 放声明：</b>函数原型、宏、类型定义、<code>extern</code> 变量声明.<br>
<b>源文件 .c 放定义：</b>函数体、变量定义.
</div>

- 调用方包含头文件才知道函数原型
- 定义文件也包含头文件，编译器核对原型与定义一致
- 共享的宏/类型/原型只写一处，改一处即可
- 头文件里<b>不要写函数定义</b>（除非 static inline 等特殊情况）

<div style="margin-top:6px;padding:5px 8px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> <code>"..."</code> 自己的头文件；<code>&lt;...&gt;</code> 系统头文件.
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 保护头文件: #ifndef 写法

---

<div style="font-size:0.60em;line-height:1.35;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
同一个头文件可能被间接包含两次；含结构体/typedef/变量定义时会重复定义报错，所以<b>所有头文件都加保护</b>.
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:8px;">

<div style="flex:1.1;min-width:0;">

```C
/* file3.h */
#ifndef FILE3_H
#define FILE3_H

#define TRUE 1
#define FALSE 0
typedef int Bool;

#endif
```

</div>

<div style="flex:0.9;min-width:0;">

- 第一次包含：<code>FILE3_H</code> 未定义 → 定义它并展开内容
- 之后再包含：<code>FILE3_H</code> 已定义 → 整段跳过
- 宏名照文件名取：<code>file3.h</code> → <code>FILE3_H</code>（不能用 <code>.</code>）
- 写法固定：<code>#ifndef</code> / <code>#define</code> / … / <code>#endif</code>

<div style="margin-top:6px;padding:5px 8px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>多个 <code>.c</code> 都包含同一头文件？</b><br>
每个 <code>.c</code> 是独立的翻译单元，分别预处理、编译；保护宏只在各自翻译单元内有效，每个 <code>.c</code> 各自展开一次头文件中的声明，链接时不会冲突.<br>
注意：保护宏只防“同一翻译单元内重复包含”；若头文件中写函数定义或全局变量定义，多个 <code>.c</code> 包含后仍会在链接时重复定义——头文件只放声明，定义放 <code>.c</code>.
</div>

<div style="margin-top:6px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> 每个 <code>.h</code> 都套上保护宏；宏名唯一（用文件名）.
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 例子: 间接重复包含

---

<div style="font-size:0.62em;line-height:1.38;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
同一个翻译单元（同一个 <code>.c</code>）里，<code>stack.h</code> 被直接包含一次、又通过 <code>token.h</code> 间接包含一次.
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:8px;">

<div style="flex:1.1;min-width:0;">

<div class="col-label">代码示例</div>

```C
/* main.c */
#include "stack.h"
#include "token.h"

/* token.h */
#include "stack.h"

/* stack.h */
#ifndef STACK_H
#define STACK_H
typedef struct {
    int data[100];
    int top;
} Stack;
#endif
```

</div>

<div style="flex:0.9;min-width:0;">

<div class="col-label">预处理 main.c 时</div>

<div style="padding:5px 8px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;margin-bottom:6px;">
1. <code>#include "stack.h"</code><br>
   → 展开 <code>stack.h</code>，定义 <code>STACK_H</code><br>
2. <code>#include "token.h"</code><br>
   → 里面又遇到 <code>#include "stack.h"</code><br>
   → <code>STACK_H</code> 已定义，整段跳过
</div>

<div style="padding:5px 8px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>如果没有保护宏：</b><br>
<code>Stack</code> 会被定义两次 → 编译报重复定义错误.
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 文件作用域 static 与 extern

---

<div style="font-size:0.62em;line-height:1.4;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:16px;">

<div style="flex:1.1;min-width:0;">

```C
/* stack.c */
static int top;              /* 只在本文件可见 */
static void stack_error(void)
{
  /* 内部辅助函数，不写进 stack.h */
}
```

```C
/* foo.h */
extern int i;                /* 声明：i 在别处定义 */

/* file1.c */
#include "foo.h"
int i;                       /* 定义：只在一个 .c 中 */
```

</div>

<div style="flex:0.9;min-width:0;">

- <b>文件作用域 static</b>：内部链接，只在本 <code>.c</code>（含它包含的头文件）可见；用于隐藏内部函数/变量，避免不同文件重名
- 与函数内 <code>static</code> 区别：函数内改的是<b>存储期</b>（一直存在）；文件作用域改的是<b>可见性</b>
- <b>extern</b>：共享变量的声明放 <code>.h</code>，<code>int i;</code> 定义只放一个 <code>.c</code>；所有使用的文件都包含头文件
- 类型必须一致：一个文件 <code>int i;</code>，另一个写 <code>extern long i;</code> 会出错
- 只在本文件调用的辅助函数加 <code>static</code>，不写进 <code>.h</code>

<div style="margin-top:6px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> 头文件只放<b>声明</b>（原型、宏、类型、<code>extern</code>）；定义放 <code>.c</code>.
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 构建多文件程序: 编译 → 链接

---

<div style="font-size:0.62em;line-height:1.38;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
每个 <code>.c</code> 单独编译成目标文件 <code>.o</code>；链接器把 <code>.o</code> 和库函数组合成可执行文件，并解决外部引用.
</div>

<div style="display:flex;align-items:flex-start;gap:16px;margin-top:7px;">

<div style="flex:1.05;min-width:0;">

```console
$ clang -c calc.c        # 生成 calc.o
$ clang -c stack.c
$ clang -c token.c
$ clang -o calc calc.o stack.o token.o
```

```console
$ clang -o calc calc.c stack.c token.c
# 一步完成编译 + 链接
```

- 头文件 <code>.h</code> <b>不单独编译</b>，随包含它的 <code>.c</code> 编译
- 每个 <code>.c</code> 生成一个 <code>.o</code>；链接器报错多为缺少定义
- 用 <code>&lt;math.h&gt;</code> 的函数时通常要加 <code>-lm</code>

</div>

<div style="flex:0.95;min-width:0;text-align:center;">
<svg viewBox="0 0 400 190" style="display:block;width:100%;max-width:560px;height:auto;margin:0 auto;" role="img" aria-label="多文件编译与链接流程">
  <defs>
    <marker id="mf-build-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
    <marker id="mf-build-arrow-g" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#859900"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="90" y="14" font-size="12" font-weight="700" fill="#268bd2" text-anchor="middle">① 编译</text>
    <text x="330" y="14" font-size="12" font-weight="700" fill="#859900" text-anchor="middle">② 链接</text>

    <rect x="8" y="26" width="82" height="32" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="49" y="46" font-size="11" fill="#073642" text-anchor="middle">calc.c</text>
    <rect x="8" y="82" width="82" height="32" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="49" y="102" font-size="11" fill="#073642" text-anchor="middle">stack.c</text>
    <rect x="8" y="138" width="82" height="32" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="49" y="158" font-size="11" fill="#073642" text-anchor="middle">token.c</text>

    <rect x="148" y="26" width="72" height="32" rx="5" fill="#eee8d5" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="184" y="46" font-size="10.5" fill="#073642" text-anchor="middle">calc.o</text>
    <rect x="148" y="82" width="72" height="32" rx="5" fill="#eee8d5" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="184" y="102" font-size="10.5" fill="#073642" text-anchor="middle">stack.o</text>
    <rect x="148" y="138" width="72" height="32" rx="5" fill="#eee8d5" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="184" y="158" font-size="10.5" fill="#073642" text-anchor="middle">token.o</text>

    <line x1="90" y1="42" x2="146" y2="42" stroke="#268bd2" stroke-width="1.6" marker-end="url(#mf-build-arrow)"/>
    <line x1="90" y1="98" x2="146" y2="98" stroke="#268bd2" stroke-width="1.6" marker-end="url(#mf-build-arrow)"/>
    <line x1="90" y1="154" x2="146" y2="154" stroke="#268bd2" stroke-width="1.6" marker-end="url(#mf-build-arrow)"/>
    <text x="118" y="37" font-size="8" fill="#586e75" text-anchor="middle">clang -c</text>

    <line x1="220" y1="42" x2="252" y2="42" stroke="#93a1a1" stroke-width="1.3"/>
    <line x1="220" y1="98" x2="252" y2="98" stroke="#93a1a1" stroke-width="1.3"/>
    <line x1="220" y1="154" x2="252" y2="154" stroke="#93a1a1" stroke-width="1.3"/>
    <line x1="252" y1="42" x2="252" y2="154" stroke="#93a1a1" stroke-width="1.3"/>
    <line x1="252" y1="98" x2="284" y2="98" stroke="#859900" stroke-width="1.8" marker-end="url(#mf-build-arrow-g)"/>

    <rect x="286" y="80" width="88" height="36" rx="6" fill="#dceaf5" stroke="#268bd2" stroke-width="2"/>
    <text x="330" y="103" font-size="13" font-weight="700" fill="#268bd2" text-anchor="middle">calc</text>

    <rect x="286" y="146" width="88" height="24" rx="4" fill="#eee8d5" stroke="#b58900" stroke-width="1.2"/>
    <text x="330" y="162" font-size="9.5" fill="#073642" text-anchor="middle">库函数 (libc)</text>
    <line x1="330" y1="146" x2="330" y2="120" stroke="#859900" stroke-width="1.6" marker-end="url(#mf-build-arrow-g)"/>

    <text x="8" y="186" font-size="9" fill="#586e75">头文件 (.h) 不单独编译, 随包含它的 .c 源文件一起编译</text>
  </g>
</svg>
</div>

</div>

</div>

---

<!-- slide data-notes="" -->##### .o 目标文件与编译/链接命令

---

<div class="obj-slide" style="font-size:0.64em;line-height:1.4;text-align:left;">

<style>.obj-slide pre code{font-size:14px!important;line-height:1.2!important;}</style>

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>.o 目标文件</b>：编译器把单个 <code>.c</code> 编译成的机器码 + 符号表；还不能直接运行，需要链接器把多个 <code>.o</code> 合成可执行文件.
</div>

<div style="display:flex;align-items:flex-start;gap:16px;margin-top:7px;">

<div style="flex:1.05;min-width:0;">

<div class="col-label">命令逐项看</div>

```console
$ clang -c calc.c        # 编译 calc.c → calc.o
$ clang -c stack.c       # 编译 stack.c → stack.o
$ clang -c token.c       # 编译 token.c → token.o

$ clang -o calc calc.o stack.o token.o
# 链接：合并 .o + libc，生成可执行文件 calc
```

<div style="margin-top:5px;padding:4px 8px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<code>-c</code> = compile only（只编译，不链接）；<code>-o 名字</code> = output，指定输出文件名.
</div>

</div>

<div style="flex:0.95;min-width:0;">

- <b>编译:</b> 每个 <code>.c</code> 独立编译成 <code>.o</code>；<code>.h</code> 不编译，预处理时插入
- <b>链接:</b> 把多个 <code>.o</code> 和库函数合并，解决“这里调用、那里定义”的符号引用
- 例: <code>calc.o</code> 里有未定义的 <code>push/pop/get_token</code>，链接器去 <code>stack.o</code>/<code>token.o</code> 找定义
- <code>undefined reference</code>：只声明/调用，没有把定义所在的 <code>.o</code> 参与链接
- <code>multiple definition</code>：同一函数/全局变量在多个 <code>.c</code> 或头文件里定义

<div style="margin-top:6px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>一步编译:</b> <code>clang -o calc calc.c stack.c token.c</code> = 编译每个 <code>.c</code> + 链接（适合小项目；Makefile 便于增量重编）.
</div>

</div>

</div>

</div>

---<!-- slide data-notes="" -->

##### makefile: 只重编需要改的部分

---

<div style="font-size:0.62em;line-height:1.38;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
makefile 描述文件之间的依赖关系：修改了某个文件，只重编受影响的 <code>.o</code> 并重新链接.
</div>

<div style="display:flex;align-items:flex-start;gap:16px;margin-top:7px;">

<div style="flex:1.15;min-width:0;">

```
calc: calc.o stack.o token.o
	clang -o calc calc.o stack.o token.o
calc.o: calc.c stack.h token.h
	clang -c calc.c
stack.o: stack.c stack.h
	clang -c stack.c
token.o: token.c token.h
	clang -c token.c
```

</div>

<div style="flex:0.85;min-width:0;">

- 一条规则：<code>目标: 依赖</code>，下一行是重建命令
- <b>命令行行首必须是 TAB</b>；写成 8 个空格会报 <code>missing separator</code>
- 头文件也要写进依赖：改 <code>stack.h</code> 会重编 <code>calc.o</code> 和 <code>stack.o</code>
- 运行 <code>make</code> 即可；<code>make</code> 只执行需要的规则

<div style="margin-top:6px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> 规则三要素 = 目标、依赖、命令；命令行前是 <b>TAB</b>.
</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/14-multi-file/code/files/rpn-complete/Makefile" style="display:inline-block;margin-top:5px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 Makefile</a>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 演示: RPN 计算器拆成多文件

---

<div style="font-size:0.62em;line-height:1.38;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>RPN（Reverse Polish Notation，逆波兰表示法，即后缀表达式）</b>：操作数在前、运算符在后，无需括号；<code>30 5 - 7 *</code> 等价于 <code>(30 - 5) * 7</code>，应输出 <code>175</code>.<br>完整可运行版本在 <code>code/files/rpn-complete/</code>；<code>rpn/</code> 为课堂编码 TODO 骨架.
</div>

<div style="display:flex;align-items:flex-start;gap:16px;margin-top:6px;">

<div style="flex:1.05;min-width:0;">

<div class="col-label">完整版目录: rpn-complete/</div>

```text
rpn-complete/
├── Makefile
├── calc.c      main：读记号、计算、输出
├── stack.c     push/pop/... + static contents/top
├── stack.h     函数原型 + STACK_SIZE
├── token.c     get_token()
└── token.h     get_token 原型
```

```text
calc.c  → stack.h, token.h
stack.c → stack.h
token.c → token.h
```

</div>

<div style="flex:0.95;min-width:0;">

<div class="col-label">构建与运行</div>

```console
$ cd code/files/rpn-complete
$ make
$ ./calc
30 5 - 7 *
175
```

- 在目录下打开 <code>Makefile</code> 和各个 <code>.c/.h</code> 进行现场演示
- 也可一步编译: <code>clang calc.c stack.c token.c -o calc</code>
- 头文件只放<b>声明</b>；定义放 <code>.c</code>
- <code>stack.c</code> 的 <code>contents</code>/<code>top</code> 用 <code>static</code>，只在本文件可见
- Makefile 命令行前是 <b>TAB</b>

<div style="display:flex;flex-wrap:wrap;gap:4px 6px;margin-top:5px;">
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/14-multi-file/code/files/rpn-complete" style="display:inline-block;margin-top:4px;padding:3px 8px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.88em;text-decoration:none;">⚡ 打开 rpn-complete 目录</a>
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/14-multi-file/code/files/rpn-complete/Makefile" style="display:inline-block;margin-top:4px;padding:3px 8px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.88em;text-decoration:none;">⚡ Makefile</a>
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/14-multi-file/code/files/rpn-complete/calc.c" style="display:inline-block;margin-top:4px;padding:3px 8px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.88em;text-decoration:none;">⚡ calc.c</a>
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/14-multi-file/code/files/rpn-complete/stack.c" style="display:inline-block;margin-top:4px;padding:3px 8px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.88em;text-decoration:none;">⚡ stack.c</a>
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/14-multi-file/code/files/rpn-complete/token.c" style="display:inline-block;margin-top:4px;padding:3px 8px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.88em;text-decoration:none;">⚡ token.c</a>
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/14-multi-file/code/files/rpn-complete/stack.h" style="display:inline-block;margin-top:4px;padding:3px 8px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.88em;text-decoration:none;">⚡ stack.h</a>
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/14-multi-file/code/files/rpn-complete/token.h" style="display:inline-block;margin-top:4px;padding:3px 8px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.88em;text-decoration:none;">⚡ token.h</a>
</div>

</div>

</div>

</div>

---
<!-- slide data-notes="" -->##### 源码演示 (1): stack.h 与 stack.c

---

<div class="rpn-src" style="font-size:0.68em;line-height:1.35;text-align:left;max-width:1240px;margin:0 auto;">

<style>.rpn-src pre code{font-size:13px!important;line-height:1.16!important;}</style>

<div style="display:flex;align-items:flex-start;gap:16px;">

<div style="flex:0.72;min-width:0;">

<div class="col-label">stack.h — 只放声明</div>

```C
#ifndef STACK_H
#define STACK_H

#define STACK_SIZE 100

void make_empty(void);
int is_empty(void);
int is_full(void);
void push(int i);
int pop(void);

#endif
```

</div>

<div style="flex:1.28;min-width:0;">

<div class="col-label">stack.c — 定义 + static 内部状态</div>

```C
#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

static int contents[STACK_SIZE];
static int top = 0;

void make_empty(void) { top = 0; }
int is_empty(void) { return top == 0; }
int is_full(void) { return top == STACK_SIZE; }

void push(int i) {
    if (is_full()) {
        fprintf(stderr, "Error: stack overflow\n");
        exit(EXIT_FAILURE);
    }
    contents[top++] = i;
}

int pop(void) {
    if (is_empty()) {
        fprintf(stderr, "Error: stack underflow\n");
        exit(EXIT_FAILURE);
    }
    return contents[--top];
}
```

</div>

</div>

<div style="margin-top:5px;padding:4px 8px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>现场编译:</b> <code>clang -c stack.c</code> 生成 <code>stack.o</code>；<code>stack.h</code> 不单独编译，随 <code>stack.c</code> 一起被包含.
</div>

</div>

---<!-- slide data-notes="" -->##### 源码演示 (2): token.h 与 token.c

---

<div class="rpn-src" style="font-size:0.68em;line-height:1.35;text-align:left;max-width:1240px;margin:0 auto;">

<style>.rpn-src pre code{font-size:13px!important;line-height:1.16!important;}</style>

<div style="display:flex;align-items:flex-start;gap:16px;">

<div style="flex:0.72;min-width:0;">

<div class="col-label">token.h — 只放声明</div>

```C
#ifndef TOKEN_H
#define TOKEN_H

int get_token(void);

#endif
```

</div>

<div style="flex:1.28;min-width:0;">

<div class="col-label">token.c — 读入数字 / 运算符 / EOF</div>

```C
#include <ctype.h>
#include <stdio.h>
#include "token.h"

int get_token(void)
{
    int ch;

    while ((ch = getchar()) != EOF && isspace(ch))
        ;
    if (ch == EOF)
        return EOF;

    if (isdigit(ch)) {
        int value = ch - '0';
        while ((ch = getchar()) != EOF && isdigit(ch))
            value = value * 10 + (ch - '0');
        if (ch != EOF)
            ungetc(ch, stdin);
        return value;
    }
    return ch;
}
```

</div>

</div>

<div style="margin-top:5px;padding:4px 8px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>现场编译:</b> <code>clang -c token.c</code> 生成 <code>token.o</code>；处理后把下一个字符 <code>ungetc</code> 回输入流，留给下一次 <code>get_token()</code>.
</div>

</div>

---<!-- slide data-notes="" -->##### 源码演示 (3): calc.c、Makefile 与链接运行

---

<div class="rpn-src" style="font-size:0.68em;line-height:1.35;text-align:left;max-width:1240px;margin:0 auto;">

<style>.rpn-src pre code{font-size:13px!important;line-height:1.16!important;}</style>

<div style="display:flex;align-items:flex-start;gap:16px;">

<div style="flex:1.08;min-width:0;">

<div class="col-label">calc.c — main 主循环</div>

```C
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
```

</div>

<div style="flex:0.92;min-width:0;">

<div class="col-label">Makefile</div>

```makefile
calc: calc.o stack.o token.o
	clang -o calc calc.o stack.o token.o
calc.o: calc.c stack.h token.h
	clang -c calc.c
stack.o: stack.c stack.h
	clang -c stack.c
token.o: token.c token.h
	clang -c token.c
```

<div style="margin-top:5px;padding:4px 8px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;font-family:Menlo,monospace;font-size:0.92em;line-height:1.4;">
$ clang -c calc.c<br>
$ clang -o calc calc.o stack.o token.o<br>
$ ./calc<br>
30 5 - 7 *<br>
175
</div>

<div style="margin-top:4px;padding:4px 8px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>也可以:</b> 在目录下执行 <code>make</code>，依次编译三个 <code>.c</code> 再链接；最后运行 <code>./calc</code>.
</div>

</div>

</div>

</div>

---<!-- slide data-notes="" -->

##### 课堂编码: 拆成多文件

---

<div style="font-size:0.68em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>任务:</b> 补全 <code>rpn/</code> 下 <code>calc.c</code> / <code>stack.c</code> / <code>token.c</code> 中的 TODO，用 <code>Makefile</code> 构建，运行 <code>./calc</code> 输入 <code>30 5 - 7 *</code>，输出 <code>175</code>（上一页 <code>rpn-complete/</code> 为完整版演示）.
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:9px;">

<div style="flex:1.05;min-width:0;">

<div class="col-label">按检查点推进</div>

<div style="padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>① <code>stack.c</code> / <code>stack.h</code></b>：先能单独编译<br>
<code>clang -c stack.c</code><br>
<b>② <code>token.c</code> / <code>token.h</code></b>：能读入整数和运算符<br>
<b>③ <code>calc.c</code> + <code>Makefile</code></b>：<code>make</code> 联调，运行 <code>./calc</code>
</div>

<div style="margin-top:7px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>提示:</b> 头文件只放声明，定义放 <code>.c</code>；<code>stack.c</code> 内部变量与辅助函数加 <code>static</code>；先 <code>make</code> 看链接错误再回去补函数.
</div>

</div>

<div style="flex:0.95;min-width:0;">

<div class="col-label">验收</div>

```console
$ make
$ ./calc
30 5 - 7 *
175
```

<div style="display:flex;flex-wrap:wrap;gap:6px;margin-top:6px;">
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/14-multi-file/code/files/rpn/Makefile" style="display:inline-block;margin-top:5px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 Makefile</a><a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/14-multi-file/code/files/rpn/calc.c" style="display:inline-block;margin-top:5px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 calc.c</a><a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/14-multi-file/code/files/rpn/stack.c" style="display:inline-block;margin-top:5px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 stack.c</a><a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/14-multi-file/code/files/rpn/token.c" style="display:inline-block;margin-top:5px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 token.c</a>
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 链接期间的错误: undefined reference

---

<div style="font-size:0.68em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
编译通过、链接失败：通常是<b>只有声明，找不到定义</b>. 链接器无法解析外部引用，会报 <code>undefined reference</code> / <code>Undefined symbols</code>.
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:9px;">

<div style="flex:1.05;min-width:0;">

<b>常见原因：</b>

- <b>拼写错误</b>：函数/变量名写错，链接器找不到
- <b>缺少文件</b>：忘记把 <code>token.c</code> 编译/链接进去（例如只给 <code>calc.o stack.o</code>）
- <b>缺少库</b>：用 <code>&lt;math.h&gt;</code> 的函数时需要加 <code>-lm</code>

</div>

<div style="flex:0.95;min-width:0;">

<div class="col-label">错误示例</div>

```console
$ clang -o calc calc.o stack.o
Undefined symbols for architecture arm64:
  "_get_token", referenced from:
      _main in calc.o
```

<div style="margin-top:6px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> 先分清是<b>编译错误</b>（语法/类型）还是<b>链接错误</b>（找不到定义）；检查文件名、拼写和库.
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 课堂小测

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.15;font-size:0.64em;">

```C
/* a.c */
#include <stdio.h>
extern int n;
int main(void) { printf("%d\n", n); return 0; }

/* b.c */
int n = 1;

/* c.c */
static int n = 2;
```

</div>

<div style="flex:1;font-size:0.64em;">

**概念 1**: 头文件里通常放什么？源文件 (.c) 里放什么？

**概念 2**: 为什么头文件要加保护宏 (`#ifndef` … `#define` … `#endif`)？

**阅读**: 左列是三个源文件. 把 a.c、b.c、c.c 一起编译链接, 输出什么？如果漏掉 b.c, 只链接 a.c 和 c.c, 会在哪一步出错？为什么？

**纠错**: make 报 `missing separator`, 最可能是什么原因？应该改成什么？

</div>

</div>


<!-- slide data-notes="" -->

<div class="bottom20"></div>

<hr class="width50 center">

## 未完待续
