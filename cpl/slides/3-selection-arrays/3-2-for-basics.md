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
<style>.reveal pre code{max-height:none!important}</style>

# 智能程序设计（C语言）

<hr class="width50 center">

## 循环结构：for 语句基础

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)



<!-- slide data-notes="" -->

##### 提纲

---

<style>.reveal pre code{max-height:none!important}</style>

<div style="font-size:0.95em;line-height:1.5;text-align:left;margin-left:1.4rem;">

- for 语句: 一般形式与表达式作用

- for 语句常见用法与浮点循环陷阱

- C99 的 for 语句: 声明变量与作用域

- 逗号运算符与多变量声明

</div>

<!-- slide data-notes="" -->
##### for 语句（一般形式）

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.2;font-size:0.7em;">

`for` 特别适合==次数已知==的循环 ("重复 n 次"型), 一般形式:

```C
for (表达式1; 表达式2; 表达式3) 语句
```

```C{.line-numbers}
#include <stdio.h>
int main(void) {
    int i;
    for (i = 10; i > 0; i--) {
        printf("%d\n", i);
    }
    printf("发射!\n");
    return 0;
}
```

</div>

<div style="flex:1;">

三个表达式各司其职:

- 表达式1: ==初始化==——只在循环开始前执行一次

- 表达式2: ==条件==——非零就继续, 为零结束

- 表达式3: ==递增/递减==——每轮最后执行

三件事排在一行, 起点、终点、步长一目了然——这就是 for 的==主场==

</div>

</div>

---<!-- slide data-notes="" -->
##### for 语句（表达式的作用）

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.05;">

表达式1 和表达式3 都是==语句==, 它们的==值==无关紧要——起作用的是==副作用== (赋值、自增自减)

所以表达式3 ==不一定非要是 `i++`/`i--`==——步长 2 也行 (如右):

<span class="blue">:fa-weixin:</span> 表达式3 写 `i--` 还是 `--i` 结果一样 (只看副作用, 不看值); 但在复杂表达式里二者不同——之前讲过

</div>

<div style="flex:1;font-size:0.72em;">

```C
/* 求 2+4+6+...+n 的偶数和 */
#include <stdio.h>
int main(void) {
    int n = 100, sum = 0;
    int i;
    for (i = 2; i <= n; i += 2) {
        sum += i;
    }
    printf("偶数和 = %d\n", sum);
    return 0;
}
```

</div>

</div>

---<!-- slide data-notes="" -->
##### for语句常见用法

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.15;font-size:0.62em;">

`for` 最适合==向上计数==或==向下计数==, 四种常见写法:

```C{.line-numbers}
/* 从0到n-1, 共n次 */  for (i = 0; i < n; i++)
                           printf("%d ", i);
/* 从1到n, 共n次 */    for (i = 1; i <= n; i++)
                           printf("%d ", i);
/* 从n-1倒数到0 */     for (i = n - 1; i >= 0; i--)
                           printf("%d ", i);
/* 从n倒数到1 */       for (i = n; i > 0; i--)
                           printf("%d ", i);
```

输出依次为 `0 1 2 …`、`1 2 3 …`、`n-1 … 0`、`n … 1`

</div>

<div style="flex:1;">

常见的 for 错误:

- ==方向写反==: 向上计数用 `<`/`<=`, 向下计数用 `>`/`>=`——把 `>` 写成 `<` 方向就反了

- ==把比较符写成 `==`==: 初始值就不成立, 循环体一次都不执行

- ==差一错误== (off-by-one): 把 `i < n` 写成 `i <= n` 会多循环一次

</div>

</div>

---<!-- slide data-notes="" -->
##### 演示: 浮点计数循环的陷阱

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.05;font-size:0.7em;">

```C
#include <stdio.h>
int main(void) {
    int i;
    double x;
    for (i = 0, x = 0.0; i <= 10; i++, x += 0.1) {
        printf("%2d 次累加后: %.17f\n", i, x);
    }
    return 0;
}
```

</div>

<div style="flex:1;">

运行结果 (节选): 

```
 1 次累加后: 0.10000000000000001
 2 次累加后: 0.20000000000000001
 3 次累加后: 0.30000000000000004
...
10 次累加后: 0.99999999999999989
```

</div>

</div>

- `0.1` 在二进制里是无限循环小数 (之前讲过), 累加 ==10 次并不是 1.0==

- 若用 ==`for (x = 0.0; x != 1.0; x += 0.1)`==: 第 10 次后 `x` 并不等于 `1.0`, 循环==停不下来== (或次数不对)

- 教训: ==不要用浮点数计数/判等==; 循环次数用整数控制、浮点只参与运算; 比较浮点用 `x < 1.0` 而不是 `x != 1.0`

---<!-- slide data-notes="" -->
##### C99中的for语句 (声明循环变量)

---

<div style="display:flex;align-items:flex-start;gap:24px;" class="split-rule">

<div style="flex:1.2;font-size:0.7em;">

<div class="col-label">代码</div>


C99 里, for 的表达式1 可以换成==声明==——循环变量直接在 for 里声明:

```C{.line-numbers}
#include <stdio.h>
int main(void) {
    int n = 100, sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += i;
    }
    printf("1+...+%d = %d\n", n, sum);
    return 0;
}
```

</div>

<div style="flex:1;">

<div class="col-label">要点</div>


- 变量 `i` 不用提前声明, 在 for 里==声明即用==

- 运行结果: `1+...+100 = 5050`

- 好处: 循环变量成了循环的"私有变量", 外面看不见也改不了

</div>

</div>

---


<!-- slide data-notes="" -->


##### C99中的for语句 (作用域)

---

<div style="display:flex;align-items:flex-start;gap:24px;" class="split-rule">

<div style="flex:1.2;font-size:0.7em;">

<div class="col-label">代码</div>


循环内声明的变量==出了循环就用不了==:

```C{.line-numbers}
#include <stdio.h>
int main(void) {
    int n = 100, sum = 0;
    for (int i = 1; i <= n; i++) {
        sum += i;
    }
    /* printf("%d", i);  编译错误: i 出了循环不可见 */
    printf("1+...+%d = %d\n", n, sum);
    return 0;
}
```

</div>

<div style="flex:1;">

<div class="col-label">要点</div>


- 变量 `i` 的作用域==只在循环内==——循环结束后访问会编译报错 (把注释打开试试)

- 如果要循环结束后==还要用==这个变量, 就只能在循环外声明

- 多数情况下 for 自管循环变量更方便、可读性更好

</div>

</div>

---


<!-- slide data-notes="" -->


##### 逗号运算符

---

`for` 需要两个初始化表达式或一次递增多个变量时, 可用==逗号表达式==作第一或第三个表达式, 形式为:

```C
表达式1, 表达式2
```

- 首先计算表达式1并且丢弃计算出的值
- 然后计算表达式2, 并把它的值作为整个表达式的值

<span class="blue">:fa-weixin:</span> 逗号运算符的优先级==低于==所有其他运算符, 结合方向为左结合

例子: 

```C
i = 1, j = 2, k = i + j   /* (i=1), (j=2), (k=i+j) */
```

---

<!-- slide data-notes="" -->


##### C99中的for语句 (多变量声明)

---

<div style="display:flex;align-items:flex-start;gap:24px;" class="split-rule">

<div style="flex:1.2;font-size:0.7em;">

<div class="col-label">代码</div>


for 可以一次声明多个变量 (类型相同), 用逗号分隔:

```C{.line-numbers}
#include <stdio.h>
int main(void) {
    int n = 5, sum = 0;
    for (int i = 1, j = 1; i <= n; i++, j += 2) {
        sum += j;
    }
    printf("前 %d 个奇数之和 = %d\n", n, sum);
    return 0;
}
```

</div>

<div style="flex:1;">

<div class="col-label">要点</div>


- 两个变量 `i`、`j` 都在表达式 1 声明, 表达式 3 同时递增 (`i++`、`j += 2`)

- 运行结果: `前 5 个奇数之和 = 25` (1+3+5+7+9)

- 表达式3 的 `i++, j += 2` 正是==刚讲的逗号运算符==——概念立刻兑现

- 常见场景: 一个循环里需要==两个同步变化的变量== (计数的 + 参与的)

</div>

</div>

---<!-- slide data-notes="" -->

#####

---

<div class="bottom20"></div>

<hr class="width50 center">

## 未完待续

---
