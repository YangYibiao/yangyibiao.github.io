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
<style>.reveal pre code{max-height:none!important;overflow:visible!important}.small-code pre{font-size:1em!important}.left-justify p,.left-justify li{text-align:left!important}</style>

# 智能程序设计（C语言）

<hr class="width50 center">

## 指针数组与函数指针

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)



<!-- slide data-notes="" -->

##### 提纲

---

- 指针家族: 四种声明

- 指向指针的指针

- 指针数组与带参数的 main

- 函数指针与 qsort

- 课堂编码: 函数指针 apply

- 指针声明怎么读 (复杂声明的解读小结)


<!-- slide data-notes="" -->

##### 本讲分层：核心、演示与自学

---

<div style="display:flex;align-items:flex-start;gap:28px;font-size:0.8em;line-height:1.55;text-align:left;">

<div style="flex:1;">

<div style="font-weight:700;color:#268bd2;margin-bottom:4px;">核心（课堂必讲）</div>

- 指针家族与指向指针的指针
- 函数指针 + `apply` 任务
- `qsort` 的比较函数

</div>

<div style="flex:1;">

<div style="font-weight:700;color:#859900;margin-bottom:4px;">演示 / 自学（课后消化）</div>

- 命令行参数
- 函数指针的其他用途
- 三角函数表
- 指针声明阅读练习

</div>

</div>

<div style="margin-top:10px;padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;font-size:0.75em;line-height:1.45;">
<b>取舍:</b> 先完成核心内容和 `apply` 任务；演示部分按时间选讲，声明阅读作为课后练习。
</div>

---


<!-- slide data-notes="" -->##### 指针家族: 四种声明

---

<div style="font-size:0.78em;line-height:1.5;text-align:left;">

<table style="width:100%;border-collapse:collapse;">
<tr style="color:#586e75;">
<th style="text-align:left;padding:4px 6px;border-bottom:1px solid #d6d6c8;">声明</th>
<th style="text-align:left;padding:4px 6px;border-bottom:1px solid #d6d6c8;">名称</th>
<th style="text-align:left;padding:4px 6px;border-bottom:1px solid #d6d6c8;">出现位置</th>
</tr>
<tr><td style="padding:3px 6px;"><code>int *p</code></td><td style="padding:3px 6px;">指向 int 的指针</td><td style="padding:3px 6px;">10-2 / 11-1</td></tr>
<tr><td style="padding:3px 6px;"><code>int **p</code></td><td style="padding:3px 6px;">指向指针的指针</td><td style="padding:3px 6px;">12-2 开头 (本节)</td></tr>
<tr><td style="padding:3px 6px;"><code>int *p[N]</code></td><td style="padding:3px 6px;">指针数组</td><td style="padding:3px 6px;">12-2 的 argv / 函数指针数组</td></tr>
<tr><td style="padding:3px 6px;"><code>int (*p)[N]</code></td><td style="padding:3px 6px;">指向数组的指针 (行指针)</td><td style="padding:3px 6px;">11-2 二维数组的列</td></tr>
</table>

<div style="margin-top:10px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #268bd2;border-radius:4px;">
括号的位置决定含义: <code>int *p[N]</code> 先和 <code>[]</code> 结合, 是指针数组; <code>int (*p)[N]</code> 先和 <code>*</code> 结合, 是行指针.
</div>

<div style="margin-top:8px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
11-2 处理二维数组的列时已经用过 <code>int (*p)[NUM_COLS]</code>; 本节先看 <code>int **p</code>, 再看指针数组, 最后在声明读法页统一对比.
</div>

</div>

---
<!-- slide data-notes="" -->


##### 指向指针的指针 (1/2): 按值传递不够

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.3;font-size:0.62em;">

```C{.line-numbers}
void skip_spaces(char *p)
{
  while (*p == ' ')
    p++;
  printf("%s\n", p);
}

int main(void)
{
  char str[] = "   hello";
  char *p = str;

  skip_spaces(p);
  printf("%s\n", p);
  return 0;
}
```

<div style="margin-top:8px;">
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-strings/code/pointer-to-pointer-bug.c" style="display:inline-block;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 按值传递: pointer-to-pointer-bug.c</a>
</div>

</div>

<div style="flex:1;font-size:0.66em;">

函数参数按值传递. 调用 `skip_spaces(p)` 时, p 的值被复制给形参.

函数内的 `p` 是副本, 在函数里移动它, 调用者的 `p` 不受影响.

程序输出: 第一行是 `hello`, 第二行开头仍有三个空格, 后接 `hello`.

如果希望函数修改指针变量本身 (让它指向别处), 需要把指针的地址传进去.

这样做需要使用指向指针的指针.

</div>

</div>

<!-- slide data-notes="" -->

##### 指向指针的指针 (2/2): char ** 修改调用者指针

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.3;font-size:0.62em;">

```C{.line-numbers}
void skip_spaces(char **p)
{
  while (**p == ' ')
    (*p)++;
}

int main(void)
{
  char str[] = "   hello";
  char *p = str;

  skip_spaces(&p);
  printf("%s\n", p);   /* hello */
  return 0;
}
```

<div style="margin-top:8px;">
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-strings/code/pointer-to-pointer.c" style="display:inline-block;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 修正版: pointer-to-pointer.c</a>
</div>

</div>

<div style="flex:1;font-size:0.66em;">

`char **p` 表示 p 指向一个 `char *` 变量.

实参是 `&p`, 类型为 `char **`; 形参 `p` 保存调用者指针变量的地址.

`*p` 就是调用者的 `p`; `(*p)++` 让它指向下一个字符.

因此函数返回后, 调用者的 `p` 已经指向 `hello` 的首字符.

括号不能省略: `*p++` 等价于 `*(p++)`, 移动的是形参 p 本身, 而不是调用者的指针.

</div>

</div>

<!-- slide data-notes="" -->


##### 指向函数的指针: 函数名就是地址

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.3;font-size:0.6em;">

```C
double integrate(double (*f)(double), double a, double b);
```

```C
double integrate(double f(double), double a, double b);
```

</div>

<div style="flex:1;font-size:0.6em;">

C 不要求指针只指向数据; 也可以有指向函数的指针.

函数占用内存单元, 因此每个函数都有一个地址.

可以像使用指向数据的指针一样使用函数指针.

将函数指针作为参数传递是相当普遍的.

</div>

</div>

<!-- slide data-notes="" -->

##### integrate: 把函数作为参数

---

<div style="display:grid;grid-template-columns:1.08fr 1fr;gap:24px;align-items:start;">

<div class="left-justify" style="font-size:0.84em;text-align:left;">

integrate 求函数 f 在 a 到 b 之间的积分; 把 f 作为参数, 同一个 integrate 就能处理不同函数.

```C
double integrate(double (*f)(double),
                 double a, double b);

double result = integrate(sin, 0.0, PI/2);
```

- `*f` 两边的括号表示 f 是==指向函数的指针==;
- 去掉括号写成 `double f(double)` 也可以, 编译器同样当作函数指针参数;
- 函数名后面没有括号时生成指向该函数的指针, 调用时直接传 `sin`;
- `PI` 需要自己定义, 如 `#define PI 3.141592653589793`.

</div>

<div class="left-justify" style="font-size:0.84em;text-align:left;">

在 integrate 函数体里, 可以调用 f 指向的函数:

```C
double y = (*f)(x);   /* 等价于 f(x) */
```

- `(*f)(x)` 先解引用 f, 再调用得到的函数;
- `f(x)` 是允许的简写, 两者效果相同;
- 这就是"把函数当参数": 循环不变, 只换传入的函数.

</div>

</div>

<!-- slide data-notes="" -->

##### 课堂编码: 函数指针 apply (10 分钟)

---

<div id="apply-page" style="font-size:0.62em;line-height:1.45;text-align:left;">

<style>#apply-page pre code{font-size:14px!important;line-height:1.25!important;}</style>

==任务==: 实现 `void apply(int a[], int n, int (*f)(int))`，把函数 `f` 应用到数组每个元素，直接修改原数组。

样例输出:

```text
square: 1 4 9 16 25
negate: -1 -4 -9 -16 -25
```

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:10px;">

<div style="flex:1.05;">

<div class="col-label">函数骨架</div>

```C{.line-numbers}
void apply(int a[], int n, int (*f)(int))
{
  /* TODO: 遍历 a[0..n-1],
     把 a[i] 替换成 f(a[i]) */
}
```

<div style="margin-top:8px;">
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-strings/code/task-apply.c" style="display:inline-block;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:1em;text-decoration:none;">⚡ 在 VS Code 中打开 task-apply.c (骨架)</a>
</div>

</div>

<div style="flex:1;">

<div style="padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>完成标准:</b>
<div>· apply 内只能通过 <code>f(a[i])</code> 调用，不能直接写 <code>square</code>/<code>negate</code></div>
<div>· 原地修改数组，不复制整个数组</div>
<div>· 同一个 apply 分别传入 square、negate，得到两组结果</div>
</div>

<div style="margin-top:8px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #268bd2;border-radius:4px;">
<b>想一想:</b> 为什么 <code>main</code> 只改传入的函数，就能改变 apply 的行为？<code>f</code> 的类型为什么是 <code>int (*)(int)</code>？
</div>

</div>

</div>

</div>

---


<!-- slide data-notes="" -->


##### qsort: 用比较函数排序

---

**一句话**: qsort 不知道元素怎么比, 由比较函数告诉它.

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.4;font-size:0.62em;">

```C
void qsort(void *base, size_t nmemb, size_t size,
           int (*compar)(const void *, const void *));
```

</div>

<div style="flex:1;font-size:0.64em;">

C 库中一些功能强大的函数要求把函数指针作为参数.

其中之一是 qsort, 原型在 `<stdlib.h>` 里。

qsort 是一个通用的排序函数, 能够对任何数组进行排序.

必须告诉 qsort 如何确定两个数组元素中的哪个"更小".

做法: 给 qsort 传一个==指向比较函数的指针==.

base 必须指向数组中的第一个元素 (或要排序的部分中的第一个元素).

nmemb 是要排序的元素数.

size 是每个数组元素的大小, 以字节为单位.

compar 是指向比较函数的指针.

</div>

</div>

<!-- slide data-notes="" -->

##### qsort: 比较函数怎么写

---

<div style="font-size:0.92em;">

比较函数拿到两个元素的指针 p、q, 返回一个整数:

- 如果 `*p` "小于" `*q`, 返回负数;
- 如果 `*p` "等于" `*q`, 返回零;
- 如果 `*p` "大于" `*q`, 返回正数.

例如, 比较两个 int:

```C
int cmp_int(const void *p, const void *q)
{
  int a = *(const int *)p, b = *(const int *)q;
  return (a > b) - (a < b);
}
```

调用时把函数名传给 qsort:

`qsort(a, n, sizeof(a[0]), cmp_int);`

</div>

<!-- slide data-notes="" -->

##### 接下来：演示与自学内容

---

以下内容用于扩展视野和练习，不占用核心讲解时间：

- 命令行参数与 `main`
- 函数指针的其他用途
- 用函数指针列三角函数表
- 复杂指针声明的阅读练习

<div class="tip">
<span class="label">课堂建议</span>
核心内容完成后，可选择三角函数表或声明阅读现场演示；其余留给课后。
</div>

---


<!-- slide data-notes="" -->


##### 命令行参数: 带参数的 main（演示/选学）

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.4;font-size:0.62em;">

```
ls
ls -l
ls -l remind.c
```

```C
int main(int argc, char *argv[])
{
  …
}
```

</div>

<div style="flex:1;font-size:0.64em;">

运行程序时, 经常需要提供一些信息.

这可能包括文件名或修改程序行为的开关.

UNIX `ls` 命令的示例:

命令行信息对所有程序都是可用的, 不仅仅是操作系统命令.

要用==命令行参数==, main 必须带两个参数:

命令行参数在 C 标准中称为 ==程序参数==.

</div>

</div>

<!-- slide data-notes="" -->

##### 命令行参数: 带参数的 main（续，演示/选学）

---

`argc` 与 `argv` 的含义:

| 表达式 | 含义 |
| ---- | ---- |
| `argc` | 命令行参数的数量 (含程序名) |
| `argv[0]` | 程序名 |
| `argv[1]` … `argv[argc-1]` | 其余命令行参数 |
| `argv[argc]` | 空指针 NULL |

以 `./demo names.dat dates.dat` 为例, `argc` 为 3: `argv[0]` = `"./demo"`, `argv[1]` = `"names.dat"`, `argv[2]` = `"dates.dat"`, `argv[3]` = `NULL`.

`argv` 是一个==指针数组==: 元素类型是 `char *`, 分别指向一个参数字符串. 类似地, `int *pa[5]` 是含 5 个 `int *` 元素的数组, `pa[0]` 的类型是 `int *`.

<!-- slide data-notes="" -->

##### 函数指针数组: 用编号选择函数（演示）

---

<div style="display:grid;grid-template-columns:1fr 1fr;gap:24px;align-items:start;">

<div style="font-size:0.84em;">

函数指针可以像数据指针一样==保存到变量、组成数组、作为参数和返回值==.

```C
void (*pf)(int);   /* 指向 "参数 int、返回 void" 的函数 */
pf = f;            /* 让 pf 指向 f */
pf(i);             /* 调用 f(i), 等价于 (*pf)(i) */
```

- `pf` 是一个变量, 保存函数的地址;
- `pf(i)` 与 `(*pf)(i)` 等价.

</div>

<div style="font-size:0.84em;">

函数指针数组可以按编号选择要调用的函数:

```C
void (*ops[2])(int) = {f, g};
ops[0](i);   /* 调用 f(i) */
ops[1](i);   /* 调用 g(i) */
```

把"做什么"变成数据, 常用于命令表和回调.

</div>

</div>

<!-- slide data-notes="" -->

##### 三角函数表: 同一个循环换函数（演示）

---

**本页目标**: 同一个 tabulate, 依次传入 sin、cos、tan.

==现场演示==: 输入初值、终值、步长, 打印 sin、cos、tan 三张三角函数表

样例:

```
输入初值: 0
输入终值: 0.5
输入步长: 0.1

     x        f(x)
  -------    -------
  0.00000    1.00000
  0.10000    0.99500
  ...
```

<span class="blue">:fa-lightbulb-o:</span> 提示: 同一个循环跑三次, 每次换一个数学函数——怎么把"函数"当作参数传进去?

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-strings/code/skeleton.c" style="display:inline-block;margin-top:8px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 skeleton.c</a>


<!-- slide data-notes="" -->

##### 三角函数表: 同一个循环换函数（演示参考）

---

<div style="display:flex;align-items:flex-start;gap:24px;" class="split-rule">

<div class="small-code" style="flex:1.4;min-width:0;font-size:0.62em;">

<div class="col-label">代码</div>


```C{.line-numbers}
/* 列三角函数表: 函数指针作参数 */
#include <stdio.h>
#include <math.h>

void tabulate(double (*f)(double),
              double a, double b,
              double step)
{
  int n = (int)((b - a) / step + 0.5);
  printf("     x       f(x)\n");
  for (int i = 0; i <= n; i++) {
    double x = a + i * step;
    printf("  %7.5f  %7.5f\n", x, f(x));
  }
}
```

</div>

<div style="flex:1;min-width:0;font-size:0.64em;">

<div class="col-label">要点</div>


- ==函数指针== `f` 作参数: `tabulate(f, a, b, step)`——三次调用传 `cos`/`sin`/`tan`

- `f(x)` 调用指针指向的函数——循环体一模一样, 只换函数

- `main` 只需读入 `a`、`b`、`step`, 再调用三次: `tabulate(cos, a, b, step);`、`tabulate(sin, ...);`、`tabulate(tan, ...);`

- 函数指针的典型用途: 把"做什么"也变成参数

</div>

</div>

<!-- slide data-notes="" -->

##### 指针声明怎么读: 规则与圆括号（自学/练习）

---

<div style="display:grid;grid-template-columns:1fr 1fr;gap:24px;align-items:start;">

<div style="font-size:0.82em;">

==两条读法规则==:

1. ==从标识符出发==, 由内向外读;
2. 有选择时, ==`[]` 和 `()` 优先于 `*`==; 圆括号可以改变优先级.

</div>

<div style="font-size:0.82em;">

==之字形读法==: 从标识符往右读 (`[]`/`()`) → 折回往左读 (`*`) → 再往右……直到读完.

</div>

</div>

<div style="font-size:0.82em;">

```C
int *ap[10];        /* ap 先和 [] 结合: 指针数组 */
float *fp(float);   /* fp 先和 () 结合: 返回指针的函数 */
int (*p)[NUM_COLS]; /* p 先是指针: 行指针 */
void (*pf)(int);    /* pf 是函数指针 */
```

</div>

`int *p[10]` 是==指针数组==, `int (*p)[10]` 是==行指针==, 只差一对圆括号: ==加括号让 `*` 从最后结合变成最先结合==.

<div style="margin-top:10px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
11-2 的二维数组列已经用过 `int (*p)[NUM_COLS]`; 这里和 `int *p[10]` 放在一起正式对比.
</div>

<!-- slide data-notes="" -->##### 指针声明怎么读 · 综合练习（自学/练习）

---

<div style="font-size:0.85em;line-height:1.6;">

==先遮住类型名, 从标识符开始, 逐层读出下列声明的含义:==

1. `int *p[5];`

2. `int (*p)[5];`

3. `char *(*f[3])(char *);`

4. `int *(*x[10])(void);`

</div>

<span class="blue">:fa-lightbulb-o:</span> 提示: 从标识符出发; 有圆括号先看圆括号; `[]`/`()` 与标识符先结合, 再考虑 `*`

<details style="font-size:0.8em;margin-top:10px;">
<summary style="cursor:pointer;color:#268bd2;">参考答案 (点击展开)</summary>

1. `p` 是数组 (5 个元素), 元素是 `int *` → ==指针数组==

2. `p` 是指针, 指向"含 5 个 int 的数组" → ==行指针==

3. `f` 是数组 (3 个元素), 元素是函数指针: 参数 `char *`, 返回 `char *`

4. `x` 是数组 (10 个元素), 元素是函数指针: 无参, 返回 `int *`

</details>

---

<!-- slide data-notes="" -->

##### 课堂小测

---

1. `int **pp;` 是什么？它和 `int *p;` 的区别？

2. `int a[5]; int *pa[5];` 中，`pa` 是什么？`pa[0]` 是什么类型？

3. `int (*f)(int, int);` 声明的是什么？`f = add;` 之后怎么通过 f 调用 add？

4. `qsort` 的第四个参数是什么类型？为什么排序函数需要它？


<!-- slide data-notes="" -->

#####

---

<div class="bottom20"></div>

<hr class="width50 center">

## 未完待续


