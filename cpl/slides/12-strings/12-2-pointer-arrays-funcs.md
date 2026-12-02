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

- 指向指针的指针（含关系图）

- 函数指针: 具体例子、integrate 与 apply

- qsort: 比较函数

- 指针数组: argv 与函数指针数组

- 指针声明怎么读（复杂声明的解读小结）


<!-- slide data-notes="" -->

##### 本讲分层：核心、演示与自学

---

<div style="display:flex;align-items:flex-start;gap:28px;font-size:0.8em;line-height:1.55;text-align:left;">

<div style="flex:1;">

<div style="font-weight:700;color:#268bd2;margin-bottom:4px;">核心（课堂必讲）</div>

- 指针家族与指向指针的指针
- 函数指针 + `integrate` / `apply` 任务
- `qsort` 的比较函数

</div>

<div style="flex:1;">

<div style="font-weight:700;color:#859900;margin-bottom:4px;">演示 / 练习</div>

- 命令行参数
- 函数指针数组
- 三角函数表
- 指针声明阅读练习

</div>

</div>

<div style="margin-top:10px;padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;font-size:0.75em;line-height:1.45;">
<b>取舍:</b> 先完成核心内容和 `apply` 任务；演示与练习按课堂时间安排，声明阅读作为课后练习。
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

<div style="padding:7px 11px;background:#eef4e6;border-left:5px solid #859900;border-radius:6px;font-size:0.72em;line-height:1.45;text-align:left;margin-bottom:10px;">
<b>本页目标:</b> 写一个函数，把调用者的 <code>p</code> 移到第一个非空格字符。先按普通 <code>char *</code> 参数写，观察 <code>main</code> 里的 <code>p</code> 为什么没变；下一页再用 <code>char **</code> 修正。
</div>

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.3;font-size:0.62em;">

<div style="font-weight:700;color:#dc322f;margin-bottom:4px;">错误尝试: 普通 <code>char *</code> 参数</div>

```C{.line-numbers}
void skip_spaces(char *q)
{
  while (*q == ' ')
    q++;
  printf("%s\n", q);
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

函数参数按值传递. 调用 `skip_spaces(p)` 时, p 的值被复制给形参 `q`.

函数内的 `q` 是副本, 在函数里移动它, 调用者的 `p` 不受影响.

程序输出: 第一行是 `hello`, 第二行开头仍有三个空格, 后接 `hello`.

如果希望函数修改指针变量本身 (让它指向别处), 需要把指针的地址传进去.

这样做需要使用指向指针的指针.

</div>

</div>

<!-- slide data-notes="" -->

##### 指向指针的指针 (2/2): char ** 修改调用者指针

---

<div style="padding:7px 11px;background:#eef4e6;border-left:5px solid #859900;border-radius:6px;font-size:0.72em;line-height:1.45;text-align:left;margin-bottom:10px;">
<b>本页目标:</b> 上一页函数只拿到 <code>p</code> 的副本；这一页把 <code>p</code> 的地址 <code>&amp;p</code> 传进去，让函数通过 <code>char **</code> 改写 <code>main</code> 的 <code>p</code>。
</div>

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.3;font-size:0.62em;">

<div style="font-weight:700;color:#859900;margin-bottom:4px;">修正: 传 <code>&amp;p</code>，用 <code>char **pp</code> 接收</div>

```C{.line-numbers}
void skip_spaces(char **pp)
{
  while (**pp == ' ')
    (*pp)++;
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

`char **pp` 表示 pp 指向一个 `char *` 变量.

实参是 `&p`, 类型为 `char **`; 形参 `pp` 保存调用者指针变量 `p` 的地址.

`*pp` 就是调用者的 `p`; `(*pp)++` 让它指向下一个字符.

因此函数返回后, 调用者的 `p` 已经指向 `hello` 的首字符.

括号不能省略: `*pp++` 等价于 `*(pp++)`, 移动的是形参 `pp` 本身, 而不是调用者的指针.

</div>

</div>

<!-- slide data-notes="" -->

##### char ** 关系图: 每个变量里存什么

---

<div style="font-size:0.68em;line-height:1.45;text-align:left;">

<div style="padding:5px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;font-size:0.85em;line-height:1.35;">
<b>例:</b> <code style="white-space:pre">char str[] = "   hello";</code> <code>char *p = str;</code> <code>char **pp = &amp;p;</code>
</div>

<div style="margin-top:7px;padding:3px 5px;background:#fdf6e3;border:1px solid #e7e0c9;border-radius:8px;">
<svg viewBox="0 0 1120 190" width="100%" style="display:block;font-family:-apple-system,'PingFang SC',sans-serif;">
<defs>
<marker id="arr" markerWidth="10" markerHeight="10" refX="8" refY="3" orient="auto" markerUnits="strokeWidth">
<path d="M0,0 L0,6 L9,3 z" fill="#586e75"/>
</marker>
</defs>

<text x="40" y="25" font-size="20" font-weight="700" fill="#073642">pp <tspan font-size="14" font-weight="400" fill="#586e75">(char **)</tspan></text>
<text x="300" y="25" font-size="20" font-weight="700" fill="#073642">p <tspan font-size="14" font-weight="400" fill="#586e75">(char *)</tspan></text>
<text x="580" y="25" font-size="20" font-weight="700" fill="#073642">str[] <tspan font-size="14" font-weight="400" fill="#586e75">(char[9])</tspan></text>
<text x="300" y="47" font-size="15" fill="#dc322f">&amp;p = 0x2000（p 的门牌号）</text>
<text x="580" y="47" font-size="15" fill="#dc322f">&amp;str[0] = 0x1000</text>

<rect x="40" y="60" width="170" height="54" rx="8" fill="#eef4e6" stroke="#859900" stroke-width="2"/>
<text x="125" y="94" text-anchor="middle" font-family="Menlo,monospace" font-size="21" fill="#073642">0x2000</text>
<text x="125" y="132" text-anchor="middle" font-size="15" fill="#586e75">= &amp;p</text>

<rect x="300" y="60" width="170" height="54" rx="8" fill="#f7f9fc" stroke="#268bd2" stroke-width="2"/>
<text x="385" y="94" text-anchor="middle" font-family="Menlo,monospace" font-size="21" fill="#073642">0x1000</text>
<text x="385" y="132" text-anchor="middle" font-size="15" fill="#586e75">= &amp;str[0]</text>

<g font-family="Menlo,monospace" font-size="21" text-anchor="middle">
<rect x="580" y="60" width="52" height="54" fill="#fff4f2" stroke="#dc322f" stroke-width="2"/>
<text x="606" y="94" fill="#073642">␣</text>
<rect x="634" y="60" width="52" height="54" fill="#f7f9fc" stroke="#93a1a1"/>
<text x="660" y="94" fill="#073642">␣</text>
<rect x="688" y="60" width="52" height="54" fill="#f7f9fc" stroke="#93a1a1"/>
<text x="714" y="94" fill="#073642">␣</text>
<rect x="742" y="60" width="52" height="54" fill="#f7f9fc" stroke="#93a1a1"/>
<text x="768" y="94" fill="#073642">h</text>
<rect x="796" y="60" width="52" height="54" fill="#f7f9fc" stroke="#93a1a1"/>
<text x="822" y="94" fill="#073642">e</text>
<rect x="850" y="60" width="52" height="54" fill="#f7f9fc" stroke="#93a1a1"/>
<text x="876" y="94" fill="#073642">l</text>
<rect x="904" y="60" width="52" height="54" fill="#f7f9fc" stroke="#93a1a1"/>
<text x="930" y="94" fill="#073642">l</text>
<rect x="958" y="60" width="52" height="54" fill="#f7f9fc" stroke="#93a1a1"/>
<text x="984" y="94" fill="#073642">o</text>
<rect x="1012" y="60" width="52" height="54" fill="#f2f4f0" stroke="#93a1a1"/>
<text x="1038" y="94" fill="#586e75">\0</text>
</g>

<line x1="210" y1="87" x2="292" y2="87" stroke="#586e75" stroke-width="2" marker-end="url(#arr)"/>
<text x="251" y="78" text-anchor="middle" font-size="14" fill="#586e75">存 &amp;p</text>
<line x1="470" y1="87" x2="572" y2="87" stroke="#586e75" stroke-width="2" marker-end="url(#arr)"/>
<text x="521" y="78" text-anchor="middle" font-size="14" fill="#586e75">存 &amp;str[0]</text>

<text x="606" y="132" text-anchor="middle" font-size="15" fill="#dc322f">str[0]</text>
<text x="580" y="170" font-size="15" fill="#586e75">␣ = 空格；<tspan font-size="15" fill="#073642">pp</tspan> 存 p 的地址，<tspan font-size="15" fill="#073642">p</tspan> 存 str[0] 的地址</text>
</svg>
</div>

<table style="width:100%;margin-top:6px;border-collapse:collapse;font-size:0.78em;">
<tr style="color:#586e75;">
<th style="text-align:left;padding:2px 5px;border-bottom:1px solid #d6d6c8;width:13%;">表达式</th>
<th style="text-align:left;padding:2px 5px;border-bottom:1px solid #d6d6c8;width:14%;">类型</th>
<th style="text-align:left;padding:2px 5px;border-bottom:1px solid #d6d6c8;">里面存什么</th>
</tr>
<tr><td style="padding:2px 5px;"><code>p</code></td><td style="padding:2px 5px;"><code>char *</code></td><td style="padding:2px 5px;"><code>0x1000</code>，即 <code>&amp;str[0]</code>（首字符地址）</td></tr>
<tr><td style="padding:2px 5px;"><code>&amp;p</code></td><td style="padding:2px 5px;"><code>char **</code></td><td style="padding:2px 5px;"><code>0x2000</code>，p 变量自己的地址（门牌号）</td></tr>
<tr><td style="padding:2px 5px;"><code>pp</code></td><td style="padding:2px 5px;"><code>char **</code></td><td style="padding:2px 5px;"><code>0x2000</code>，即 <code>&amp;p</code></td></tr>
<tr><td style="padding:2px 5px;"><code>*pp</code></td><td style="padding:2px 5px;"><code>char *</code></td><td style="padding:2px 5px;">就是 <code>p</code>，值为 <code>0x1000</code></td></tr>
<tr><td style="padding:2px 5px;"><code>**pp</code></td><td style="padding:2px 5px;"><code>char</code></td><td style="padding:2px 5px;"><code>str[0]</code>（这里是空格）</td></tr>
</table>

<div style="margin-top:6px;padding:4px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;font-size:0.82em;">
调用 <code>(*pp)++</code> 后 p: <code>0x1000</code> → <code>0x1001</code>；pp 仍存 <code>&amp;p</code>。
</div>

</div>

---

<!-- slide data-notes="" -->


##### 指向函数的指针: 函数名就是地址

---

<div style="display:flex;align-items:flex-start;gap:24px;text-align:left;">

<div style="flex:1.25;font-size:0.64em;">

<div class="col-label">具体例子: 用函数指针调用 square</div>

```C
#include <stdio.h>

double square(double x) { return x * x; }

int main(void)
{
  double (*f)(double) = square;  /* 函数名就是地址 */
  printf("%.2f\n", (*f)(3.0));   /* 9.00 */
  printf("%.2f\n", (*f)(4.0));   /* 16.00 */
  return 0;
}
```

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-strings/code/function-pointer-demo.c" style="display:inline-block;margin-top:6px;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 function-pointer-demo.c</a>

</div>

<div style="flex:0.75;font-size:0.68em;">

<div class="col-label">运行结果</div>

```text
9.00
16.00
```

- `f` 保存 `square` 的地址，本身就是函数指针
- `f(3.0)` 可直接调用；`(*f)(3.0)` 也等价
- `(*f)` 先得到函数，函数在调用时又转回函数指针
- `square` 与 `&square` 都表示函数地址

<div style="margin-top:12px;padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;font-size:0.62em;line-height:1.35;">
<b>用途:</b> 把“做什么”作为参数传给 <code>integrate</code>/<code>qsort</code>，同一套代码处理不同函数。
</div>

</div>

</div>

<div style="margin-top:12px;padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;font-size:0.7em;line-height:1.45;text-align:left;">
<b>要点:</b> <code>f</code> 已是指针，<code>f(3.0)</code> 可直接调用；<code>(*f)(3.0)</code> 先得到函数，函数在调用时又转回指针，所以两者等价。作为参数时 <code>double f(double)</code> 也会转成 <code>double (*f)(double)</code>。
</div>

<div style="margin-top:8px;padding:5px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;font-size:0.68em;line-height:1.4;text-align:left;">
<b>括号不能省:</b> <code>(*f)(3.0)</code> 正确；<code>*f(3.0)</code> 会被解析成 <code>*(f(3.0))</code>。
</div>

---
<!-- slide data-notes="" -->

##### integrate: 把函数作为参数

---

<div style="display:grid;grid-template-columns:1.08fr 1fr;gap:24px;align-items:start;">

<div class="left-justify" style="font-size:0.76em;text-align:left;">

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

<div class="left-justify" style="font-size:0.76em;text-align:left;">

在 integrate 函数体里, 可以调用 f 指向的函数:

```C
double y = (*f)(x);   /* 等价于 f(x) */
```

- `(*f)(x)` 先解引用 f, 再调用得到的函数;
- `f(x)` 是允许的简写, 两者效果相同;
- 这就是"把函数当参数": 循环不变, 只换传入的函数.

</div>

</div>


<div style="margin-top:8px;padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;font-size:0.68em;line-height:1.4;text-align:left;">
<b>现场演示:</b> 同一个 <code>integrate</code>，传入 <code>square</code>/<code>cube</code>；预期 <code>0.3333</code>/<code>0.2500</code>。
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-strings/code/integrate-demo.c" style="display:inline-block;margin-left:8px;padding:3px 9px;background:#268bd2;color:#fff;border-radius:6px;font-size:15px;text-decoration:none;">⚡ 打开 integrate-demo.c</a>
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
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-strings/code/task-apply.c" style="display:inline-block;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 task-apply.c (骨架)</a>
</div>

</div>

<div style="flex:1;">

<div style="padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>完成标准:</b>
<div>· apply 内只能通过 <code>f(a[i])</code> 调用，不能直接写 <code>square</code>/<code>negate</code></div>
<div>· 原地修改数组，不复制整个数组</div>
<div>· 同一个 apply 分别传入 square、negate，得到两组结果</div>
</div>

<div style="margin-top:8px;padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;font-size:0.9em;">
写完后对照下一页参考实现，重点看 <code>apply</code> 是否只通过 <code>f(a[i])</code> 调用。
</div>

</div>

</div>

</div>

---


<!-- slide data-notes="" -->

##### apply: 参考实现

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.65em;line-height:1.5;text-align:left;">

<div style="flex:1.2;">

<div class="col-label">apply</div>

```C{.line-numbers}
void apply(int a[], int n, int (*f)(int))
{
  for (int i = 0; i < n; i++)
    a[i] = f(a[i]);
}
```

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-strings/code/apply-impl.c" style="display:inline-block;margin-top:6px;padding:5px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 apply-impl.c</a>

<div style="margin-top:10px;padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;font-size:0.9em;">
<b>main 中:</b> <code>apply(a, 5, square);</code> <code>apply(a, 5, negate);</code>
</div>

</div>

<div style="flex:1;">

- `apply` 不知道具体函数，只通过 `f` 调用
- `f(a[i])` 把“做什么”变成参数
- 同一个 `apply` 换成 `square`/`negate` 就换行为
- 原地修改数组，不复制整个数组
- 传函数名就是传函数地址

<div style="margin-top:8px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>输出:</b> <code>square</code> → <code>1 4 9 16 25</code>；<code>negate</code> → <code>-1 -4 -9 -16 -25</code>
</div>

</div>

</div>

---
<!-- slide data-notes="" -->

##### qsort: 用比较函数排序

---

<div style="font-size:0.68em;line-height:1.45;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>一句话:</b> qsort 不知道元素怎么比，由比较函数告诉它。
</div>

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:12px;">

<div style="flex:1.15;">

<div class="col-label">函数原型</div>

```C
#include <stdlib.h>

void qsort(void *base, size_t nmemb, size_t size,
           int (*compar)(const void *,
                         const void *));
```

<div style="margin-top:8px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #268bd2;border-radius:4px;">
比较函数由调用者提供；qsort 只负责排序过程。
</div>

<div style="margin-top:10px;">
<div class="col-label">调用</div>

```C
int a[] = {3, 1, 2};
qsort(a, 3, sizeof(a[0]), cmp_int);
```


</div>

</div>

<div style="flex:1;">

<div class="col-label">四个参数</div>

<table style="width:100%;border-collapse:collapse;">
<tr><td style="padding:3px 5px;"><code>base</code></td><td style="padding:3px 5px;">数组首元素地址</td></tr>
<tr><td style="padding:3px 5px;"><code>nmemb</code></td><td style="padding:3px 5px;">元素个数</td></tr>
<tr><td style="padding:3px 5px;"><code>size</code></td><td style="padding:3px 5px;">每个元素的字节数</td></tr>
<tr><td style="padding:3px 5px;"><code>compar</code></td><td style="padding:3px 5px;">比较函数指针</td></tr>
</table>

<div style="margin-top:8px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
qsort 内部反复调用 <code>compar(p, q)</code>，用返回值决定谁排在前面。
</div>

</div>

</div>

<div style="margin-top:8px;padding:5px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;font-size:0.66em;line-height:1.4;text-align:left;">
<b>为什么需要 size:</b> qsort 只有 <code>void *base</code>，不知道元素类型；它用 <code>size</code> 算第 i 个元素的地址，并按字节交换。传错大小会破坏内存。
</div>

</div>

---

<!-- slide data-notes="" -->

##### qsort: 比较函数怎么写

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.68em;line-height:1.5;text-align:left;">

<div style="flex:0.9;">

<div class="col-label">返回值约定</div>

<table style="width:100%;border-collapse:collapse;">
<tr><td style="padding:4px 6px;"><code>*p &lt; *q</code></td><td style="padding:4px 6px;color:#dc322f;font-weight:700;">负数</td><td style="padding:4px 6px;">p 排在 q 前</td></tr>
<tr><td style="padding:4px 6px;"><code>*p == *q</code></td><td style="padding:4px 6px;color:#586e75;font-weight:700;">0</td><td style="padding:4px 6px;">两者相等</td></tr>
<tr><td style="padding:4px 6px;"><code>*p &gt; *q</code></td><td style="padding:4px 6px;color:#859900;font-weight:700;">正数</td><td style="padding:4px 6px;">p 排在 q 后</td></tr>
</table>

<div style="margin-top:8px;padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>只关心符号:</b> 返回 <code>-1</code> 或 <code>-42</code> 都可以；返回 <code>1</code> 或 <code>42</code> 也都可以。
</div>

<div style="margin-top:8px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>不要只返回 0/1:</b> qsort 需要知道“小于/等于/大于”三种关系。
</div>

</div>

<div style="flex:1.1;">

<div class="col-label">int 比较函数</div>

```C
int cmp_int(const void *p, const void *q)
{
  int a = *(const int *)p;
  int b = *(const int *)q;
  return (a > b) - (a < b);
}
```

<div style="margin-top:7px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>直白版:</b> <code>if (a &lt; b) return -1; if (a &gt; b) return 1; return 0;</code>
</div>

<div style="margin-top:7px;padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
调用: <code>qsort(a, n, sizeof(a[0]), cmp_int);</code>
</div>

<div style="margin-top:7px;font-size:0.9em;color:#586e75;">下一页: qsort 的简化实现；再下一页: 升序/降序演示。</div>

</div>

</div>

---
<!-- slide data-notes="" -->

##### qsort 内部: 一个简化参考实现

---

<div style="font-size:0.64em;line-height:1.45;text-align:left;">

<div style="padding:5px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
标准没有规定 qsort 内部必须怎么写；下面是教学用的简化版，用来解释 <code>size</code> 和比较函数。传错 <code>size</code> 会破坏内存。<br>
<b>注意:</b> 这里用 Lomuto 划分（基准在末尾）；9-1 的“挖坑法”是另一种合法划分，二者不需要一样。
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:8px;">

<div style="flex:1.25;min-width:0;">

<style>#qsort-impl pre code{font-size:14px!important;line-height:1.2!important;}</style>

<div id="qsort-impl">

```C
void my_qsort(void *base, size_t nmemb, size_t size,
              int (*cmp)(const void *, const void *))
{
  unsigned char *a = base;
  size_t pivot, i, j;

  if (nmemb < 2) return;
  pivot = nmemb - 1;
  i = 0;

  for (j = 0; j < pivot; j++) {
    if (cmp(a + j * size, a + pivot * size) < 0) {
      swap_bytes(a + i * size, a + j * size, size);
      i++;
    }
  }
  swap_bytes(a + i * size, a + pivot * size, size);

  my_qsort(a, i, size, cmp);
  my_qsort(a + (i + 1) * size, nmemb - i - 1, size, cmp);
}
```

</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-strings/code/qsort-impl.c" style="display:inline-block;margin-top:5px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 qsort-impl.c</a>

<div style="margin-top:6px;font-size:0.9em;color:#586e75;">下一页: 用动画走一遍 Lomuto 划分。</div>

</div>

<div style="flex:0.75;min-width:0;">

<div class="col-label">size 用在哪</div>

<div style="padding:6px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>算地址:</b><br>
<code>a + j * size</code><br>
= 第 j 个元素的起始地址
</div>

<div style="margin-top:7px;padding:6px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>交换:</b><br>
<code>swap_bytes(..., size)</code><br>
按 size 个字节搬移整个元素
</div>

<div style="margin-top:7px;padding:6px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>比较:</b><br>
<code>cmp(元素地址, 元素地址)</code><br>
由比较函数决定顺序
</div>

</div>

</div>

</div>

---
<!-- slide data-notes="" -->

##### Lomuto 划分: 一趟怎么走

---

<div style="font-size:0.7em;line-height:1.5;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>规则:</b> 基准取最后一个元素；<code>i</code> 指向“小于基准区域”的下一个位置，<code>j</code> 从左向右扫描。
</div>

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:8px;">

<div style="flex:1.35;min-width:0;">

<div class="" style="margin-top:10px;"><div style="font-size:0.9em;color:#586e75;">初始: pivot = a[5] = 3；i = 0，j 从左扫描</div><div style="display:flex;gap:6px;margin-top:4px;"><div style="width:48px;height:36px;border:1px solid #93a1a1;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#fdf6e3;font-family:Menlo,monospace;font-size:15px;">5</div><div style="width:48px;height:36px;border:1px solid #93a1a1;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#fdf6e3;font-family:Menlo,monospace;font-size:15px;">2</div><div style="width:48px;height:36px;border:1px solid #93a1a1;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#fdf6e3;font-family:Menlo,monospace;font-size:15px;">9</div><div style="width:48px;height:36px;border:1px solid #93a1a1;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#fdf6e3;font-family:Menlo,monospace;font-size:15px;">1</div><div style="width:48px;height:36px;border:1px solid #93a1a1;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#fdf6e3;font-family:Menlo,monospace;font-size:15px;">8</div><div style="width:48px;height:36px;border:1px solid #b58900;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#f5e7c8;font-family:Menlo,monospace;font-size:15px;">3</div></div><div style="font-size:0.85em;color:#586e75;margin-top:2px;">i = 0（小于区边界）　j 从 0 开始</div></div><div class="fragment" style="margin-top:10px;"><div style="font-size:0.9em;color:#586e75;">j = 1: a[1] = 2 &lt; 3 → 交换 a[i]、a[j]；i 前进</div><div style="display:flex;gap:6px;margin-top:4px;"><div style="width:48px;height:36px;border:1px solid #268bd2;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#dceaf5;font-family:Menlo,monospace;font-size:15px;">2</div><div style="width:48px;height:36px;border:1px solid #268bd2;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#dceaf5;font-family:Menlo,monospace;font-size:15px;">5</div><div style="width:48px;height:36px;border:1px solid #93a1a1;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#fdf6e3;font-family:Menlo,monospace;font-size:15px;">9</div><div style="width:48px;height:36px;border:1px solid #93a1a1;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#fdf6e3;font-family:Menlo,monospace;font-size:15px;">1</div><div style="width:48px;height:36px;border:1px solid #93a1a1;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#fdf6e3;font-family:Menlo,monospace;font-size:15px;">8</div><div style="width:48px;height:36px;border:1px solid #b58900;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#f5e7c8;font-family:Menlo,monospace;font-size:15px;">3</div></div><div style="font-size:0.85em;color:#586e75;margin-top:2px;">i = 1　j = 1</div></div><div class="fragment" style="margin-top:10px;"><div style="font-size:0.9em;color:#586e75;">j = 3: a[3] = 1 &lt; 3 → 交换 a[i]、a[j]；i 前进</div><div style="display:flex;gap:6px;margin-top:4px;"><div style="width:48px;height:36px;border:1px solid #93a1a1;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#fdf6e3;font-family:Menlo,monospace;font-size:15px;">2</div><div style="width:48px;height:36px;border:1px solid #268bd2;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#dceaf5;font-family:Menlo,monospace;font-size:15px;">1</div><div style="width:48px;height:36px;border:1px solid #93a1a1;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#fdf6e3;font-family:Menlo,monospace;font-size:15px;">9</div><div style="width:48px;height:36px;border:1px solid #268bd2;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#dceaf5;font-family:Menlo,monospace;font-size:15px;">5</div><div style="width:48px;height:36px;border:1px solid #93a1a1;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#fdf6e3;font-family:Menlo,monospace;font-size:15px;">8</div><div style="width:48px;height:36px;border:1px solid #b58900;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#f5e7c8;font-family:Menlo,monospace;font-size:15px;">3</div></div><div style="font-size:0.85em;color:#586e75;margin-top:2px;">i = 2　j = 3</div></div><div class="fragment" style="margin-top:10px;"><div style="font-size:0.9em;color:#586e75;">扫描结束: 把 pivot 换到 i = 2，返回 2</div><div style="display:flex;gap:6px;margin-top:4px;"><div style="width:48px;height:36px;border:1px solid #93a1a1;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#fdf6e3;font-family:Menlo,monospace;font-size:15px;">2</div><div style="width:48px;height:36px;border:1px solid #93a1a1;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#fdf6e3;font-family:Menlo,monospace;font-size:15px;">1</div><div style="width:48px;height:36px;border:1px solid #b58900;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#f5e7c8;font-family:Menlo,monospace;font-size:15px;">3</div><div style="width:48px;height:36px;border:1px solid #93a1a1;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#fdf6e3;font-family:Menlo,monospace;font-size:15px;">5</div><div style="width:48px;height:36px;border:1px solid #93a1a1;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#fdf6e3;font-family:Menlo,monospace;font-size:15px;">8</div><div style="width:48px;height:36px;border:1px solid #93a1a1;border-radius:4px;display:flex;align-items:center;justify-content:center;background:#fdf6e3;font-family:Menlo,monospace;font-size:15px;">9</div></div><div style="font-size:0.85em;color:#586e75;margin-top:2px;">左段 &lt; 3　|　右段 &gt; 3</div></div>

</div>

<div style="flex:0.65;min-width:0;">

<div class="col-label">和代码对应</div>

```C
pivot = a[high];
i = low;

for (j = low; j < high; j++)
  if (a[j] < pivot) {
    swap(a[i], a[j]);
    i++;
  }

swap(a[i], a[high]);
return i;
```

<div style="margin-top:8px;font-size:0.9em;color:#586e75;">按空格 / → 逐行显示。</div>

<div style="margin-top:10px;padding:7px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;font-size:0.78em;line-height:1.3;">
<b>循环不变量:</b><br>
<code>[low, i)</code> 都已确认 <code>&lt; pivot</code><br>
<code>[i, j)</code> 都 <code>&ge; pivot</code><br>
<code>[j, high)</code> 还没扫描<br>
<code>a[high]</code> 是 pivot
</div>

</div>

</div>

---
<!-- slide data-notes="" -->

##### qsort 演示: 同一组数据，升序与降序

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.7em;line-height:1.5;text-align:left;">

<div style="flex:1.1;">

<div class="col-label">main</div>

```C
int a[] = {5, 2, 9, 1, 8, 3};
int n = sizeof(a) / sizeof(a[0]);

qsort(a, n, sizeof(a[0]), cmp_asc);
print_array(a, n);

qsort(a, n, sizeof(a[0]), cmp_desc);
print_array(a, n);
```

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-strings/code/qsort-demo.c" style="display:inline-block;margin-top:6px;padding:4px 11px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 qsort-demo.c</a>

</div>

<div style="flex:0.9;">

<div class="col-label">运行结果</div>

```text
原数组: 5 2 9 1 8 3
升序:   1 2 3 5 8 9
降序:   9 8 5 3 2 1
```

<div style="margin-top:8px;padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;font-size:0.9em;">
同一个 <code>qsort</code>；只换第四个参数 <code>cmp_asc</code> / <code>cmp_desc</code>。
</div>

</div>

</div>

---
<!-- slide data-notes="" -->

##### qsort 排序字符串数组: 先看内存

---

<div style="font-size:0.72em;line-height:1.5;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>关键:</b> 数组元素是 <code>char *</code>，存的是字符串首字符的地址；qsort 交换的是这些指针，字符串本身不动。
</div>

<div style="display:flex;align-items:flex-start;gap:28px;margin-top:16px;">

<div style="flex:1;">

<div class="col-label">数组里存什么</div>

```C
char *names[] = {"pear", "apple", "orange", "banana"};
```

<div style="margin-top:10px;padding:7px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;line-height:1.9;">
<code>names[0]</code> → <code>"pear"</code><br>
<code>names[1]</code> → <code>"apple"</code><br>
<code>names[2]</code> → <code>"orange"</code><br>
<code>names[3]</code> → <code>"banana"</code>
</div>

</div>

<div style="flex:1;">

<div class="col-label">qsort 看到什么</div>

<div style="padding:7px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
qsort 接收 <code>&amp;names[0]</code>，元素类型是 <code>char *</code>。<br><br>
qsort 交换的是 <code>names[0]</code>、<code>names[1]</code> 这些指针；<br>
字符串本身不动。
</div>

<div style="margin-top:8px;padding:7px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
所以比较函数拿到的是“指向 <code>char *</code> 的指针”，类型是 <code>char **</code>。
</div>

</div>

</div>

</div>

---
<!-- slide data-notes="" -->

##### qsort 排序字符串数组: 比较函数逐步写

---

<div style="font-size:0.7em;line-height:1.5;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
qsort 传给比较函数的是“元素的地址”，不是字符串本身。先把它还原成 <code>char *</code>。
</div>

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:12px;">

<div style="flex:1.15;min-width:0;">

<div class="col-label">比较函数</div>

```C
int cmp_str(const void *p, const void *q)
{
  const char **pp = (const char **)p;
  const char **qq = (const char **)q;
  return strcmp(*pp, *qq);
}

char *names[] = {"pear", "apple", "orange", "banana"};
```

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-strings/code/qsort-strings-demo.c" style="display:inline-block;margin-top:6px;padding:4px 11px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 qsort-strings-demo.c</a>

</div>

<div style="flex:0.85;min-width:0;">

<div class="col-label">一步一步</div>

<div style="padding:7px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
1. <code>p</code> 是 <code>&amp;names[i]</code>，指向一个 <code>char *</code> 元素<br>
2. <code>pp = (const char **)p</code>：把它看成“指向 <code>char *</code> 的指针”<br>
3. <code>*pp</code> 才是 <code>char *</code>，即字符串首地址<br>
4. <code>strcmp(*pp, *qq)</code> 比较两个字符串
</div>

</div>

</div>

<div style="margin-top:8px;padding:5px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;font-size:0.92em;">
<b>names:</b> <code>char *[]</code>，传参后退化为 <code>char **</code>。<br>
调用: <code>qsort(names, 4, sizeof(names[0]), cmp_str);</code> → <code>apple banana orange pear</code>
</div>

</div>

---
<!-- slide data-notes="" -->

##### 接下来：演示与练习

---

- 命令行参数: `argc` 与 `argv`
- 函数指针数组: 用编号选择函数
- 字符串数组排序: qsort + `strcmp`
- 三角函数表: 函数指针作参数
- 复杂指针声明的阅读练习



---


<!-- slide data-notes="" -->

##### 命令行参数: argc 与 argv（演示）

---

<div style="font-size:0.7em;line-height:1.5;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>运行:</b> <code>./demo names.dat dates.dat</code><br>
<code>argc = 3</code>：程序名 + 2 个用户参数。
</div>

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:12px;">

<div style="flex:1;">

<div class="col-label">main 的参数</div>

```C
int main(int argc, char *argv[])
{
  /* argc: 参数个数; argv: 参数字符串数组 */
}
```

<div style="margin-top:8px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #268bd2;border-radius:4px;">
<code>argv</code> 是字符指针数组，元素类型是 <code>char *</code>。
</div>

</div>

<div style="flex:1;">

<div class="col-label">以 ./demo names.dat dates.dat 为例</div>

<table style="width:100%;border-collapse:collapse;">
<tr><td style="padding:3px 5px;"><code>argc</code></td><td style="padding:3px 5px;"><code>3</code>（含程序名）</td></tr>
<tr><td style="padding:3px 5px;"><code>argv[0]</code></td><td style="padding:3px 5px;"><code>"./demo"</code></td></tr>
<tr><td style="padding:3px 5px;"><code>argv[1]</code></td><td style="padding:3px 5px;"><code>"names.dat"</code></td></tr>
<tr><td style="padding:3px 5px;"><code>argv[2]</code></td><td style="padding:3px 5px;"><code>"dates.dat"</code></td></tr>
</table>

</div>

</div>

</div>

---


<div style="margin-top:10px;padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;font-size:0.72em;line-height:1.45;text-align:left;">
<b>现场演示:</b> 在终端运行 <code>./argv-demo names.dat dates.dat</code>，观察 <code>argc</code> 和各个 <code>argv[i]</code>。
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-strings/code/argv-demo.c" style="display:inline-block;margin-left:8px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 argv-demo.c</a>
</div>

<!-- slide data-notes="" -->

##### 函数指针数组: 用编号选择函数（演示）

---

<div style="display:grid;grid-template-columns:1fr 1fr;gap:24px;align-items:start;">

<div style="font-size:0.84em;">

函数指针可以像数据指针一样==保存到变量、组成数组、作为参数和返回值==.

```C
void (*pf)(int);   /* 指向 "参数 int、返回 void" 的函数 */
pf = square;       /* 让 pf 指向 square */
pf(3);             /* 调用 square(3), 等价于 (*pf)(3) */
```

- `pf` 是一个变量, 保存函数的地址;
- `pf(3)` 与 `(*pf)(3)` 等价.

</div>

<div style="font-size:0.84em;">

函数指针数组可以按编号选择要调用的函数:

```C
void (*ops[3])(int) = {square, negate, twice};
ops[0](3);   /* square(3) */
ops[1](3);   /* negate(3) */
ops[2](3);   /* twice(3) */
```

把"做什么"变成数据, 常用于命令表和回调.

</div>

</div>


<div style="margin-top:10px;padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;font-size:0.72em;line-height:1.45;text-align:left;">
<b>现场演示:</b> 用编号依次调用 <code>ops[0]</code>、<code>ops[1]</code>、<code>ops[2]</code>。
<span style="color:#586e75;">输出: <code>9</code>、<code>-3</code>、<code>6</code>。</span>
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-strings/code/function-pointer-array-demo.c" style="display:inline-block;margin-left:8px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 function-pointer-array-demo.c</a>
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

<div style="text-align:left;margin-top:8px;"><a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-strings/code/skeleton.c" style="display:inline-block;width:fit-content;max-width:640px;padding:4px 12px;background:#268bd2;color:#fff;border-radius:6px;font-size:15px;text-decoration:none;">⚡ 打开 skeleton.c (框架)</a></div>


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


