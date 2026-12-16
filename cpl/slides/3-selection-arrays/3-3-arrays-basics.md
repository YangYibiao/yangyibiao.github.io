---
presentation:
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

## 一维数组初步

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)



<!-- slide data-notes="" -->

##### 提纲

---

<style>.reveal pre code{max-height:none!important}</style>

<div style="font-size:0.95em;line-height:1.5;text-align:left;margin-left:1.4rem;">

- 标量变量与聚合变量

- 一维数组: 声明与下标

- 数组下标: 循环三件套与下标表达式

- 演示: 越界读

- 为什么需要数组: 批量数据与回头访问

- 程序: 数列反向

- 数组初始化与指定初始化式

</div>

<!-- slide data-notes="" -->


##### 标量变量与聚合变量

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1;">

到目前为止的变量都是==标量==:

`int x = 5;    /* 一个变量存一个值 */`

- 保存==单一==数据项

</div>

<div style="flex:1;">

C 还支持==聚合==:

`int a[10];   /* 一个名字存一组值 */`

- 存储==一组一组==的数值

- 聚合类型有两种: ==数组==和结构体

</div>

</div>

---

本章主角: ==一维数组== (它在 C 语言中的作用比多维数组更大)

---

---


<!-- slide data-notes="" -->


##### 什么是一维数组

---

数组: 存多个==同类型==的值, 按位置取元素

一维数组的元素一个接一个排成一行 (模型图; 实际上它们在内存里==连续存放==, 中间没有空隙):

<div style="text-align:center;margin-top:4px;">
<svg viewBox="0 0 400 170" style="max-width:100%;height:250px;">
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="18" y="22" font-size="14" font-weight="700" fill="#073642" font-family="Menlo, monospace">int a[10];</text>
    <text x="382" y="22" font-size="10.5" fill="#586e75" text-anchor="end">每个 int 占 4 字节</text>
    <text x="18" y="45" font-size="9.5" fill="#93a1a1">下标</text>
    <text x="34" y="45" font-size="9.5" fill="#93a1a1" text-anchor="middle">0</text>
    <text x="68" y="45" font-size="9.5" fill="#93a1a1" text-anchor="middle">1</text>
    <text x="102" y="45" font-size="9.5" fill="#93a1a1" text-anchor="middle">2</text>
    <text x="136" y="45" font-size="9.5" fill="#93a1a1" text-anchor="middle">3</text>
    <text x="170" y="45" font-size="9.5" fill="#93a1a1" text-anchor="middle">4</text>
    <text x="204" y="45" font-size="9.5" fill="#93a1a1" text-anchor="middle">5</text>
    <text x="238" y="45" font-size="9.5" fill="#93a1a1" text-anchor="middle">6</text>
    <text x="272" y="45" font-size="9.5" fill="#93a1a1" text-anchor="middle">7</text>
    <text x="306" y="45" font-size="9.5" fill="#93a1a1" text-anchor="middle">8</text>
    <text x="340" y="45" font-size="9.5" fill="#93a1a1" text-anchor="middle">9</text>

    <rect x="18" y="52" width="32" height="32" rx="2" fill="#dceaf5" stroke="#268bd2" stroke-width="1.5"/>
    <text x="34" y="72" font-size="9.5" fill="#073642" text-anchor="middle">a[0]</text>
    <rect x="52" y="52" width="32" height="32" rx="2" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="68" y="72" font-size="9.5" fill="#073642" text-anchor="middle">a[1]</text>
    <rect x="86" y="52" width="32" height="32" rx="2" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="102" y="72" font-size="9.5" fill="#073642" text-anchor="middle">a[2]</text>
    <rect x="120" y="52" width="32" height="32" rx="2" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="136" y="72" font-size="9.5" fill="#073642" text-anchor="middle">a[3]</text>
    <rect x="154" y="52" width="32" height="32" rx="2" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="170" y="72" font-size="9.5" fill="#073642" text-anchor="middle">a[4]</text>
    <rect x="188" y="52" width="32" height="32" rx="2" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="204" y="72" font-size="9.5" fill="#073642" text-anchor="middle">a[5]</text>
    <rect x="222" y="52" width="32" height="32" rx="2" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="238" y="72" font-size="9.5" fill="#073642" text-anchor="middle">a[6]</text>
    <rect x="256" y="52" width="32" height="32" rx="2" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="272" y="72" font-size="9.5" fill="#073642" text-anchor="middle">a[7]</text>
    <rect x="290" y="52" width="32" height="32" rx="2" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="306" y="72" font-size="9.5" fill="#073642" text-anchor="middle">a[8]</text>
    <rect x="324" y="52" width="32" height="32" rx="2" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="340" y="72" font-size="9.5" fill="#073642" text-anchor="middle">a[9]</text>

    <path d="M18 90 V96 H356 V90" fill="none" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="187" y="112" font-size="11.5" fill="#586e75" text-anchor="middle">内存中连续存放,元素之间没有空隙</text>
    <text x="200" y="138" font-size="12" fill="#073642" text-anchor="middle">下标范围 0 ~ 9;长度 10 的数组没有 <tspan fill="#dc322f" font-family="Menlo, monospace">a[10]</tspan></text>
  </g>
</svg>
</div>

---

- ==同类型==: 整个数组只有一种元素类型——声明时定死

- ==按位置==: 想取第几个就取第几个, 位置从 0 数起 (下标稍后讲)

---

<!-- slide data-notes="" -->


##### 数组的声明

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.3;font-size:0.75em;">

```C
int a[10];
│  │ │
│  │ └─ 长度: 10 个元素 (下标 0~9)
│  └──── 数组名: 这批数据共用的名字
└─────── 元素类型: 每个元素都是 int
```

```C
#define N 10
…
int a[N];
```

</div>

<div style="flex:1;">

声明一个数组, 需要定两件事: ==类型==和数量

---

元素可以是任何类型; 长度必须是(整数)==常量表达式==

可以用宏定义数组长度——改长度只改一处

</div>

</div>

---


<!-- slide data-notes="" -->##### 数组下标

---

访问某个元素: 数组名后加方括号, 里面放整数——叫作==取下标== (也叫索引)

长度为 n 的数组, 下标范围是 ==0 到 n-1==, 元素依次是 a[0], a[1], ..., a[n-1]:

<div class="row1-2-column1-10-fullborder">

| a[0] | $a[1]$ | $a[2]$ | $a[3]$ | $a[4]$ | $a[5]$ | $a[6]$ | $a[7]$ | $a[8]$ | $a[9]$ |
| :----: | :----: | :----: | :----: | :----: | :----: | :----: | :----: | :----: | :----: |
| &zwnj; | &zwnj; | &zwnj; | &zwnj; | &zwnj; | &zwnj; | &zwnj; | &zwnj; | &zwnj; | &zwnj; |

</div>

---

```C
for (i = 1; i <= 10; i++) {
  a[i] = 0;        /*** WRONG: 越界, 还漏了 a[0] ***/
}
```

==重点==: 长度 n 的数组没有 a[n]——上面的循环就是反面教材, 正确范围是 0 到 n-1
<!-- slide data-notes="" -->##### 数组下标: 循环三件套

---

<style>#sub-loops pre code{font-size:19px!important;line-height:1.15!important}#sub-loops ul ul{margin:0!important;padding-left:24px!important}#sub-loops ul ul li{margin-right:0!important}#sub-loops ul ul li p{margin:2px 0!important;font-size:18px!important;line-height:1.3!important}</style>

<div id="sub-loops" style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.3;font-size:0.68em;">

```C{.line-numbers}
a[0] = 1;
printf("%d\n", a[5]);
++a[i];
```

```C{.line-numbers}
for (i = 0; i < N; i++) {
  a[i] = 0;             /* ① 清零 */
}

for (i = 0; i < N; i++) {
  scanf("%d", &a[i]);   /* ② 读入 */
}

for (i = 0; i < N; i++) {
  sum += a[i];          /* ③ 求和 */
}
```

</div>

<div style="flex:1;">

`a[i]` 是左值, 可以==像普通变量一样用==——上面三种操作都合法

- 对数组的常见操作, 几乎都是"循环 + 下标"的这三个模式:
  - ① 清零 / 赋初值、② 逐个读入、③ 累加 / 统计

</div>

</div>

---

==没有捷径==: scanf 一次只能读一个元素——想读整个数组必须循环逐个 `scanf("%d", &a[i])`; 写 `scanf("%d", a)` 只会读进 a[0]
<!-- slide data-notes="" -->##### 数组下标: 可以是表达式

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1;font-size:0.65em;">

```C
a[i + j * 10] = 0;  /* 先算 i + j*10 */
a[i * W + j];       /* 第 i 行第 j 列 */
a[n - 1 - i];       /* 倒数第 i 个 */
```

</div>

<div style="flex:1.3;">

下标里可以写==任意整数表达式==: 先算出值, 再当下标用

---

- `a[i * W + j]`——把二维网格平铺成一维; 后面的二维数组, 底层就是这个

- `a[n - 1 - i]`——倒数第 i 个; 待会儿的数列反向、挑战里的回文数都靠它

</div>

</div>

---

<!-- slide data-notes="" -->


##### 演示: 越界读——程序不知道你越界了

---

<style>#oob-read pre code{font-size:18px!important;line-height:1.15!important}</style>

<div id="oob-read" style="display:flex;align-items:flex-start;gap:24px;" class="split-rule">

<div style="flex:1.3;font-size:0.68em;">

<div class="col-label">代码</div>


```C{.line-numbers}
#include <stdio.h>

int main(void)
{
  int a[4] = {10, 20, 30, 40};
  int i;

  for (i = 0; i < 6; i++) {
    printf("a[%d] = %d\n", i, a[i]);   /* 读越界! */
  }
  return 0;
}
```

运行结果 (本机):

```
a[0] = 10
a[1] = 20
a[2] = 30
a[3] = 40
a[4] = -149683968   ← 不知道哪来的值
a[5] = 1
```

</div>

<div style="flex:1;">

<div class="col-label">要点</div>


- 下标范围是 0 ~ n-1; `a[4]`、`a[5]` 越界读, C 语言==不检查、不报错==, 程序照跑

- 读到的值是==垃圾值==: 那块内存里的旧数据——每次运行可能都不一样

- 越界读只是"看"了别人的内存——下一页的越界写才动真格

</div>

</div>

<!-- slide data-notes="" -->

##### 为什么需要数组 (1/2): 需要回头

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1;font-size:0.7em;line-height:1.5;">

我们已经会处理一批数据了——回头想想: 为什么有些问题==必须先把数据存下来==?

- 第一节课的“找最高分”: 读一个、比一个、丢一个——==一个变量就够==, 因为不需要回头
- 但下面这些问题不一样:
  - 把 10 个成绩==逆序==打印——读完了还要“回头”
  - 算完平均分, 统计有几人==高于平均==——先算平均, 再回头比每个人
  - 给全班成绩==排序==——数据之间要反复比较

<div style="margin-top:10px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #268bd2;border-radius:4px;">
结论: 需要“回头”再看的数据, 必须先==存下来==——这正是数组要解决的问题.
</div>

</div>

<div style="flex:1.1;font-size:0.72em;line-height:1.35;">

```C
/* 不用数组: 变量不够用了 */
int n1, n2, n3, n4, n5;
int n6, n7, n8, n9, n10;

scanf("%d", &n1);    /* 第 1 个 */
scanf("%d", &n2);    /* 第 2 个 */
/* … 第 100 个怎么办? 第 i 个呢? */
```

- 10 个变量写 10 行, 1000 个写 1000 行——而且==没法用循环==
- 每个变量名字不同, 不能用一个下标统一访问

</div>

</div>

---


<!-- slide data-notes="" -->

##### 为什么需要数组 (2/2): 用数组管理一批数据

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.1;font-size:0.72em;line-height:1.35;">

```C
/* 用数组: 下标管理一批数据 */
int n[10];
int i;

for (i = 0; i < 10; i++) {
  scanf("%d", &n[i]);
}
printf("%d", n[i]);
```

<div style="margin-top:8px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
数组把“一批同类型数据”变成一个整体; 用下标就能批量处理.
</div>

</div>

<div style="flex:1;font-size:0.7em;line-height:1.55;">

- 数组给一批同类型数据==编号==: 用下标 `0..9` 访问, 不需要起 10 个名字
- 同一个循环就能读入、打印、求和、找最大值——==代码量不随数据量增长==
- 这就是数组的第一个重要性: 让“一批数据”变成一个可整体处理的对象
- ==注意==: 数组长度固定, 越界不会自动检查; 后面会讲如何避免

</div>

</div>

---


<!-- slide data-notes="" -->

##### 程序: 数列反向

---

<style>#m-reverse .taskpane>p{font-size:24px!important;line-height:1.32!important;margin:6px 0!important}#m-reverse .taskpane>a{font-size:20px!important;margin-top:6px!important}#m-reverse .taskpane pre{margin:6px 0!important}#m-reverse .taskpane pre code{font-size:15px!important;line-height:1.2!important}#m-reverse .taskpane ul{margin:4px 0!important;padding-left:28px!important}#m-reverse .taskpane ul>li{margin:0 0 4px 0!important;font-size:18px!important;line-height:1.35!important}#m-reverse .taskpane li p{margin:0!important;font-size:18px!important;line-height:1.35!important}#m-reverse .codepane pre code{font-size:16px!important;line-height:1.15!important}details.answer{background:#fdf6e3!important}details.answer:not([open]){display:inline-block;padding:6px 12px}details.answer summary{list-style:none;cursor:pointer;color:#268bd2!important;font-size:0.62em!important;line-height:1.4;padding:2px 0;text-align:left}details.answer summary::-webkit-details-marker{display:none}details.answer summary::before{content:"▶ ";font-size:0.85em}details.answer[open] summary::before{content:"▼ "}</style>

<div id="m-reverse" style="display:flex;align-items:flex-start;gap:24px;">

<div class="taskpane" style="flex:1;">

==现场演示==: 输入 10 个数, 逆序输出

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/3-selection-arrays/code/arrays/task-reverse.c" style="display:inline-block;margin-top:8px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 task-reverse.c (骨架)</a>

样例:

```
输入 10 个数: 34 82 49 102 7 94 23 11 50 31
逆序输出: 31 50 11 23 94 7 102 49 82 34
```

<span class="blue">:fa-lightbulb-o:</span> 方向提示: 存储的顺序和打印的顺序是什么关系?

<div style="margin-top:10px;padding-top:8px;border-top:1px solid rgba(147,161,161,.45);">

- 正着读 (`i` 从 0 到 N-1), 倒着打 (`i` 从 N-1 到 0)——==同一数组, 两种遍历方向==

- 数据先全部存下来, 才能"回头"——数组的价值就在这

</div>

</div>

<div class="codepane" style="flex:1.4;">

<details class="answer" style="max-height:560px;overflow:auto;border:1px solid rgba(147,161,161,.45);border-radius:6px;padding:6px 10px;background:#fdf6e3;">
<summary style="cursor:pointer;color:#268bd2;font-weight:700;">参考代码（先自己写，再展开）</summary>

```C{.line-numbers}
/* 数列反向 */
#include <stdio.h>

#define N 10

int main(void)
{
  int a[N], i;

  printf("输入 %d 个数: ", N);
  for (i = 0; i < N; i++) {
    scanf("%d", &a[i]);
  }

  printf("逆序输出:");
  for (i = N - 1; i >= 0; i--) {
    printf(" %d", a[i]);
  }
  printf("\n");

  return 0;
}
```

</details>

</div>

</div>

<!-- slide data-notes="" -->

##### 数组初始化与指定初始化式

---

<style>#init p{margin:6px 0!important}#init ul{margin:4px 0!important;padding-left:28px!important}#init ul>li{margin:0 0 6px 0!important;font-size:18px!important;line-height:1.35!important}#init li p{margin:0!important;font-size:18px!important;line-height:1.35!important}</style>

<div id="init" style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1;">

==常规初始化==

<div style="font-size:0.62em;">

```C
int a[10] = {1, 2, 3};
/* 前三个 1 2 3, 其余自动补 0 */

int a[10] = {0};
/* 全 0 初始化的惯用写法 */

int a[] = {1, 2, 3};
/* 长度省略: 编译器数出来 = 3 */
```

</div>

- 初始化式比数组短 → 其余元素==自动赋 0==

- 初始化式==为空或超长==都非法

- 给了初始化式, 长度可以==省略==——由编译器计算

- 大数组只改少数元素, 一个个列出来冗长易错——==指定初始化式==来救场

</div>

<div style="flex:1.05;">

==指定初始化式 (C99)==

<div style="font-size:0.62em;">

```C
int a[15] = {[2] = 29, [9] = 7};
/* [2]=29 和 [9]=7, 其余自动补 0 */

int a[15] = {[9] = 7, [2] = 29};
/* 顺序无关, 效果一样 */

int b[] = {[23] = 5};
/* 省略长度: 从最大指示符推出 24 */
```

</div>

- C99 的==指定初始化式==: `[下标] = 值`, 只初始化想改的元素

- 括号中的数字叫==指示符==, 取值 0 ~ n-1

- 省略长度时, 编译器从==最大指示符==推出长度

</div>

</div>

<!-- slide data-notes="" -->


#####

---

<div class="bottom20"></div>

<hr class="width50 center">

## 未完待续

---


