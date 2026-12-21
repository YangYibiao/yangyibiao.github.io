---
presentation:
  width: 1280
  height: 720
  margin: 0
  center: false
  transition: "convex"
  enableSpeakerNotes: true
  slideNumber: "c/t"
  navigationMode: "linear"
---

@import "../../css/font-awesome-4.7.0/css/font-awesome.css"
@import "../../css/theme/solarized.css"
@import "../../css/logo.css"
@import "../../css/font.css"
@import "../../css/color.css"
@import "../../css/margin.css"
@import "../../css/table.css"
@import "../../css/main.css"
@import "../../plugin/zoom/zoom.js"
@import "../../plugin/customcontrols/plugin.js"
@import "../../plugin/customcontrols/style.css"
@import "../../plugin/chalkboard/plugin.js"
@import "../../plugin/chalkboard/style.css"
@import "../../plugin/menu/menu.js"
@import "../../js/anychart/anychart-core.min.js"
@import "../../js/anychart/anychart-venn.min.js"
@import "../../js/anychart/pastel.min.js"
@import "../../js/anychart/venn-ml.js"



<!-- slide data-notes="" -->

<div class="bottom20"></div>

# 智能程序设计（C语言）

<hr class="width50 center">

## 总复习

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)



<!-- slide data-notes="" -->

##### 提纲

---

- 全学期知识地图

- 考试题型介绍

- 重点与易错点串讲

- 重点考点清单（按知识模块）

- 考试形式与评分

- 模拟练习

- 学期回顾与结语

---


<!-- slide data-notes="" -->


##### 全学期知识地图

---

还记得开学时的「程序需要什么」吗? 一学期下来, 它们都补齐了:

<style>.cplmap table{font-size:0.74em!important;line-height:1.2!important;} .cplmap th,.cplmap td{padding:1px 6px!important;}</style>
<div class="fullborder cplmap">

| 需求 | 元素 | 什么时候学的 |
| :-- | :-- | :-- |
| 记住数据 | 变量、类型 | 第 1-2 周 |
| 计算与 I/O | 格式化 I/O、表达式、运算符 | 第 2 周 |
| 批量与分支 | 类型转换、for、一维数组、if/switch | 第 3 周 |
| 重复处理 | while/do、嵌套循环 | 第 4 周 |
| 批量处理 | 二维数组、排序与查找、循环习题、数组应用 | 第 5 周 |
| 复用与分解 | 函数 | 第 6 周 |
| 递归与打包 | 递归、结构体基础 | 第 7 周 |
| 内存与地址 | 指针、指针与数组 | 第 8 周 |
| 字符串与动态内存 | 动态内存、字符串处理 | 第 9 周 |
| 指针进阶 | 指针数组、函数指针 | 第 10 周 |
| 复杂数据组织 | 结构体进阶、链表 | 第 11-12 周 |
| 长期保存 | 文件操作、多文件组织 | 第 13-14 周 |
| 综合应用 | 总复习与答疑 | 第 15 周 |

---


<!-- slide data-notes="" -->##### 考试题型介绍

---

<div style="font-size:0.72em;line-height:1.45;text-align:left;">

| 题型 | 常见形式 | 主要考察 | 答题要点 |
| :-- | :-- | :-- | :-- |
| 程序阅读 / 结果填空 | 给出完整程序，填写运行输出结果 | 程序阅读与执行过程跟踪 | 先理解程序功能，再列表跟踪变量、循环、递归与指针变化；注意边界和副作用 |
| 程序填空 | 给出功能说明和不完整程序，补全空缺代码 | 函数接口理解与代码补全 | 先看函数原型、参数、返回值和调用方式；注意数组下标、指针与链表边界 |
| 程序改错 | 给出含若干错误的程序，定位并改正 | 调试、排错与逻辑修正 | 先理解程序目标，再检查下标映射、循环边界、逻辑连接、参数匹配和指针更新 |
| 程序设计 | 按功能要求独立编写函数或完整程序并调试 | 独立编码、调试与综合应用 | 先搭 main 与输入/输出框架，再实现核心函数；注意输入校验、边界情况和输出格式 |

<div style="margin-top:8px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>一句总括：</b>四种题型分别对应“==能读、能补、能改、能写==”；复习时不要只背语法，要能手推程序、手写代码、手查边界.
</div>

</div>

---<!-- slide data-notes="" -->

##### 易错点串讲 (1): 类型与运算

---

<div style="display:flex;align-items:flex-start;gap:20px;font-size:0.82em;line-height:1.55;text-align:left;">

<div style="flex:1.15;min-width:0;">

- ==整数除法==: `7 / 2` = ==3==；`7.0 / 2` 才是 3.5

- ==溢出不报错==: 有符号整数溢出是==未定义行为==；`unsigned` 溢出才"绕回"

- ==类型转换==: `double` 赋给 `int` 会截断 (3.9 → 3)

- ==自增优先级==: `*p++` 是 `*(p++)`；`++i + j++` 这种表达式==不要写==

- ==浮点比较==: 浮点数不要直接用 `==` 比较，用 `fabs(a - b) < 1e-9`

</div>

<div style="flex:0.85;min-width:0;">

<div style="font-weight:700;margin-bottom:4px;">小例子</div>

```C
int a = 7 / 2;              /* a == 3 */
double b = 7 / 2;           /* b == 3.0 */
double c = 7.0 / 2;         /* c == 3.5 */
printf("%d %.1f %.1f\n", a, b, c);

int x = 3.9;                /* x == 3, 截断 */
double d = (double)7 / 2;   /* d == 3.5 */

double v = 0.1 + 0.2;
if (fabs(v - 0.3) < 1e-9)
    /* 认为 v 约等于 0.3 */
```

</div>

</div>

---

<!-- slide data-notes="" -->

##### 易错点串讲 (2): 控制与函数

---

<style>#err6 pre code{font-size:16px!important;line-height:1.2!important;}</style>
<div id="err6" style="display:flex;align-items:flex-start;gap:20px;font-size:0.78em;line-height:1.5;text-align:left;">

<div style="flex:1.05;min-width:0;">

- `if (a = 1)` 是==赋值==不是比较——要写 `==`

- `switch` 漏写 `break` 会"穿透"到下一个 case

- 循环三要素: ==初值、条件、更新==——少一个就是死循环或不循环

- 数组下标从 ==0== 开始，合法范围 `0 ~ n-1`，`a[n]` 已越界

- 函数==值传递==: 想改实参必须传==指针== (`swap(int *, int *)`)

- 递归两要素: ==基准情形== + 每次调用规模变小

</div>

<div style="flex:0.95;min-width:0;">

<div style="font-weight:700;margin-bottom:4px;">小例子</div>

```C
int a = 0;
if (a = 1) { /* 赋值，条件恒真 */ }

switch (x) {
case 1: printf("1");
case 2: printf("2");   /* 漏 break 会穿透 */
}

for (i = 0; i < n; i++)   /* 初值; 条件; 更新 */
    sum += a[i];

void swap(int *x, int *y) {
    int t = *x; *x = *y; *y = t;
}
/* 调用: swap(&a, &b) */

int fact(int n) {
    if (n <= 1) return 1;   /* 基准情形 */
    return n * fact(n - 1); /* 规模变小 */
}
```

</div>

</div>

---

<!-- slide data-notes="" -->

##### 易错点串讲 (3): 指针与内存

---

<div style="display:flex;align-items:flex-start;gap:20px;font-size:0.74em;line-height:1.44;text-align:left;">

<div style="flex:1.1;min-width:0;">

- 指针 = ==地址==; `&a` 取地址，`*(&a)` 回到 `a`

- `a[i]` ==等价于== `*(a + i)`; 例如 `a[1]` 就是 `*(a + 1)`

- 指针算术按==元素==走: `p + 1` 前进 `sizeof(*p)` 字节

- 野指针: `int *p; *p = 1;` ==错误==; `free(p)` 之后要把 `p = NULL`

- `malloc` 必须配 `free`: `p = malloc(...); ... free(p);`

- 字符串: `strcpy` 不查长度; `char s[5]` 放不下 `"hello"`; 用 `strcmp`

</div>

<div style="flex:0.95;min-width:0;">

<div style="font-weight:700;margin-bottom:4px;">小例子</div>

```C
int a[3] = {10, 20, 30};
int *p = a;                 /* p 指向 a[0] */
printf("%d\n", *(p + 1));  /* 20, 即 a[1] */
printf("%d\n", a[2]);      /* 30, 即 *(a + 2) */

int *q = malloc(3 * sizeof *q);
if (q != NULL) {
    q[0] = 1;
    free(q);
    q = NULL;               /* 避免野指针 */
}
```

</div>

</div>

<svg viewBox="0 0 400 140" width="720" height="252" style="max-width:100%;height:auto;display:block;margin:0 auto -8px;flex-shrink:0;" role="img" aria-label="程序内存布局">
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="84" y="20" font-size="9" fill="#93a1a1" text-anchor="end">高地址</text>
    <text x="84" y="126" font-size="9" fill="#93a1a1" text-anchor="end">低地址</text>

    <rect x="90" y="10" width="160" height="120" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <rect x="90" y="10" width="160" height="30" fill="#dceaf5" stroke="#268bd2" stroke-width="1.2"/>
    <text x="100" y="24" font-size="10" font-weight="700" fill="#073642">栈</text>
    <text x="100" y="35" font-size="8.5" fill="#586e75">局部变量 · 返回地址</text>
    <text x="238" y="30" font-size="14" fill="#dc322f" text-anchor="middle">↓</text>

    <rect x="90" y="40" width="160" height="30" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.2"/>
    <text x="100" y="54" font-size="10" font-weight="700" fill="#073642">堆</text>
    <text x="100" y="65" font-size="8.5" fill="#586e75">malloc / free</text>
    <text x="238" y="60" font-size="14" fill="#859900" text-anchor="middle">↑</text>

    <rect x="90" y="70" width="160" height="30" fill="#eee8d5" stroke="#93a1a1" stroke-width="1.2"/>
    <text x="100" y="84" font-size="10" font-weight="700" fill="#073642">静态区</text>
    <text x="100" y="95" font-size="8" fill="#586e75">全局变量 · 字符串字面量</text>

    <rect x="90" y="100" width="160" height="30" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.2"/>
    <text x="100" y="114" font-size="10" font-weight="700" fill="#073642">代码区</text>
    <text x="100" y="125" font-size="8.5" fill="#586e75">函数机器指令</text>

    <text x="262" y="36" font-size="11" font-weight="700" fill="#268bd2">指针 = 地址</text>
    <text x="262" y="54" font-size="8.8" fill="#586e75">p 里存的是字节编号</text>
    <text x="262" y="76" font-size="9" font-weight="700" fill="#dc322f">野指针 / 越界</text>
    <text x="262" y="90" font-size="9" fill="#dc322f">会踩到别的区</text>
    <text x="262" y="114" font-size="8.8" fill="#586e75">malloc 在堆</text>
    <text x="262" y="128" font-size="8.8" fill="#586e75">局部变量在栈</text>
  </g>
</svg>

---

<!-- slide data-notes="" -->

##### 易错点串讲 (4): 文件与结构体

---

<div style="display:flex;align-items:flex-start;gap:20px;font-size:0.78em;line-height:1.5;text-align:left;">

<div style="flex:1.1;min-width:0;">

- 结构体可以==整体赋值== (`p1 = p2`)，但不能直接用 `==` 比较

- ==`typedef struct node { ... } Node;`== 同时声明结构标记和类型别名；`Node` 可直接作类型名，内部自引用仍写 `struct node *next`

- 结构体指针用 ==`->`== 访问成员: `p->x` 等价于 `(*p).x`

- 文件: `fopen` 后必须检查返回值是否为 `NULL`；用完 `fclose`

- `fgetc` 返回 `int`，和 `EOF` 比较；`fgets` 返回 `char *`，和 `NULL` 比较

- 多文件: 原型和类型定义放 ==.h==，实现放 ==.c==，头文件加保护宏

</div>

<div style="flex:0.9;min-width:0;">

<div style="font-weight:700;margin-bottom:4px;">小例子</div>

```C
typedef struct Player {
    char name[20];
    int age;
} Player;
Player a = {"C罗", 39}, b;
b = a;          /* 整体赋值可以 */
/* a == b      错误: 需逐成员比较 */

Player *p = &a;
p->age = 40;    /* 等价 (*p).age */

FILE *fp = fopen("data.txt", "r");
if (fp == NULL) { /* 打开失败处理 */ }
else { /* 读写 */ fclose(fp); }
```

</div>

</div>

---

<!-- slide data-notes="" -->##### 易错点串讲 (5): 链表与递归

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.8em;line-height:1.55;">

<div style="flex:1;">

==链表高频操作== (考试高频)

- 结点: `struct node { int value; struct node *next; };`

- ==头插==: `new_node->next = first; first = new_node;` (空链表也成立)

- ==按序插入==: 先找插入位置; 先连新结点, 再改前驱的 `next` (注意表头/表尾)

- ==删除==: 先找 `cur`/`prev`; `cur == NULL` 表示没找到, ==必须先返回==

- ==释放==: `free(cur)` 之后==不能再解引用== cur

```C
if (cur == NULL) return list;      /* 没找到 */
if (prev == NULL) list = cur->next; /* 删头 */
else prev->next = cur->next;
free(cur);
```

</div>

<div style="flex:1;">

==递归三问== (写之前先回答)

1. ==基准情形==是什么? (n == 0 / 一位数 / 区间为空)

2. 每次递归==规模在变小==吗? (n-1 / 砍一半)

3. 相信子问题的结果, 本层要==做什么==?

- 典型失分: 忘了基准情形 (栈溢出)、规模没变小 (死循环)、先打印再递归 (逆序)

- 手写练习: 阶乘、斐波那契、二分查找、汉诺塔

```C
int fact(int n) {
    if (n <= 1) return 1;   /* 基准情形 */
    return n * fact(n - 1); /* 规模变小 */
}
```

</div>

</div>

<!-- slide data-notes="" -->

##### 核心考点清单 (1): 语法、控制流与函数

---

<div style="font-size:0.86em;line-height:1.55;text-align:left;">

- ==数据类型与运算==: 整数/浮点/字符、类型转换与截断、整数除法、溢出、自增自减、运算符优先级
- ==表达式与条件==: 关系/逻辑运算、<code>&&</code>/<code>||</code> 短路求值、<code>if/else</code>、<code>switch</code> 与 <code>break</code>
- ==循环==: <code>for</code>/<code>while</code>/<code>do-while</code>、嵌套循环、循环边界、<code>break</code>/<code>continue</code>、循环次数跟踪
- ==程序阅读==: 会列表跟踪变量变化、循环执行过程和函数调用过程，按步骤推出输出
- ==函数==: 声明与定义、值传递、数组作参数、返回值、函数调用栈
- ==递归==: 基准情形、递归规模缩小、递推关系、递归调用过程与返回结果
- ==输入输出==: <code>scanf</code>/<code>printf</code> 格式符、宽度与精度、换行与提示文字、严格匹配输出格式
- ==调试基本功==: 读编译错误、加打印观察变量、用小样例推演、定位死循环与越界

</div>

---
<!-- slide data-notes="" -->

##### 核心考点清单 (2): 数据组织、指针与文件

---

<div style="font-size:0.84em;line-height:1.5;text-align:left;">

- ==数组==: 一维/二维数组声明、初始化、下标范围、标记数组计数、矩阵按行/按列遍历
- ==字符串==: 字符数组与 <code>'\0'</code>、<code>strlen/strcpy/strcmp</code>（<code>string.h</code>）、<code>ctype.h</code> 字符判断、二维字符数组、切分/分段/统计
- ==结构体==: 定义、<code>typedef</code> 别名（结构标记与类型名）、初始化、成员访问、<code>-></code>、结构体数组、按字段比较/排序、链表结点结构
- ==指针==: 地址与解引用、指针作参数、<code>malloc/free</code>、动态内存生命周期、释放后不再访问
- ==链表==: 创建结点、遍历、头插/尾插/按序插入、删除、释放；重点检查空表、表头、表尾和 <code>next</code> 更新顺序
- ==文件==: <code>fopen/fclose</code>、打开失败检查、<code>fprintf/fscanf/fgets</code>；<code>printf</code> 输出屏幕，<code>fprintf(fp, ...)</code> 写文件
- ==综合编程==: 输入校验、空输入/边界值/非法输入、循环累加与数值近似、素数等基本整数算法、函数拆分与返回值
- ==答题检查==: 输出格式、换行、提示文字、学号姓名等要求；用样例和边界用例自测

</div>

---
<!-- slide data-notes="" -->


##### 考试形式与评分

---

==总评构成==: 平时 20% (在线 OJ) + 期末项目 20% + 闭卷机试 60%

==闭卷机试== (60%)

- 形式: 闭卷、限时，按试卷要求完成程序阅读、填空、改错与设计

- 考核内容: 语法基础 + 程序阅读与调试 + 算法设计 + 综合应用

- 评分维度: ==程序正确性==、==边界与异常处理==、==输出格式==、==代码规范==

<div style="font-size:0.82em;line-height:1.38;">

<span class="blue">:fa-lightbulb-o:</span> 备考建议:

- 每周 OJ 错题过一遍；手写经典小程序（排序、查找、字符串处理、链表插入删除）

- 读程序 / 填空 / 改错：先看函数功能与接口，再跟踪变量、循环、递归、边界与指针

- 程序设计：先写 main 与输入输出框架，再补核心函数，最后用样例和边界数据自测

- 牢记前面的==易错点串讲==与==核心考点清单==

</div>

---


<!-- slide data-notes="" -->


##### 模拟练习

---

==课堂限时练习== (20 分钟, 必做第 1 题, 选做第 2 或第 3 题):

1. 输入一行字符串 (≤100 字符, 可含空格), 统计其中大写字母、小写字母、数字、其他字符的个数

2. 输入 n 个整数存入数组, 用指针实现: 输出最大值及其下标（有多个最大值时取第一次出现的下标）。样例: 输入 `5`，再输入 `3 9 1 9 2` → `max=9 index=1`

3. 定义结构体 `struct Student { char name[20]; int score; };`。输入 5 个学生, 按成绩从高到低排序输出 (并列时保持输入顺序)

提示: 每题先想==输入 → 处理 → 输出==, 再想需要哪些==循环/判断/数组==

<div style="margin-top:10px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;font-size:0.82em;">
<b>写完检查:</b> 样例是否正确？空输入、单个元素、全相同、最大值在边界时是否仍正确？输出格式和换行是否一致？
</div>

---


<!-- slide data-notes="" -->

##### 一学期的旅程

---

从第一个 Hello World 到这学期的总复习：

<style>.journey table{font-size:0.62em!important;line-height:1.14!important;margin:4px auto!important;} .journey th,.journey td{padding:0 5px!important;}</style>
<div class="fullborder journey">

| 周次 | 主题 | 关键词 |
| :--: | :-- | :-- |
| 第1周 | 入门、变量与输入输出 | 让程序跑起来 |
| 第2周 | 类型、格式化 I/O 与运算符 | 数据进得来、算得对 |
| 第3周 | for、一维数组与选择结构 | 批量数据与分支判断 |
| 第4周 | 循环结构 | 程序会“重复” |
| 第5周 | 二维数组、排序查找与数组应用 | 处理批量数据 |
| 第6周 | 函数 | 会分解、会复用 |
| 第7周 | 递归与结构体基础 | 调用栈与数据打包 |
| 第8周 | 指针与数组 | 触及内存 |
| 第9周 | 动态内存与字符串 | 运行时内存与文本处理 |
| 第10周 | 指针数组与函数指针 | 更灵活的数据与函数 |
| 第11周 | 结构体进阶：枚举、联合与布局 | 组织复杂数据 |
| 第12周 | 链表 | 结点与链接 |
| 第13周 | 文件操作 | 数据能保存 |
| 第14周 | 多文件组织 | 代码能分工、能构建 |
| 第15周 | 总复习与答疑 | 回顾与巩固 |

</div>

<span class="blue">:fa-lightbulb-o:</span> 这门课学的不是“背语法”，而是==用计算思维解决问题==的能力.

---

<!-- slide data-notes="" -->


##### 课程结语

---

==做中学==

- 每一个知识点都走过: 为什么需要 → 是什么 → 怎么用

- OJ 上的每一道题、项目里的每一行代码, 都是你自己的积累

==接着走==

- 想深入 C: 读 K.N. King《C语言程序设计：现代方法》, 或做更复杂的系统编程

- 想转向应用: Python / C++ / Rust——你在 C 里学的内存、指针、数据结构, 全都用得上

- 想继续 AI: 你会发现框架的每一层都还能看到这几周写过的影子

- 想了解新语言: Rattle（Rust 风格，强调函数契约与验证的研究型语言）——把 C 里的内存、边界与正确性问题推进到语言和编译器层面

<span class="blue">:fa-lightbulb-o:</span> 感谢一学期的陪伴, 祝大家在后面的学习和项目里一切顺利!

---


<!-- slide data-notes="" -->

#####

---

<div class="bottom20"></div>

# 考试周见!

<hr class="width50 center">

## 项目答辩 + 闭卷机试

---


