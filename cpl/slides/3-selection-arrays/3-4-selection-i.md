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

## 选择结构 (上)

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)



<!-- slide data-notes="" -->

##### 提纲

---

- 结构化算法与三种基本结构

- if 语句、else 子句与复合语句

- 关系、判等与逻辑运算

- if 的嵌套与范围判断

- 任务: 判断闰年、三个数排序

- 演示: min、闰年、三角形、奇偶判断

- 课堂习题与小测

---


<!-- slide data-notes="" -->

##### 结构化算法与三种基本结构

---

<div style="display:flex;align-items:flex-start;gap:22px;">

<div style="flex:1;font-size:0.95em;line-height:1.75;">

<p>==结构化程序设计==: 任何程序都可以只用 ==顺序==、==选择==、==循环== 三种基本结构组合而成 (自顶向下、逐步细化)</p>

<ul>
<li>==顺序==: 语句一条接一条执行</li>
<li>==选择==: 根据条件决定走哪条分支 (<code>if</code> / <code>switch</code>)</li>
<li>==循环==: 重复执行一段语句 (<code>while</code> / <code>do</code> / <code>for</code>)</li>
</ul>

<p><span class="blue">:fa-lightbulb-o:</span> 本节学习 ==选择== 结构——让程序会"判断"; 三种结构后面都会用到</p>

</div>

<div style="flex:0 0 auto;">
<svg viewBox="0 0 300 545" style="width:300px;height:560px;display:block;" xmlns="http://www.w3.org/2000/svg">
  <defs>
    <marker id="ar4g" markerWidth="8" markerHeight="8" refX="6.5" refY="4" orient="auto"><path d="M0,0 L8,4 L0,8 Z" fill="#586e75"/></marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">

    <text x="150" y="22" font-size="20" font-weight="700" fill="#268bd2" text-anchor="middle">顺序</text>
    <rect x="70" y="34" width="160" height="32" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.6"/>
    <text x="150" y="56" font-size="16" fill="#073642" text-anchor="middle">语句 1</text>
    <line x1="150" y1="66" x2="150" y2="78" stroke="#586e75" stroke-width="2" marker-end="url(#ar4g)"/>
    <rect x="70" y="80" width="160" height="32" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.6"/>
    <text x="150" y="102" font-size="16" fill="#073642" text-anchor="middle">语句 2</text>
    <line x1="150" y1="112" x2="150" y2="124" stroke="#586e75" stroke-width="2" marker-end="url(#ar4g)"/>
    <rect x="70" y="126" width="160" height="32" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.6"/>
    <text x="150" y="148" font-size="16" fill="#073642" text-anchor="middle">语句 3</text>

    <text x="150" y="196" font-size="20" font-weight="700" fill="#268bd2" text-anchor="middle">选择</text>
    <polygon points="150,212 202,242 150,272 98,242" fill="#fdf6e3" stroke="#b58900" stroke-width="2.2"/>
    <text x="150" y="248" font-size="16" fill="#073642" text-anchor="middle">条件?</text>
    <text x="82" y="266" font-size="14" fill="#859900" text-anchor="middle">真</text>
    <text x="218" y="266" font-size="14" fill="#dc322f" text-anchor="middle">假</text>
    <path d="M98 242 H62 V296" fill="none" stroke="#586e75" stroke-width="2" marker-end="url(#ar4g)"/>
    <path d="M202 242 H238 V296" fill="none" stroke="#586e75" stroke-width="2" marker-end="url(#ar4g)"/>
    <rect x="22" y="298" width="80" height="32" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.6"/>
    <text x="62" y="320" font-size="15" fill="#073642" text-anchor="middle">语句 A</text>
    <rect x="198" y="298" width="80" height="32" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.6"/>
    <text x="238" y="320" font-size="15" fill="#073642" text-anchor="middle">语句 B</text>
    <path d="M62 330 V344 H150 M238 330 V344 H150" fill="none" stroke="#93a1a1" stroke-width="1.8"/>
    <line x1="150" y1="344" x2="150" y2="360" stroke="#586e75" stroke-width="2" marker-end="url(#ar4g)"/>
    <text x="150" y="380" font-size="15" fill="#586e75" text-anchor="middle">后续语句</text>

    <text x="150" y="424" font-size="20" font-weight="700" fill="#268bd2" text-anchor="middle">循环</text>
    <polygon points="150,440 202,470 150,500 98,470" fill="#fdf6e3" stroke="#b58900" stroke-width="2.2"/>
    <text x="150" y="476" font-size="16" fill="#073642" text-anchor="middle">条件?</text>
    <line x1="150" y1="500" x2="150" y2="514" stroke="#586e75" stroke-width="2" marker-end="url(#ar4g)"/>
    <text x="164" y="512" font-size="14" fill="#859900">真</text>
    <rect x="80" y="516" width="140" height="28" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.6"/>
    <text x="150" y="536" font-size="15" fill="#073642" text-anchor="middle">循环体</text>
    <path d="M80 530 H44 V470 H94" fill="none" stroke="#859900" stroke-width="2" stroke-dasharray="5 3" marker-end="url(#ar4g)"/>
    <text x="30" y="458" font-size="13" fill="#859900" text-anchor="middle">重复</text>
  </g>
</svg>
</div>

</div>

---

<!-- slide data-notes="" -->

##### 选择语句

---

到目前为止, 我们已经写过了返回语句和表达式语句。==C 语言==其余的大部分语句: 

- ==选择语句==: `if` 和 `switch` (本节讲 `if`)

- ==循环语句==: `while`、`do` 和 `for`

- ==跳转语句==: `break`、`continue`、`goto` (`return` 也属于这一类)

- ==其他语句==: 复合语句 `{ }` 和空语句 `;`

---
<!-- slide data-notes="" -->

##### if语句与else子句

---

<style>.tight5 pre code { font-size: 16px !important; line-height: 1.15 !important; }</style>

<div class="tight5" style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1;">

==if 语句==的形式: `if (表达式) 语句`

- 表达式非零 (真) → 执行语句; 为零 (假) → 跳过语句

- <span class="yellow">:fa-weixin:</span> 表达式两边的==圆括号是必须的==——它是 `if` 语句的组成部分

<div style="font-size:0.72em;">

```C{.line-numbers}
/* 之前的猜数字游戏 */
if (guess == reward) {
    printf("恭喜, 猜对了!\n");
}
```

</div>

</div>

<div style="flex:1.15;">

`if` 语句可以带一个 ==`else`== 子句: `if (表达式) 语句 else 语句`

- 表达式值为 `0` → 执行 `else` 后面的语句; 非零 → 执行 `if` 后面的语句

- 内部语句短时, 可以==写成一行==

- `if`/`else` 各控制==一条==语句; 要控制多条, 记得用复合语句 `{ }` (下一页)

<div style="font-size:0.62em;">

```C{.line-numbers}
if (i > j) {
  max = i;
} else {
  max = j;
}
```

```C{.line-numbers}
if (i > j) max = i; else max = j;
```

</div>

</div>

</div>

<!-- slide data-notes="" -->

##### 复合语句

---

<style>.tight6 pre code { font-size: 16px !important; line-height: 1.15 !important; }</style>

<div class="tight6" style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.1;">

`if` 的模板里 statement 是==单数==: `if (表达式) 语句`

要控制==多条==语句, 用==复合语句==把多条包成"一条": `{ 语句1 语句2 … }`

- 大括号让编译器把一组语句==当作一条语句==

- 内部语句照常带分号; ==复合语句本身没有分号==

<div style="font-size:0.72em;">

```C
/* 交换两个数: 三条语句包成一条 */
{ t = a; a = b; b = t; }
```

```C
{
  t = a;
  a = b;
  b = t;
}
```

</div>

</div>

<div style="flex:1;">

<div style="font-size:0.72em;">

```C
/* 若 a 比 b 大就交换 */
if (a > b) {
    int t = a;
    a = b;
    b = t;
}
```

</div>

- 条件成立时, 大括号里的==三条语句都执行==; 不加大括号只会执行第一条

- 即使只有一条语句也建议加: 以后往 `if`/`else` 里加语句不用补大括号, 也避免"缩进对齐了、逻辑没对齐"

- 复合语句也用在循环等其他"只接受一条语句"的地方

</div>

</div>

---
<!-- slide data-notes="" -->


##### 逻辑表达式

---

`C` 里"判断真假"的表达式就是==逻辑表达式==——把两个值做比较, 结果是一个整数:

- 成立 → ==`1`== (真); 不成立 → ==`0`== (假)

许多编程语言有专门的"布尔类型"; ==C 没有==——真假就是普通整数 `0` 和 `1`

<div class="fullborder">

| 表达式 | 值 | 说明 |
| :-- | :-- | :-- |
| `10 < 11` | `1` | 10 确实小于 11 |
| `11 < 10` | `0` | 不成立 |
| `1 < 2.5` | `1` | 整数和浮点数可以混合比较 |
| `5.6 < 4` | `0` | 不成立 |

</div>

- 逻辑表达式==可以用在任何需要值的地方==: 打印、赋值、参与运算都可以——`i < j` 就是一个"值为 `0` 或 `1`"的普通表达式

---

<!-- slide data-notes="" -->

##### 关系运算符

---

<style>.tight8 table { margin: 1rem auto; } .tight8 ul>li>p { margin: 0.7rem 2rem; }</style>

<div class="tight8" style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1;">

==关系运算符== 用来比较两个值的大小: 

<div class="threelines column1-border-left-solid column1-border-right-solid column2-border-right-solid head-highlight-1 tr-hover">

| 符号 | 含义 |
| :-- | :-- |
| `<` | 小于 |
| `>` | 大于 |
| `<=`| 小于或等于 |
| `>=`| 大于或等于 |

</div>

- 比较的结果是整数 `0` (==假==) 或 `1` (==真==)

- 可以比较整数、浮点数, 也允许==混合比较== (`1 < 2.5` 成立)

- 优先级==低于==算术运算符: `i + j < k - 1` 表示 `(i + j) < (k - 1)`

- 关系运算符是==左结合==的

</div>

<div style="flex:1.1;">

`i < j < k` 看起来像"判断 `j` 是否在 `i` 和 `k` 之间", 语法上==合法==——但==不是那个意思==: 

```C
(i < j) < k
```

`<` 是==左结合==的: 先算 `i < j` 得 `0` 或 `1`, 再拿结果和 `k` 比

- 例: `i = 5, j = 1, k = 2`——数学上 `5 < 1` 已不成立, 应判假; 而 C 算 `(5 < 1) < 2` → `0 < 2` → `1`, ==判了真==

<span class="yellow">:fa-weixin:</span> 正确写法: `i < j && j < k` (逻辑与, 后面讲)

</div>

</div>

---
<!-- slide data-notes="" -->

##### 判等运算符

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1;">

==判等运算符== 判断两个值是否相等: 

<div class="threelines column1-border-left-solid column1-border-right-solid column2-border-right-solid head-highlight-1 tr-hover">

| 符号  | 含义   |
| :--  | :--    |
| `==` | 等于   |
| `!=` | 不等于 |

</div>

</div>

<div style="flex:1;">

- 结果同样是 `0` (==假==) 或 `1` (==真==), 左结合

- 优先级==低于==关系运算符: `i < j == j < k` 要先算两边的比较, 再判相等

- 即: `(i < j) == (j < k)`

<span class="yellow">:fa-weixin:</span> ==判等== `==` 与 ==赋值== `=` 极易混淆——下一页演示后果

</div>

</div>

---
<!-- slide data-notes="" -->

##### 演示: if (x = 5) 的经典 bug

---

<div style="display:flex;align-items:flex-start;gap:24px;" class="split-rule">

<div style="flex:1.25;font-size:0.7em;">

<div class="col-label">代码</div>


```C{.line-numbers}
#include <stdio.h>

int main(void) {
    int x = 0;
    /* 本意是 x == 5, 少打了一个 = */
    if (x = 5) {
        printf("x 等于 5\n");
    } else {
        printf("x 不等于 5\n");
    }
    printf("x = %d\n", x);
    return 0;
}
```

```
x 等于 5
x = 5
```

</div>

<div style="flex:1;">

<div class="col-label">要点</div>


- `x = 5` 是==赋值表达式==, 它的值就是 `5` (非零 → ==真==), 条件永远成立

- 更糟的是 `x` 被==悄悄改成了 5==——bug 静默发生, 编译器通常不报错 (开 `-Wall` 会警告)

- ==防御写法==: 把常量放左边 `if (5 == x)`——写错成 `5 = x` 时编译器直接报错 (不能给常量赋值)

</div>

</div>

---
<!-- slide data-notes="" -->

##### 逻辑运算符: 运算与优先级

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1;">

==逻辑运算符== 把简单判断组合成复杂判断: 

<div class="threelines column1-border-left-solid column1-border-right-solid column2-border-right-solid head-highlight-1 tr-hover">

| 符号 | 含义 |
| :-- | :-- |
| `!` | 逻辑非 (一元) |
| `&&` | 逻辑与 (二元) |
| `||` | 逻辑或 (二元) |

</div>

- ==任何非零值都算真==, `0` 算假; 结果也是 `0` 或 `1`

- `!表达式`: 表达式为 `0` 时结果为 `1` (取反)

- `表达式1 && 表达式2`: ==两个都不为零==才得 `1`

- `表达式1 || 表达式2`: ==任意一个不为零==就得 `1`

</div>

<div style="flex:1;">

优先级小结: `!` 与一元正负同级; `&&`、`||` ==低于==关系/判等; `&&` 高于 `||`

- `i < j && k == m` 表示先算两边的比较, 再做逻辑与

- 即: `(i < j) && (k == m)`

- `!` 右结合; `&&`、`||` 左结合

<span class="blue">:fa-lightbulb-o:</span> 拿不准优先级就==加括号==——可读性优先

</div>

</div>

---
<!-- slide data-notes="" -->

##### 逻辑运算符: 短路求值

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.1;">

==&&== 和 ==||== 会进行 =="短路"== 计算: 先算左操作数, 若结果已经能定, ==右边就不算了==

```C
(i != 0) && (j / i > 0)
```

- 若 `i` 为 `0`: 左边已为假, 整个 `&&` 必定为假 → 右边的 `j / i` ==不会计算==, 避免了除零

- 若 `i` 不为 `0`: 才轮到右边——这正是"==先判除数非零, 再做除法=="的安全写法

</div>

<div style="flex:1;">

因为短路, 表达式里的==副作用可能根本不发生==: `i > 0 && ++j > 0`

- 若 `i > 0` 为假, `++j` 不会执行, `j` 也不自增

- 对 `||` 同理: 左边为真时, 右边整个跳过

<span class="yellow">:fa-weixin:</span> 必须执行的赋值或自增, 不要写在 `&&`、`||` 的右边

</div>

</div>

---
<!-- slide data-notes="" -->

##### if语句: 范围判断

---

`if` 常用于==范围判断==。判断 `i` 满足 $0 \leq i < n$:

```C
if (0 <= i && i < n) { … }
```

判断相反条件 (`i` 超出范围): 

```C
if (i < 0 || i >= n) { … }
```

- 数学上的"连写" `0 <= i < n` 在 C 里==是错的== (连比较陷阱, 前面刚讲过)——必须用 `&&` 把两个条件连起来

<span class="blue">:fa-lightbulb-o:</span> 范围判断是 if 的==最高频用法==: 检查下标、成绩、温度……都长这样

---

<!-- slide data-notes="" -->


##### else子句: 嵌套 if

---

回到 `else` 子句: 前面的例子都只有一层判断, 但 ==`if` 里面还可以再嵌一个 `if`==——判断里还有判断时, 就出现了嵌套

<style>.tight14 > div:last-child { font-size: 0.9em; } .tight14 ul>li>p { margin: 0.45rem 2rem; }</style>

<div class="tight14 split-rule" style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1;font-size:0.6em;">

<div class="col-label">缩进版（不用大括号）</div>

```C{.line-numbers}
if (i > j) {
  if (i > k) {
    max = i;
  } else {
    max = k;
  }
} else if (j > k) {
  max = j;
} else {
  max = k;
}
```

</div>

<div style="flex:1;font-size:0.6em;">

<div class="col-label">大括号版（层次清晰）</div>

```C{.line-numbers}
if (i > j) {
  if (i > k) {
    max = i;
  } else {
    max = k;
  }
} else {
  if (j > k) {
    max = j;
  } else {
    max = k;
  }
}
```

</div>

<div style="flex:1;">

<div class="col-label">要点</div>

`if` 语句嵌套在另一个 `if` 里==很普遍==

- 左右两种写法==功能完全一样==

- 靠缩进对齐 `else` 能帮助辨别层次, 但容易写错

- ==大括号==让层次一目了然, 是更稳妥的习惯

- 大括号还便于修改: 以后加语句不用补括号; 也能避免"缩进对齐了、逻辑没对齐" (后面的悬空 `else` 就是典型)

</div>

</div>

<!-- slide data-notes="" -->##### 任务 1: 判断闰年

---

<div style="font-size:1.0em;line-height:1.75;">

==任务==: 输入一个年份, 判断它是不是闰年

样例:

```
请输入年份: 2024
2024 是闰年
```

==提示==:

- 闰年规则: 能被 4 整除且不能被 100 整除, 或者能被 400 整除

- 用 `%` 判断整除, 用 `&&`、`||` 把三个条件组合起来

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/3-selection-arrays/code/selection/task-leap-year.c" style="display:inline-block;margin-top:8px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 task-leap-year.c (骨架)</a>

</div>

---

<!-- slide data-notes="" -->##### 任务 1: 参考代码与要点

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.15;font-size:0.6em;">

```C{.line-numbers}
/* leap.c: 判断闰年 */
#include <stdio.h>
int main(void) {
  int year;
  printf("请输入年份: "); scanf("%d", &year);

  int leap = (year % 4 == 0 && year % 100 != 0)
             || year % 400 == 0;

  if (leap) {
    printf("%d 是闰年\n", year);
  } else {
    printf("%d 不是闰年\n", year);
  }
  return 0;
}
```

</div>

<div style="flex:1;font-size:0.9em;line-height:1.7;">

- `year % 4 == 0`: 余数为 0 就是==能整除==

- `&&` 的优先级==高于== `||`, 括号让前两个条件先组合

- `!=` 是==判不等==, 不是赋值 `=`

- `leap` 是 ==0/1 标志变量==; `if (leap)` 等价于 `if (leap != 0)`

- 测试: `2024` → 闰年, `1900` → 不是, `2000` → 闰年

</div>

</div>

---

<!-- slide data-notes="" -->##### 任务 2: 三个数排序

---

<div style="font-size:1.0em;line-height:1.75;">

==任务==: 输入三个整数, 按从小到大的顺序输出

样例:

```
请输入三个整数: 8 3 5
排序结果: 3 5 8
```

==提示==:

- 先把最小的换到 `a`, 再把 `b`、`c` 排好

- 交换两个变量要借助临时变量 `t`: `t = a; a = b; b = t;`

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/3-selection-arrays/code/selection/task-sort3.c" style="display:inline-block;margin-top:8px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 task-sort3.c (骨架)</a>

</div>

---

<!-- slide data-notes="" -->##### 任务 2: 参考代码与要点

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.15;font-size:0.6em;">

```C{.line-numbers}
/* sort3.c: 三个数排序 */
#include <stdio.h>

int main(void) {
  int a, b, c, t;
  printf("请输入三个整数: ");
  scanf("%d%d%d", &a, &b, &c);

  if (a > b) { t = a; a = b; b = t; }
  if (a > c) { t = a; a = c; c = t; }
  if (b > c) { t = b; b = c; c = t; }

  printf("排序结果: %d %d %d\n", a, b, c);
  return 0;
}
```

</div>

<div style="flex:1;font-size:0.9em;line-height:1.7;">

- 三次交换: 前两次让 `a` 成为==三者最小==, 第三次只需排 `b`、`c`

- 交换必须借助临时变量 `t`; 直接 `a = b; b = a;` 会把 `a` 的值==覆盖丢失==

- 每条 `if` 后面的==复合语句==把三条交换语句包成一条

- 不需要嵌套: 三个单分支 `if` 依次执行, 结果一定有序

- 测试: `8 3 5` → `3 5 8`; `1 2 3` 已有序; `3 3 1` 有重复也能排

</div>

</div>

---
<!-- slide data-notes="" -->


##### 演示: min of two

---

<div style="display:flex;align-items:flex-start;gap:24px;" class="split-rule">

<div style="flex:1.3;">

<div class="col-label">代码</div>


==现场演示==: 输入两个整数, 输出其中较小的一个

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/3-selection-arrays/code/selection/skeleton.c" style="display:inline-block;margin:4px 0 0;padding:3px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.75em;text-decoration:none;">⚡ 打开 skeleton.c</a>

```C
#include <stdio.h>

int main() {
    int a = 0;
    int b = 0;
    scanf("%d%d", &a, &b);
    int min = 0;
    if (a < b) {
        min = a;
    } else {
        min = b;
    }

    printf("min(%d, %d) = %d", a, b, min);
}
```

</div>

<div style="flex:1;">

<div class="col-label">要点</div>


- `min` 先取 `a`, 若 `b` 更小再换成 `b`——"==先假设, 再修正=="的常用思路

- 输入 `5 3` → `min(5, 3) = 3`

- if/else 各控制一条语句, 花括号可省略; 但养成==加花括号==的习惯更安全

</div>

</div>

---


<!-- slide data-notes="" -->


##### 演示: min of three (嵌套版)

---

<div style="display:flex;align-items:flex-start;gap:24px;" class="split-rule">

<div style="flex:1.45;">

<div class="col-label">代码</div>


==现场演示==: 输入三个整数, 输出其中最小的一个

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/3-selection-arrays/code/selection/skeleton.c" style="display:inline-block;margin:4px 0 0;padding:3px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.75em;text-decoration:none;">⚡ 打开 skeleton.c</a>

<style>.longcode pre code { max-height: none !important; font-size: 14px !important; line-height: 1.15 !important; }</style>

<div class="longcode">

```C
#include <stdio.h>

int main() {
    int a = 0;
    int b = 0;
    int c = 0;
    scanf("%d%d%d", &a, &b, &c);
    int min = 0;
    if (a < b) {
        if (a < c) {
            min = a;
        } else {
            min = c;
        }
    } else {
        if (b < c) {
            min = b;
        } else {
            min = c;
        }
    }
    printf("min(%d, %d, %d) = %d", a, b, c, min);
    return 0;
}
```

</div>

</div>

<div style="flex:1;">

<div class="col-label">要点</div>


- 外层 `if (a < b)` 决定先排除谁, 内层再和 `c` 比——==嵌套 if/else== 的经典结构

- 输入 `8 3 5` → `min(8, 3, 5) = 3`

- 三层结构看起来复杂, 但每一层都只是==二选一==

</div>

</div>

<!-- slide data-notes="" -->


##### 演示: min of three (单分支版)

---

写完了? ==还有另一种写法==——不用嵌套; 延续 min of two 的"==先假设, 再修正==": `min` 先取 `a`, 然后逐个比较替换

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/3-selection-arrays/code/selection/skeleton.c" style="display:inline-block;align-self:flex-start;margin:4px 0 10px;padding:3px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.75em;text-decoration:none;">⚡ 打开 skeleton.c</a>

<div style="display:flex;align-items:flex-start;gap:24px;" class="split-rule">

<div style="flex:1.2;">

<div class="col-label">代码</div>


```C
#include <stdio.h>

int main(void) {
    int a = 0, b = 0, c = 0;
    scanf("%d%d%d", &a, &b, &c);
    int min = a;              /* 先假设 a 最小 */
    if (b < min) {
      min = b;
    }
    if (c < min) {
      min = c;
    }
    printf("min(%d, %d, %d) = %d", a, b, c, min);
    return 0;
}
```

</div>

<div style="flex:1;">

<div class="col-label">要点</div>


- 三个 `if` 都是==单分支==——if 不配 else 也合法

- 输入 `8 3 5` → `min(8, 3, 5) = 3` (先 3 换掉 8, 5 不动)

- "先假设, 再修正"的思路==学数组后会大放异彩== (循环里不断更新最小值)

</div>

</div>

---

<!-- slide data-notes="" -->


##### 演示: 闰年判断

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1;">

==现场演示==: 输入年份, 判断是否为闰年

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/3-selection-arrays/code/selection/skeleton.c" style="display:inline-block;margin:4px 0 0;padding:3px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.75em;text-decoration:none;">⚡ 打开 skeleton.c</a>

闰年规则: ==能被 4 整除且不能被 100 整除, 或能被 400 整除== (2024 是闰年, 1900 不是, 2000 是)

<span class="yellow">:fa-weixin:</span> 对照流程图写代码

</div>

<div style="flex:1.2;">

<div class="top-2">
  <img src="../img/leap-year-flowchart.png" width=520px>
</div>

</div>

</div>

---



<!-- slide data-notes="" -->


##### 演示: 闰年判断 (参考代码)

---

<div style="display:flex;align-items:flex-start;gap:24px;" class="split-rule">

<div style="flex:1.4;">

<div class="col-label">代码</div>


<style>.longcode pre code { max-height: none !important; font-size: 14px !important; line-height: 1.15 !important; }</style>

<div class="longcode">

```C
#include <stdio.h>

int main(void) {
    int year = 0;
    scanf("%d", &year);

    int leap = 0; // boolean; indicator; flag
    if (year % 4 == 0) {
        if (year % 100 == 0) {
            if (year % 400 == 0) {
                leap = 1;
            } else {
                leap = 0;
            }
        } else {
            leap = 1;
        }
    } else {
        leap = 0;
    }

    if (leap == 0) {
       printf("%d is a common year\n", year);
    } else {
       printf("%d is a leap year\n", year);
    }
    return 0;
}
```

</div>

</div>

<div style="flex:1;">

<div class="col-label">要点</div>


- 三层嵌套 if/else 对应流程图的==三个判断框==

- `leap` 是==标志变量== (flag/indicator): 先算"是闰年吗"存成 `0`/`1`, 输出时再看标志——"算"和"用"分离, 结构清晰

- 化简版 (一个 `&&`/`||` 复合条件即可实现) 后面 4-2 讲

- 测试: `2024` → leap year; `1900` → common year; `2000` → leap year

</div>

</div>



<!-- slide data-notes="" -->


##### 演示: 三角形判定

---

==现场演示==: 输入三边 `a b c`, 判断能否构成三角形

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/3-selection-arrays/code/selection/skeleton.c" style="display:inline-block;align-self:flex-start;margin:4px 0 0;padding:3px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.75em;text-decoration:none;">⚡ 打开 skeleton.c</a>

规则: ==任意两边之和大于第三边==——三个条件要==同时==成立

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:8px;">

<div style="flex:1.2;">

```C
#include <stdio.h>

int main(void) {
    int a = 0, b = 0, c = 0;
    scanf("%d%d%d", &a, &b, &c);
    if (a + b > c && a + c > b && b + c > a) {
        printf("能构成三角形\n");
    } else {
        printf("不能构成三角形\n");
    }
    return 0;
}
```

</div>

<div style="flex:1;">

==现场边写边讲==: ① 声明 `a b c` + `scanf`; ② 写条件——把三个条件用刚学的 ==`&&`== 连起来; ③ 补 `printf` 两个分支

- 边界: `1 2 3` → 不能 (`1 + 2 > 3` 为假, 相等也不行)

- `&&` 有短路: 第一个条件不成立, 后面就不算了

</div>

</div>

---


<!-- slide data-notes="" -->


##### 演示: 奇偶判断

---

==现场演示==: 输入一个整数, 输出它是奇数还是偶数

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/3-selection-arrays/code/selection/skeleton.c" style="display:inline-block;align-self:flex-start;margin:4px 0 0;padding:3px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.75em;text-decoration:none;">⚡ 打开 skeleton.c</a>

<span class="yellow">:fa-weixin:</span> 提示: 除了 `% 2` 的余数, 之前学的==位运算==也能判断——两种方法都想一想

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:6px;">

<div style="flex:1.2;">

<style>.longcode pre code { max-height: none !important; font-size: 14px !important; line-height: 1.15 !important; }</style>

<div class="longcode">

```C
#include <stdio.h>

int main(void) {
    int n = 0;
    scanf("%d", &n);
    /* 方法一: 取余 */
    if (n % 2 == 0) {
        printf("%d 是偶数\n", n);
    } else {
        printf("%d 是奇数\n", n);
    }

    /* 方法二: 位运算 */
    if ((n & 1) == 0) {
        printf("%d 是偶数\n", n);
    } else {
        printf("%d 是奇数\n", n);
    }
    return 0;
}
```

</div>

</div>

<div style="flex:1;">

==现场边写边讲==: ① 先用刚学的 `%` 写直白版; ② 问: 之前学的==位运算==能不能判?——最低位 `n & 1` 试写一遍

- `n % 2`: 偶数除以 2 余 0——最直白

- `n & 1`: 二进制最低位, 偶数必为 0——位运算的第一次实战

- 两种方法结果相同: 位运算往往==更快==, 但 `% 2` 更易读——先写对、再谈快

</div>

</div>

---
<!-- slide data-notes="" -->


##### 课堂习题

---

两道题, 限时 10 分钟, 答案见讲义: 

1. ==正负判定==: 输入一个整数, 输出"正数 / 负数 / 零"三个分支 (if/else 嵌套)

2. ==水仙花数判定==: 输入一个 3 位整数, 判断是否水仙花数 (各位立方和等于本身, 如 `153 = 1³+5³+3³`)——复习之前的数字拆分

---
<!-- slide data-notes="" -->


##### 课堂小测

---

1. `i < j < k` 能判断 j 是否在 i 和 k 之间吗？正确的写法是什么？

2. `if (i = 0)` 与 `if (i == 0)` 有什么区别？哪个是常见错误？

3. `(i != 0) && (j / i > 0)` 中短路计算起了什么作用？

4. if 语句要控制两条语句时，应该怎么写？



<!-- slide data-notes="" -->


#####

---

<div class="bottom20"></div>

<hr class="width50 center">

## 未完待续

---



