---
gate: practice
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

## 专项训练题（考试风格）

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)

<style>.qslide pre code{font-size:12.5px!important;line-height:1.16!important;max-height:none!important;overflow:visible!important;}</style>

<!-- slide data-notes="" -->

##### 使用说明

---

- 本套题目为**原创考试风格练习**，已重新打散主题与题型顺序，不包含考试原题.
- 建议限时 **100 分钟**独立完成，再对照参考答案自测.
- 题型：程序阅读 4 题、程序填空 2 题、程序改错 2 题、程序设计 3 题.
- 答案与测试要点：<a href="15-3-practice-answers.html">15-3-practice-answers.html</a>
- 进阶练习：<a href="15-4-practice-advanced.html">15-4-practice-advanced.html</a>

<!-- slide data-notes="" -->

##### 一、程序阅读 1（指针与数组）

---

<div class="qslide" style="font-size:0.68em;line-height:1.36;text-align:left;">

阅读程序，写出输出（注意指针位置与数组元素修改）：

```C
#include <stdio.h>

int main(void) {
    int a[6] = {3, 1, 4, 1, 5, 9};
    int *p = a + 1, *q = a + 4;
    int sum = 0;

    while (p < q) {
        sum += *p;
        *p += *q;
        p += 2;
        q -= 2;
    }
    for (int i = 0; i < 6; i++)
        printf("%d ", a[i]);
    printf("| %d\n", sum);
    return 0;
}
```

<div style="margin-top:6px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输出:</b> __________________________________________
</div>

</div>

<!-- slide data-notes="" -->

##### 一、程序阅读 2（do-while 与 switch）

---

<div class="qslide" style="font-size:0.68em;line-height:1.36;text-align:left;">

阅读程序，写出输出（注意 `continue` 在 `do-while` 中的跳转位置）：

```C
#include <stdio.h>

int main(void) {
    int i = 0, s = 0;
    do {
        i++;
        switch (i % 3) {
        case 0: s += i; break;
        case 1: continue;
        default: s -= 1; break;
        }
    } while (i < 6);
    printf("%d %d\n", i, s);
    return 0;
}
```

<div style="margin-top:6px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输出:</b> ______________________________
</div>

</div>

<!-- slide data-notes="" -->

##### 一、程序阅读 3（结构体与函数指针参数）

---

<div class="qslide" style="font-size:0.66em;line-height:1.34;text-align:left;">

阅读程序，写出输出（注意结构体数组元素被函数修改）：

```C
#include <stdio.h>

struct Point { int x; int y; };

void move(struct Point *p, int dx, int dy) {
    p->x += dx;
    p->y += dy;
}

int main(void) {
    struct Point a[3] = {{1, 2}, {4, -1}, {0, 5}};
    int i, prod = 0;
    for (i = 0; i < 3; i++) {
        move(a + i, i, -i);
        prod += (a + i)->x * (a + i)->y;
    }
    for (i = 0; i < 3; i++)
        printf("(%d,%d) ", a[i].x, a[i].y);
    printf("| %d\n", prod);
    return 0;
}
```

<div style="margin-top:6px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输出:</b> ________________________________________________
</div>

</div>

<!-- slide data-notes="" -->

##### 一、程序阅读 4（宏与静态局部变量）

---

<div class="qslide" style="font-size:0.66em;line-height:1.34;text-align:left;">

阅读程序，写出输出（注意带参宏的展开和 `static` 变量的值）：

```C
#include <stdio.h>

#define TWICE(x) ((x) + (x))

int next_id(void) {
    static int id = 10;
    return id++;
}

int main(void) {
    int i, s = 0;
    for (i = 0; i < 3; i++)
        s += TWICE(next_id());
    printf("%d %d\n", next_id(), s);
    return 0;
}
```

<div style="margin-top:6px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输出:</b> ____________________　<b>说明:</b> ________________________________
</div>

</div>

<!-- slide data-notes="" -->

##### 二、程序填空 5（文件与字符统计）

---

<div class="qslide" style="font-size:0.68em;line-height:1.36;text-align:left;">

补全程序中 4 处空白，统计文件 `data.txt` 中数字字符的个数；打不开文件返回 `-1`：

```C
#include <stdio.h>
#include <ctype.h>

int count_digit_file(const char *path) {
    FILE *fp = fopen(path, ______);       /* 【1】 */
    if (fp == NULL) return -1;
    int ch, cnt = 0;
    while ((ch = ______) != EOF) {        /* 【2】 */
        if (______) cnt++;                /* 【3】 */
    }
    ______;                               /* 【4】 */
    return cnt;
}
```

</div>

<!-- slide data-notes="" -->

##### 二、程序填空 6（数组原地去重）

---

<div class="qslide" style="font-size:0.66em;line-height:1.36;text-align:left;">

数组 `a` 已按升序排好；补全函数，使重复元素只保留一个，返回去重后的元素个数：

```C
int remove_dups(int a[], int n) {
    if (n == 0) return 0;
    int k = ______;                       /* 【1】 */
    for (int i = 1; i < n; i++) {
        if (a[i] != a[______]) {          /* 【2】 */
            a[______] = a[i];             /* 【3】 */
            k++;
        }
    }
    return ______;                        /* 【4】 */
}
```

</div>

<!-- slide data-notes="" -->

##### 三、程序改错 7（数组循环左移）

---

<div class="qslide" style="font-size:0.62em;line-height:1.28;text-align:left;">

程序把数组循环左移 `k` 位并输出；共有 4 处错误，找出并改正：

```C
#include <stdio.h>

void rotate_left(int a[], int n, int k) {
    int i, j, tmp;
    k = k / n;                         /* FOUND 1 */
    for (i = 0; i < k; i++) {
        tmp = a[0];
        for (j = 0; j < n; j++)        /* FOUND 2 */
            a[j] = a[j + 1];
        a[n] = tmp;                    /* FOUND 3 */
    }
}

int main(void) {
    int a[6] = {1, 2, 3, 4, 5, 6};
    int i;
    rotate_left(a, 6, 8);
    for (i = 0; i <= 6; i++)           /* FOUND 4 */
        printf("%d ", a[i]);
    printf("\n");
    return 0;
}
```

</div>

<!-- slide data-notes="" -->

##### 三、程序改错 8（文件读取与统计）

---

<div class="qslide" style="font-size:0.64em;line-height:1.3;text-align:left;">

程序读取文件 `data.txt` 并统计行数；共有 4 处错误，找出并改正：

```C
#include <stdio.h>

int main(void) {
    FILE *fp = fopen("data.txt", "w");   /* FOUND 1 */
    char line[100];
    int lines = 0;

    if (fp = NULL) {                     /* FOUND 2 */
        printf("open error\n");
        return 1;
    }
    while (fgets(line, 100, fp) == NULL) /* FOUND 3 */
        lines++;
    fclose(fp);
    printf("%d\n", line);                /* FOUND 4 */
    return 0;
}
```

</div>

<!-- slide data-notes="" -->

##### 四、程序设计 9（日期与函数）

---

<div class="qslide" style="font-size:0.68em;line-height:1.42;text-align:left;">

编写函数：

- `int is_leap(int y)`：判断年份 `y` 是否为闰年；
- `int day_of_year(int y, int m, int d)`：返回日期是该年的第几天（注意闰年 2 月 29 天）.

**main 要求：** 输入年、月、日；若日期非法（年份<1、月份不在 1~12、日不在当月范围内）输出 `invalid input`；否则输出 `day_of_year` 的结果.

**样例：** 输入 `2024 3 1` → 输出 `61`；输入 `2023 2 29` → 输出 `invalid input`<br>
**边界：** 闰年 2 月 29 日、平年 12 月 31 日、非法月份.

</div>

<!-- slide data-notes="" -->

##### 四、程序设计 10（二维字符数组去重排序）

---

<div class="qslide" style="font-size:0.68em;line-height:1.40;text-align:left;">

输入 `n`（1≤n≤20）个小写英文单词（长度≤19），存入二维字符数组 `char words[20][20]`：

- 删除重复单词（保留第一次出现的单词）；
- 按字典序从小到大排序；
- 将结果每行一个输出到**屏幕**（本题不要求写文件）.

**样例输入：** `6` 然后 `pear apple pear banana apple cat`<br>
**样例输出：** `apple` / `banana` / `cat` / `pear`

**自测：** n=1、全部相同、长度为 19 的单词.

</div>

<!-- slide data-notes="" -->

##### 四、程序设计 11（结构体库存统计 + 文件）

---

<div class="qslide" style="font-size:0.68em;line-height:1.40;text-align:left;">

定义结构体 `typedef struct { char name[20]; int unit; int count; } Product;`，输入 `n`（1≤n≤30）个商品的名称、单价和数量：

- 每个商品的总价值为 `unit * count`；
- 按总价值从高到低排序，总价值相同按名称字典序升序；
- 每行输出 `名称 总价值` 到屏幕，并写入 `stock.txt`.

**样例输入：** `3`，然后 `pen 5 10`、`bag 80 2`、`cup 12 5`<br>
**样例输出：** `bag 160` / `cup 60` / `pen 50`

**自测：** 总价值相同、数量或单价为 0、n=1.

</div>

<!-- slide data-notes="" -->

##### 训练建议

---

- 先限时独立完成，再查看参考答案与测试要点：
  <a href="15-3-practice-answers.html">打开参考答案</a>
- 读程序先画变量/指针表；改错题先明确程序原意，再定位错误.
- 程序设计先写输入输出与边界检查，再写核心函数.
- 进阶练习：<a href="15-4-practice-advanced.html">15-4-practice-advanced.html</a>（答案：<a href="15-5-practice-advanced-answers.html">15-5-practice-advanced-answers.html</a>）
