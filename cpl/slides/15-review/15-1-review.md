---
password: "***REMOVED***"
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

- 重点与易错点串讲

- 考试形式与评分

- 模拟练习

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
| 计算 | 表达式、运算符 | 第 2 周 |
| 批量与分支 | for、一维数组、if/switch | 第 3 周 |
| 重复处理 | while/do、嵌套循环 | 第 4 周 |
| 批量处理 | 二维数组、排序与查找 | 第 5 周 |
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


##### 易错点串讲 (1): 类型与运算

---

- ==整数除法==: `7 / 2` = ==3== 不是 3.5; `7.0 / 2` 才是 3.5

- ==溢出不报错==: 有符号整数溢出是==未定义行为==，结果不可预测 (`unsigned` 才保证"绕回")——不要依赖溢出后的值

- ==类型转换==: `double` 赋给 `int` 会截断 (3.9 → 3); `(double) a / b` 才能保住小数

- ==自增优先级==: `*p++` 是 `*(p++)`; `++i + j++` 这种表达式==不要写==

- ==浮点比较==: `a == 0.1` 往往不成立, 用 `fabs(a - 0.1) < 1e-9`

---


<!-- slide data-notes="" -->


##### 易错点串讲 (2): 控制与函数

---

- `if (a = 1)` 是==赋值==不是比较——要写 `==`; 编译器可能只给个警告

- `switch` 漏写 `break` 会"穿透"到下一个 case

- 循环三要素: ==初值、条件、更新==——少一个就是死循环或无循环

- 数组下标从 ==0== 开始, `a[n]` 是第 n+1 个 (越界了!)

- 函数==值传递==: 想改实参必须传==指针== (`swap(int *, int *)`)

- 递归两要素: ==基准情形== + 每次调用规模变小

---


<!-- slide data-notes="" -->


##### 易错点串讲 (3): 指针与内存

---

- 指针 = ==地址==; `&` 取地址, `*` 解引用, 两者互逆

- `a[i]` ==等价于== `*(a + i)`; 数组名就是首元素地址

- 指针算术按==元素==走: `p + 1` 地址加 `sizeof(*p)` 字节

- 野指针: 未初始化的指针==不能解引用==; `free` 之后要把指针置 NULL

- `malloc` 必须配 `free`; 忘了 free 就是==内存泄漏==

- 字符串: `strcpy` / `strcat` ==不检查长度==, 目标数组要够大; 比较用 `strcmp` 不是 `==`

<svg viewBox="0 0 400 140" width="800" height="280" style="max-width:100%;height:auto;display:block;margin:0 auto -8px;flex-shrink:0;" role="img" aria-label="程序内存布局">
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

- 结构体可以==整体赋值== (`p1 = p2`), 但==不能用判等运算符比较== (`p1 == p2` 不合法)

- 结构体指针用 ==`->`== 访问成员: `p->x` 等价于 `(*p).x`

- 文件: `fopen` 后必须检查返回值是否为 `NULL`; 用完 `fclose`

- `fgetc` 返回 `int` (用与 `EOF` 比较判断结束); `fgets` 返回 `char *` (用与 `NULL` 比较)——都不要靠 `feof` 预判

- 多文件: 函数原型和类型定义放 ==.h==, 实现放 ==.c==, 头文件加保护宏

---


<!-- slide data-notes="" -->##### 易错点串讲 (5): 链表与递归

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.8em;line-height:1.55;">

<div style="flex:1;">

==链表四件套== (笔试高频)

- 结点: `struct node { int value; struct node *next; };`

- ==头插==: `new_node->next = first; first = new_node;` (空链表也成立)

- ==删除==: 先找到 `cur` 与 `prev`; `n` 不存在时 `cur == NULL` ==必须先返回==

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

</div>

</div>

<!-- slide data-notes="" -->


##### 考试形式与评分

---

==总评构成==: 平时 20% (课堂实操 + OJ) + 期末项目 20% + 闭卷机试 60%

==闭卷机试== (60%)

- 形式: 在线、限时、闭卷, 现场写程序并提交评测

- 考核内容: 语法基础 + 算法设计 + 智能应用

- 评分维度: ==代码正确性==、==时间复杂度==、==内存效率==

<span class="blue">:fa-lightbulb-o:</span> 备考建议:

- 每周 OJ 的题过一遍, 尤其是做错过的

- 手写几个"经典小程序": 排序、查找、字符串处理、链表插入删除

- 牢记前面第 3-6 页的==易错点清单==——机试最常见的失分点

---


<!-- slide data-notes="" -->


##### 模拟练习

---

==课堂限时练习== (20 分钟, 必做第 1 题, 选做第 2 或第 3 题):

1. 输入一行字符串 (≤100 字符, 可含空格), 统计其中大写字母、小写字母、数字、其他字符的个数

2. 输入 n 个整数存入数组, 用指针实现: 输出最大值及其下标 (重复取第一次)。样例: 输入 `5`、`3 9 1 9 2` → `max=9 index=1`

3. 定义结构体 `struct Student { char name[20]; int score; };`。输入 5 个学生, 按成绩从高到低排序输出 (并列时保持输入顺序)

提示: 每题先想==输入 → 处理 → 输出==, 再想需要哪些==循环/判断/数组==

---


<!-- slide data-notes="" -->

##### 一学期的旅程

---

从第一个 Hello World 到今天的项目:

```text
第1周  入门、变量与输入输出        →  让程序跑起来
第2周  类型、表达式与运算符        →  数据进得来、算得对
第3周  for、一维数组与选择结构     →  批量数据与分支判断
第4周  循环结构                    →  程序会"重复"
第5周  二维数组、排序与查找        →  处理批量数据
第6周  函数                        →  会分解、会复用
第7周  递归与结构体基础            →  调用栈与数据打包
第8周  指针与数组                  →  触及内存
第9周  动态内存与字符串            →  运行时内存与文本处理
第10周 指针数组与函数指针          →  更灵活的数据与函数
第11周 结构体进阶：枚举、联合与布局 →  组织复杂数据
第12周 链表                        →  结点与链接
第13周 文件操作                    →  数据能保存
第14周 多文件组织                  →  代码能分工、能构建
第15周 总复习与答疑                →  回顾与巩固
```

<span class="blue">:fa-lightbulb-o:</span> 这门课学的不是"背语法", 而是==用计算思维解决问题==的能力——它会陪你走很远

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


