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

<div style="font-size:0.86em;line-height:1.45;">

- 全学期知识地图
- 考试题型介绍
- 重点与易错点串讲
- 图解回顾：指针与链表
- 手写重点：链表与二维字符数组
- 字符串处理函数复习
- 重点考点清单（按知识模块）
- 补充知识点速览（多文件、排序查找等）
- 考试形式与评分
- 模拟练习
- 专项训练题单（9 题）
- 学期回顾与结语

</div>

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


<!-- slide data-notes="" -->

##### 考试题型介绍

---

<div style="display:grid;grid-template-columns:1fr 1fr;gap:8px 14px;font-size:0.68em;line-height:1.38;text-align:left;max-width:1180px;margin:0 auto;">

<div style="padding:7px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<div style="font-weight:700;color:#268bd2;font-size:1.05em;margin-bottom:2px;">① 程序阅读 / 结果填空</div>
<div><b>形式:</b> 给出完整程序，填写运行输出结果</div>
<div><b>考察:</b> 程序阅读与执行过程跟踪</div>
<div><b>要点:</b> 先理解程序功能，再列表跟踪变量、循环、递归与指针变化；注意边界和副作用</div>
</div>

<div style="padding:7px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<div style="font-weight:700;color:#b58900;font-size:1.05em;margin-bottom:2px;">② 程序填空</div>
<div><b>形式:</b> 给出功能说明和不完整程序，补全空缺代码</div>
<div><b>考察:</b> 函数接口理解与代码补全</div>
<div><b>要点:</b> 先看函数原型、参数、返回值和调用方式；注意数组下标、指针和链表边界</div>
</div>

<div style="padding:7px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:6px;">
<div style="font-weight:700;color:#859900;font-size:1.05em;margin-bottom:2px;">③ 程序改错</div>
<div><b>形式:</b> 给出含若干错误的程序，定位并改正</div>
<div><b>考察:</b> 调试、排错与逻辑修正</div>
<div><b>要点:</b> 先理解程序目标，再检查下标映射、循环边界、逻辑连接、参数匹配和指针更新</div>
</div>

<div style="padding:7px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:6px;">
<div style="font-weight:700;color:#dc322f;font-size:1.05em;margin-bottom:2px;">④ 程序设计</div>
<div><b>形式:</b> 按功能要求独立编写函数或完整程序并调试</div>
<div><b>考察:</b> 独立编码、调试与综合应用</div>
<div><b>要点:</b> 先搭 main 与输入/输出框架，再补核心函数；注意输入校验、边界情况和输出格式</div>
</div>

</div>

<div style="margin:7px auto 0;max-width:1180px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;font-size:0.70em;line-height:1.36;text-align:left;">
<b>一句总括:</b> 四种题型分别对应“<span style="color:#268bd2;font-weight:700;">能读、能补、能改、能写</span>”；复习时不要只背语法，要能手推程序、手写代码、手查边界.
</div>

---
<!-- slide data-notes="" -->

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

<div style="display:flex;align-items:flex-start;gap:20px;font-size:0.72em;line-height:1.42;text-align:left;">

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

<svg viewBox="0 0 400 140" width="700" height="238" style="max-width:100%;height:auto;display:block;margin:0 auto -8px;flex-shrink:0;" role="img" aria-label="程序内存布局">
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

<!-- slide data-notes="" -->##### 图解回顾 (1): 指针存的是地址

---

<div style="display:flex;align-items:flex-start;gap:20px;font-size:0.78em;line-height:1.5;text-align:left;max-width:1200px;margin:0 auto;">

<div style="flex:0.95;min-width:0;">

<code>int i = 42; int *p = &amp;i;</code>

<svg viewBox="0 0 460 300" style="max-width:100%;height:auto;display:block;margin:0 auto;" role="img" aria-label="i 与 p 在内存中的关系">
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="230" y="18" font-size="14" fill="#073642" text-anchor="middle">p 和 i 都在内存里</text>

    <!-- 门牌: 小圆角地址牌贴住变量框左侧 (右端压在框下, 只露出左段) -->
    <rect x="42" y="81" width="66" height="22" rx="4" fill="#e3eef7" stroke="#268bd2" stroke-width="1.1"/>
    <text x="72" y="96" font-size="12" fill="#268bd2" text-anchor="middle" font-family="Menlo, monospace">0x1000</text>
    <rect x="100" y="60" width="190" height="64" rx="6" fill="#fdf6e3" stroke="#b58900" stroke-width="2"/>
    <text x="112" y="82" font-size="16" fill="#b58900">int i</text>
    <text x="195" y="104" font-size="19" fill="#073642" text-anchor="middle">42</text>

    <rect x="42" y="231" width="66" height="22" rx="4" fill="#e3eef7" stroke="#268bd2" stroke-width="1.1"/>
    <text x="72" y="246" font-size="12" fill="#268bd2" text-anchor="middle" font-family="Menlo, monospace">0x2000</text>
    <rect x="100" y="210" width="190" height="64" rx="6" fill="#fdf6e3" stroke="#268bd2" stroke-width="2"/>
    <text x="112" y="232" font-size="16" fill="#268bd2">int *p</text>
    <text x="195" y="254" font-size="16.5" fill="#268bd2" text-anchor="middle">0x1000</text>

    <defs>
      <marker id="ptr-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="6" markerHeight="6" orient="auto">
        <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
      </marker>
    </defs>
    <path d="M292 242 C 350 242, 350 84, 292 84" fill="none" stroke="#268bd2" stroke-width="2" marker-end="url(#ptr-arrow)"/>
    <text x="358" y="168" font-size="13" fill="#268bd2">p 指向 i</text>
    <text x="230" y="292" font-size="13" fill="#586e75" text-anchor="middle">p 的值是 i 的地址; p 自己也有地址</text>
  </g>
</svg>

</div>

<div style="flex:1.05;min-width:0;">

- <code>i</code> 住在 <code>0x1000</code>，里面存 <code>42</code>
- <code>p</code> 住在 <code>0x2000</code>，里面存的是 <code>0x1000</code>，也就是 <b>i 的地址</b>
- <code>*p</code> 就是访问 <code>i</code>，<code>&amp;i</code> 就是 <code>p</code> 的值
- 指针变量自己也有地址：<code>&amp;p</code> 是 <code>0x2000</code>
- 记忆：<b>指针 = 存地址的变量</b>；<code>a[i]</code> 等价于 <code>*(a + i)</code>

<div style="margin-top:8px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>看图:</b> 箭头从 <code>p</code> 的格子指向 <code>i</code> 的格子——因为 <code>p</code> 里存的是 <code>i</code> 的地址.
</div>

</div>

</div>

---<!-- slide data-notes="" -->##### 图解回顾 (2): 链表 = 结点 + next 地址

---

<div style="font-size:0.75em;line-height:1.42;text-align:left;max-width:1200px;margin:0 auto;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>head 存第一个结点的地址（门牌号）</b>；每个结点由<b>数据区 + next 地址区</b>组成；最后一个结点的 <code>next</code> 是 <code>NULL</code>.
</div>

<div style="text-align:center;margin-top:4px;">
<svg viewBox="0 0 960 150" style="display:block;width:94%;max-width:940px;height:auto;margin:0 auto;" role="img" aria-label="head 存第一个结点的地址，结点带内存地址的链表">
  <defs>
    <marker id="ll-addr-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="6" markerHeight="6" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#1a6fb5"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="12" y="40" font-size="18" font-weight="700" fill="#859900">head</text>
    <rect x="10" y="56" width="110" height="68" rx="8" fill="#eaf3fa" stroke="#268bd2" stroke-width="1.8"/>
    <text x="65" y="100" font-size="20" font-weight="700" fill="#073642" text-anchor="middle">0x1000</text>
    <line x1="124" y1="90" x2="152" y2="90" stroke="#1a6fb5" stroke-width="2" marker-end="url(#ll-addr-arrow)"/>

    <text x="275" y="40" font-size="18" font-weight="700" fill="#1a6fb5" text-anchor="middle">结点 @0x1000</text>
    <rect x="160" y="56" width="230" height="68" rx="8" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.8"/>
    <rect x="280" y="56" width="110" height="68" fill="#eaf3fa"/>
    <line x1="280" y1="56" x2="280" y2="124" stroke="#93a1a1" stroke-width="1.2"/>
    <text x="220" y="101" font-size="24" font-weight="700" fill="#073642" text-anchor="middle">10</text>
    <text x="335" y="99" font-size="19" font-weight="700" fill="#1a6fb5" text-anchor="middle">0x2000</text>
    <circle cx="377" cy="90" r="3" fill="#1a6fb5"/>
    <line x1="379" y1="90" x2="418" y2="90" stroke="#1a6fb5" stroke-width="2" marker-end="url(#ll-addr-arrow)"/>

    <text x="545" y="40" font-size="18" font-weight="700" fill="#1a6fb5" text-anchor="middle">结点 @0x2000</text>
    <rect x="430" y="56" width="230" height="68" rx="8" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.8"/>
    <rect x="550" y="56" width="110" height="68" fill="#eaf3fa"/>
    <line x1="550" y1="56" x2="550" y2="124" stroke="#93a1a1" stroke-width="1.2"/>
    <text x="490" y="101" font-size="24" font-weight="700" fill="#073642" text-anchor="middle">20</text>
    <text x="605" y="99" font-size="19" font-weight="700" fill="#1a6fb5" text-anchor="middle">0x3000</text>
    <circle cx="647" cy="90" r="3" fill="#1a6fb5"/>
    <line x1="649" y1="90" x2="688" y2="90" stroke="#1a6fb5" stroke-width="2" marker-end="url(#ll-addr-arrow)"/>

    <text x="815" y="40" font-size="18" font-weight="700" fill="#1a6fb5" text-anchor="middle">结点 @0x3000</text>
    <rect x="700" y="56" width="230" height="68" rx="8" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.8"/>
    <rect x="820" y="56" width="110" height="68" fill="#eaf3fa"/>
    <line x1="820" y1="56" x2="820" y2="124" stroke="#93a1a1" stroke-width="1.2"/>
    <text x="760" y="101" font-size="24" font-weight="700" fill="#073642" text-anchor="middle">30</text>
    <text x="875" y="99" font-size="19" font-weight="700" fill="#586e75" text-anchor="middle">NULL</text>
  </g>
</svg>
</div>

<div style="display:flex;gap:12px;margin-top:5px;">

<div style="flex:1;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>head:</b> 存 <code>0x1000</code>（第一个结点的地址），不是存值 <code>10</code>.
</div>

<div style="flex:1;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>next:</b> 每个 <code>next</code> 存下一个结点的地址；末尾结点 <code>next = NULL</code>；遍历写 <code>for (Node *p = head; p != NULL; p = p-&gt;next)</code>.
</div>

</div>

<div style="margin-top:5px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>手写要牢记:</b> 插入/删除只改指针（<code>next</code> / <code>head</code>），不移动结点；先处理空表、表头和表尾.
</div>

</div>

---<!-- slide data-notes="" -->##### 现场手写: 链表框架补全

---

<div class="ll-task" style="font-size:0.63em;line-height:1.36;text-align:left;max-width:1200px;margin:0 auto;">

<style>.ll-task pre code{font-size:13px!important;line-height:1.18!important;}</style>

<div style="padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>任务:</b> 补全下面 4 处标号代码，现场手写并调试；完成后对照下一页参考实现.
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:7px;">

<div style="flex:1.1;min-width:0;">

```C
typedef struct node {
    int value;
    struct node *next;
} Node;

Node *create_node(int v) {
    Node *p = malloc(sizeof(Node));
    if (p == NULL) return NULL;
    p->value = v;
    ______;              /* ① 新结点 next 置空 */
    return p;
}

Node *insert_sorted(Node *head, Node *n) {
    if (head == NULL || n->value < head->value) {
        n->next = ______;   /* ② 空表/插头 */
        return n;
    }
    Node *p = head;
    while (p->next != NULL && ______ )  /* ③ 找位置 */
        p = p->next;
    n->next = p->next;
    ______ = n;          /* ④ 接上 */
    return head;
}
```

</div>

<div style="flex:0.9;min-width:0;">

<div style="padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>要求:</b><br>
① 创建 3 个结点: <code>20, 10, 30</code><br>
② 依次插入到升序链表<br>
③ 输出应为 <code>10 20 30</code><br>
④ 再测：空表插入、插到表头、插到表尾
</div>

<div style="margin-top:6px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>提示:</b><br>
- <code>create_node</code> 返回结点地址，<code>head</code> 接住返回值<br>
- 插入前找位置: <code>p-&gt;value &lt; n-&gt;value</code> 且 <code>p-&gt;next-&gt;value &gt;= n-&gt;value</code><br>
- 表头插入返回 <code>n</code>；否则返回原 <code>head</code>
</div>

<div style="margin-top:6px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>现场节奏:</b> 独立写 5 分钟 → 同桌互查 → 3 组边界测试 → 对照下一页参考实现.
</div>

</div>

</div>

</div>

---<!-- slide data-notes="" -->

##### 参考实现: 单链表基本操作

---

<div class="ll-write" style="font-size:0.62em;line-height:1.34;text-align:left;max-width:1200px;margin:0 auto;">

<style>.ll-write pre code{font-size:14px!important;line-height:1.18!important;}</style>

<div style="padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>必须能手写:</b> 结点定义、创建结点、头插/按序插入、遍历、删除、释放；注意空表、表头、表尾和 <code>malloc</code> 失败检查.
</div>

<div style="display:flex;align-items:flex-start;gap:16px;margin-top:6px;">

<div style="flex:1;min-width:0;">

<div style="font-weight:700;margin-bottom:3px;">创建 + 遍历</div>

```C
typedef struct node {
    int value;
    struct node *next;
} Node;

Node *create_node(int v) {
    Node *p = malloc(sizeof(Node));
    if (p == NULL) return NULL;
    p->value = v;
    p->next = NULL;
    return p;
}

void print_list(Node *head) {
    for (Node *p = head; p != NULL; p = p->next)
        printf("%d ", p->value);
}
```

</div>

<div style="flex:1;min-width:0;">

<div style="font-weight:700;margin-bottom:3px;">按序插入（升序）</div>

```C
Node *insert_sorted(Node *head, Node *n) {
    if (head == NULL || n->value < head->value) {
        n->next = head;
        return n;
    }
    Node *p = head;
    while (p->next != NULL && p->next->value < n->value)
        p = p->next;
    n->next = p->next;
    p->next = n;
    return head;
}
```

<div style="margin-top:4px;padding:4px 8px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>调用:</b> <code>head = insert_sorted(head, n);</code>；函数可能改变头指针，必须接住返回值.
</div>

</div>

</div>

<div style="margin-top:4px;padding:4px 8px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>例:</b> <code>10→20→30</code> 插入 <code>25</code> → <code>10→20→25→30</code>.<br>删除/释放同样要返回新的 <code>head</code>；头插、空表、表头、表尾、结点不存在都要分别处理.
</div>

</div>

---
<!-- slide data-notes="" -->

##### 手写重点: 二维字符数组（字符串数组）

---

<div class="arr-write" style="font-size:0.66em;line-height:1.4;text-align:left;">

<style>.arr-write pre code{font-size:14px!important;line-height:1.18!important;}</style>

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.05;min-width:0;">

- 定义: <code>char words[3][20] = {"cat", "dog", "bird"};</code> 每行一个字符串，末尾必须有 <code>'\0'</code>

- 访问: <code>words[i]</code> 是第 i 行字符串；<code>words[i][j]</code> 是第 i 行第 j 个字符；输出 <code>printf("%s", words[i])</code>

- 输入/修改: <code>scanf("%19s", words[i])</code>；<code>strcpy(words[i], "new")</code>；不能写 <code>words[i] = "new"</code>；清空写 <code>words[i][0] = '\0'</code>

- 函数参数: <code>void show(char s[][20], int n)</code>；第二维长度必须写出，第一维可省略；内部 <code>s[i][j]</code> 访问

- 注意: <code>char names[5][20]</code> 是二维字符数组；<code>char *names[5]</code> 是指针数组，两者不同

- 常见: <code>char chunks[10][256];</code> 切分/收集字符串时，每行末尾手动补 <code>'\0'</code>

</div>

<div style="flex:0.95;min-width:0;">

<div style="font-weight:700;margin-bottom:3px;">小例子</div>

```C
char words[3][20] = {"cat", "dog", "bird"};

for (int i = 0; i < 3; i++)
    printf("%s\n", words[i]);
printf("%c\n", words[0][1]);  /* 'a' */

strcpy(words[0], "tiger");   /* 修改一行 */
scanf("%19s", words[1]);     /* 读入一行 */

void show(char s[][20], int n) {
    for (int i = 0; i < n; i++)
        printf("[%d] %s\n", i + 1, s[i]);
}

char chunks[10][256];
chunks[count][len] = '\0';   /* 每块补结束符 */
```

</div>

</div>

<div style="margin-top:5px;padding:4px 8px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;font-size:0.9em;">
<b>练一练:</b> 定义 <code>char words[3][20] = {"pear", "apple", "banana"};</code>，用 <code>show()</code> 输出；把 <code>words[1]</code> 改为 <code>"orange"</code>，再输出各行的第 2 个字符.
</div>
</div>

---
<!-- slide data-notes="" -->##### 字符串处理函数复习

---

<div class="str-fn" style="font-size:0.66em;line-height:1.4;text-align:left;max-width:1220px;margin:0 auto;">

<style>.str-fn pre code{font-size:14px!important;line-height:1.18!important;}</style>

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.05;min-width:0;">

- <code>strlen(s)</code>: 字符串长度，<b>不含</b> <code>'\0'</code>；和 <code>sizeof(s)</code> 不同（数组容量）

- <code>strcpy(dst, src)</code>: 复制含 <code>'\0'</code>；<code>dst</code> 必须够大；不能写 <code>dst = src</code>

- <code>strcat(dst, src)</code>: 把 <code>src</code> 接到 <code>dst</code> 末尾；注意剩余空间

- <code>strcmp(a, b)</code>: 相等返回 <code>0</code>；<code>&lt;0</code>/<code>&gt;0</code> 表示字典序；不能用 <code>==</code> 比较内容

- <code>strchr(s, ch)</code> / <code>strstr(s, sub)</code>: 查找字符/子串，返回指针或 <code>NULL</code>

- <code>ctype.h</code>: <code>isdigit/isalpha/isupper/islower/isspace/toupper/tolower</code>；传参用 <code>(unsigned char)</code>

</div>

<div style="flex:0.95;min-width:0;">

<div style="font-weight:700;margin-bottom:3px;">小例子</div>

```C
char s[20] = "hello";
printf("%zu\n", strlen(s));   /* 5 */

char d[20];
strcpy(d, s);                 /* d = "hello" */
strcat(d, "!");               /* d = "hello!" */
if (strcmp(d, "hello!") == 0)
    printf("equal\n");

char *p = strchr(d, 'e');     /* 指向 'e'，找不到返回 NULL */
char text[] = "a3B17c";
int cnt = 0;
for (int i = 0; text[i] != '\0'; i++)
    if (isdigit((unsigned char)text[i])) cnt++;
printf("%d\n", cnt);          /* 3 */
```

</div>

</div>

<div style="margin-top:6px;padding:4px 8px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>练一练:</b> 给定 <code>char s[] = "Hello, C 2026";</code>，用 <code>strlen</code> 和 <code>ctype.h</code> 写函数：统计数字字符个数，并把所有小写字母也转成大写后输出.
</div>

</div>

---<!-- slide data-notes="" -->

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
- ==字符串==: 字符数组与 <code>'\0'</code>、<code>strlen/strcpy/strcmp</code>（<code>string.h</code>）、<code>ctype.h</code> 字符判断、二维字符数组（字符串数组，声明/传参/下标访问）、切分/分段/统计
- ==结构体==: 定义、<code>typedef</code> 别名（结构标记与类型名）、初始化、成员访问、<code>-></code>、结构体数组、按字段比较/排序、链表结点结构
- ==指针==: 地址与解引用、指针作参数、<code>malloc/free</code>、动态内存生命周期、释放后不再访问
- ==链表==: 创建结点、遍历、头插/尾插/按序插入、删除、释放；重点检查空表、表头、表尾和 <code>next</code> 更新顺序，<b>必须能手写</b>
- ==文件==: <code>fopen/fclose</code>、打开失败检查、<code>fprintf/fscanf/fgets</code>；<code>printf</code> 输出屏幕，<code>fprintf(fp, ...)</code> 写文件
- ==综合编程==: 输入校验、空输入/边界值/非法输入、循环累加与数值近似、素数等基本整数算法、函数拆分与返回值
- ==答题检查==: 输出格式、换行、提示文字、学号姓名等要求；用样例和边界用例自测

</div>

---
<!-- slide data-notes="" -->##### 补充知识点 (1): 多文件、预处理与指针进阶

---

<div style="display:grid;grid-template-columns:1fr 1fr;gap:8px 12px;font-size:0.62em;line-height:1.36;text-align:left;max-width:1220px;margin:0 auto;">

<div style="padding:6px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<div style="font-weight:700;color:#268bd2;font-size:1.05em;">预处理与多文件</div>
- <code>#define</code> 宏/带参宏：文本替换，注意加括号与副作用
- <code>#include</code> 插入头文件；<code>#ifndef/#define/#endif</code> 头文件保护
- <code>.h</code> 放声明，<code>.c</code> 放定义；<code>static</code> 本文件可见，<code>extern</code> 声明共享变量
- <code>clang -c x.c</code> → <code>x.o</code>；<code>clang -o app a.o b.o</code> 链接；Makefile 命令行前是 TAB
</div>

<div style="padding:6px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<div style="font-weight:700;color:#b58900;font-size:1.05em;">指针进阶</div>
- 指针数组与二维字符数组：<code>char *p[5]</code> 存 5 个指针；<code>char s[5][20]</code> 存 5 行字符
- <code>char **p</code> 指向字符指针；<code>main(int argc, char *argv[])</code>
- 函数指针：<code>int (*fp)(int, int) = add;</code>
- <code>qsort</code> 需要比较函数：<code>int cmp(const void *a, const void *b)</code>
</div>

<div style="padding:6px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:6px;">
<div style="font-weight:700;color:#859900;font-size:1.05em;">动态内存</div>
- <code>int *p = malloc(n * sizeof *p);</code> 使用前检查 <code>p != NULL</code>
- 用完 <code>free(p); p = NULL;</code>；不要重复释放或释放后访问
- 动态数组、链表结点常用；<code>sizeof *p</code> 不依赖具体类型
</div>

<div style="padding:6px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:6px;">
<div style="font-weight:700;color:#dc322f;font-size:1.05em;">答题提醒</div>
- 多文件题先看接口/声明；链接错误多为缺少定义或漏链 <code>.o</code>
- 指针数组与二维数组不要混用；指针数组元素要指向有效内存
</div>

</div>

---<!-- slide data-notes="" -->##### 补充知识点 (2): 排序查找、文件细节与类型工具

---

<div style="display:grid;grid-template-columns:1fr 1fr;gap:8px 12px;font-size:0.62em;line-height:1.36;text-align:left;max-width:1220px;margin:0 auto;">

<div style="padding:6px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<div style="font-weight:700;color:#268bd2;font-size:1.05em;">排序与查找</div>
- 选择排序：每轮找最小/最大，交换到前面；O(n²)
- 冒泡排序：相邻逆序就交换，通常 n-1 趟；O(n²)
- 插入排序：把当前元素插入前面已排好部分；基本有序时快
- 顺序查找 O(n)；二分查找要求有序，注意 <code>low &lt;= high</code> 与 <code>mid = low + (high - low) / 2</code>
</div>

<div style="padding:6px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<div style="font-weight:700;color:#b58900;font-size:1.05em;">文件 I/O 细节</div>
- 打开模式：<code>r</code> 只读 / <code>w</code> 清空写 / <code>a</code> 追加；<code>fopen</code> 判 <code>NULL</code>，用完 <code>fclose</code>
- <code>fgetc(fp)</code> 返回 <code>int</code>，与 <code>EOF</code> 比较；<code>fputc</code> 写字符
- <code>fgets(buf, n, fp)</code> 返回 <code>char *</code>，与 <code>NULL</code> 比较，可能保留 <code>'\n'</code>；<code>fputs</code> 不自动加换行
- <code>printf</code> 输出屏幕；<code>fprintf(fp, ...)</code> 写文件
</div>

<div style="padding:6px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:6px;">
<div style="font-weight:700;color:#859900;font-size:1.05em;">枚举 / 联合 / const / sizeof</div>
- <code>enum Color { RED, GREEN, BLUE };</code> 枚举常量默认从 0 递增
- <code>union Data { int i; char c[4]; };</code> 成员共享同一块内存，同一时刻使用一个成员
- <code>const</code> 修饰只读；<code>const struct Player *p</code> 表示指向内容只读
- <code>sizeof(struct)</code> 可能含对齐填充；<code>sizeof(s)</code> 与 <code>strlen(s)</code> 不同
</div>

<div style="padding:6px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:6px;">
<div style="font-weight:700;color:#dc322f;font-size:1.05em;">复习优先级</div>
- 这些属于课程覆盖/低频考点：先掌握前面的高频主线
- 至少能读懂代码、说出作用/输出；遇到题按“声明 → 定义 → 使用”检查
</div>

</div>

---<!-- slide data-notes="" -->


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

<div style="margin-top:8px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;font-size:0.82em;">
<b>VS Code 空白文件（仅 main 框架）:</b><br>
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/15-review/code/mock1-string-count.c" style="display:inline-block;margin:3px 5px 0 0;padding:4px 10px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.88em;text-decoration:none;">⚡ 第1题</a><a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/15-review/code/mock2-pointer-max.c" style="display:inline-block;margin:3px 5px 0 0;padding:4px 10px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.88em;text-decoration:none;">⚡ 第2题</a><a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/15-review/code/mock3-student-sort.c" style="display:inline-block;margin:3px 5px 0 0;padding:4px 10px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.88em;text-decoration:none;">⚡ 第3题</a>
</div>

<div style="margin-top:6px;font-size:0.82em;">
更多考试风格训练：<a href="15-2-practice.html">专项训练题（考试风格）</a>
</div>

---


<!-- slide data-notes="" -->##### 专项训练题单 (1): 程序阅读与改错

---

<div style="display:grid;grid-template-columns:1fr 1fr;gap:8px 12px;font-size:0.62em;line-height:1.32;text-align:left;max-width:1220px;margin:0 auto;">

<div style="padding:6px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<div style="font-weight:700;color:#268bd2;">1. 程序阅读：写输出（类型 / 循环 / 短路）</div>

```C
int a = 7 / 2;
double b = 7 / 2;
double c = 7.0 / 2;
int s = 0;
for (int i = 0; i < 5; i += 2)
    if (i != 2 || s < 3) s += i;
printf("%d %.1f %.1f %d\n", a, b, c, s);
```

</div>

<div style="padding:6px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<div style="font-weight:700;color:#b58900;">2. 程序阅读：写输出（递归）</div>

```C
int f(int n) {
    if (n <= 1) return 1;
    return n + f(n - 1);
}
int main(void) {
    printf("%d\n", f(4));
    return 0;
}
```

</div>

<div style="padding:6px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:6px;">
<div style="font-weight:700;color:#859900;">5. 程序改错：二维数组</div>

```C
int a[3][3] = {{1,2,3},{4,5,6},{7,8,9}};
int i, j, sum = 0;
for (i = 0; i <= 3; i++)
    for (j = 0; j < 3; j++)
        sum += a[i][j];
```

找出边界/越界错误，修正并说明原因；再改成“求主对角线元素之和”。

</div>

<div style="padding:6px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:6px;">
<div style="font-weight:700;color:#dc322f;">6. 程序改错：字符串与指针</div>

```C
char s[5];
strcpy(s, "hello");
int *p;
*p = 10;
char t[10] = "abc";
if (t == "abc") printf("ok\n");
```

</div>

</div>

---<!-- slide data-notes="" -->##### 专项训练题单 (2): 程序填空

---

<div style="display:grid;grid-template-columns:1fr 1fr;gap:12px 16px;font-size:0.70em;line-height:1.42;text-align:left;max-width:1220px;margin:0 auto;">

<div style="padding:8px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<div style="font-weight:700;color:#268bd2;font-size:1.05em;">3. 程序填空：单链表</div>
先独立完成前面《现场手写: 链表框架补全》的 4 个空（①–④），不要先看下一页参考实现.<br><br>
<b>验收:</b><br>
- 用 <code>create_node</code> 创建 <code>20, 10, 30</code>；<br>
- 依次 <code>insert_sorted</code>，输出 <code>10 20 30</code>；<br>
- 测试空表插入、插到表头、插到表尾；<br>
- 说明 <code>typedef struct node { ... } Node;</code> 中结构标记与类型别名的关系.
</div>

<div style="padding:8px 11px;background:#eef4e6;border-left:4px solid #859900;border-radius:6px;">
<div style="font-weight:700;color:#859900;font-size:1.05em;">4. 程序填空：字符串与二维字符数组</div>

```C
int count_digit(char s[]) {
    int i, cnt = 0;
    for (i = 0; s[i] != '\0'; i++)
        if (______) cnt++;
    return cnt;
}
void show(char words[][20], int n) {
    for (int i = 0; i < n; i++)
        printf("%s\n", ______);
}
```

补全两处空白；写 <code>main</code> 读入 3 个单词存入 <code>words[3][20]</code>，输出数字字符个数并调用 <code>show</code>.
</div>

</div>

---<!-- slide data-notes="" -->##### 专项训练题单 (3): 程序设计

---

<div style="display:grid;grid-template-columns:1fr 1fr;gap:12px 16px;font-size:0.70em;line-height:1.42;text-align:left;max-width:1220px;margin:0 auto;">

<div style="padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<div style="font-weight:700;color:#b58900;font-size:1.05em;">7. 程序设计：二维字符数组 + 文件</div>
输入 <code>n</code>（1≤n≤20）个小写英文单词（长度≤19），存入二维字符数组；按字典序从小到大排序输出，并写入 <code>result.txt</code>（每行一个单词）.<br><br>
<b>样例:</b> 输入 <code>3</code>，再输入 <code>banana apple cat</code><br>
<div style="margin:4px 0;padding:4px 7px;background:#fff;border-radius:4px;line-height:1.35;">
输出:<br><code>apple</code><br><code>banana</code><br><code>cat</code>
</div>
<b>自测:</b> <code>n=1</code>、重复单词、长度 19 的单词.
</div>

<div style="padding:8px 11px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:6px;">
<div style="font-weight:700;color:#dc322f;font-size:1.05em;">8. 程序设计：数组 + 指针统计</div>
输入 <code>n</code>（1≤n≤100）个整数存入数组；用指针遍历求最大值及其第一次出现的下标，并统计大于平均值的元素个数，结果输出并写入 <code>result.txt</code>.<br><br>
<b>样例:</b> 输入 <code>5</code>，再输入 <code>3 9 1 9 2</code><br>
输出：<code>max=9 index=1 above_avg=2</code><br><br>
<b>自测:</b> <code>n=1</code>、全相同、全负数.
</div>

</div>

---<!-- slide data-notes="" -->##### 专项训练题单 (4): 多文件实践与自测

---

<div style="font-size:0.62em;line-height:1.36;text-align:left;max-width:1220px;margin:0 auto;">

<div style="padding:6px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<div style="font-weight:700;color:#268bd2;">9. 多文件实践：给 RPN 计算器增加取余运算 <code>%</code></div>
在 <code>rpn-complete/</code> 基础上完成：<br>
① <code>token.c</code> 识别运算符 <code>%</code>；② <code>calc.c</code> 遇到 <code>%</code> 时弹出两个操作数，计算 <code>op1 % op2</code> 并压回栈；除数为 0 时输出错误；③ 保持 <code>stack.h/stack.c/token.h</code> 接口不变；④ <code>make</code> 构建并测试：
<code>17 5 %</code> → <code>2</code>，<code>10 3 % 2 +</code> → <code>3</code>，除数为 0 的情况.
</div>

<div style="display:flex;gap:12px;margin-top:8px;">

<div style="flex:1;padding:6px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>训练要求:</b><br>
- 先独立写，再编译运行；<br>
- 用样例 + 边界数据自测；<br>
- 记录用到的知识点和遇到的错误.
</div>

<div style="flex:1;padding:6px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>自测提示:</b><br>
- 编译/链接错误先看第一个错误；<br>
- 链表题画图跟踪 <code>head/prev/cur/next</code>；<br>
- 字符串题检查 <code>'\0'</code> 与数组长度；<br>
- 输出格式与换行要完全一致.
</div>

</div>

</div>

---<!-- slide data-notes="" -->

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


