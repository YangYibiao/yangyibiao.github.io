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

## 专项训练题（考试风格）

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)

<style>.qslide pre code{font-size:13.5px!important;line-height:1.2!important;max-height:none!important;overflow:visible!important;}</style>

<!-- slide data-notes="" -->

##### 使用说明

---

- 本套题目为**原创考试风格练习**，不包含考试原题.
- 建议限时 **90 分钟**独立完成，再对照参考答案自测.
- 题型：程序阅读 4 题、程序填空 2 题、程序改错 2 题、程序设计 3 题.
- 答案与测试要点：<a href="15-3-practice-answers.html">15-3-practice-answers.html</a>

<!-- slide data-notes="" -->

##### 一、程序阅读 1（写出输出）

---

<div class="qslide" style="font-size:0.68em;line-height:1.38;text-align:left;">

阅读下面程序，写出运行结果（注意 `ctype.h`、字符大小写和循环中的数组修改）：

```C
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(void) {
    char s[] = "aB3dE";
    int n = (int)strlen(s), i, k = 0;
    for (i = 0; i < n; i++) {
        unsigned char ch = s[i];
        if (isupper(ch)) s[i] = (char)tolower(ch);
        else if (islower(ch)) s[i] = (char)toupper(ch);
    }
    for (i = 0; i < n; i++) {
        unsigned char ch = s[i];
        if (isdigit(ch) || islower(ch))
            s[k++] = s[i];
    }
    s[k] = '\0';
    puts(s);
    return 0;
}
```

<div style="margin-top:7px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输出:</b> ______________________________
</div>

</div>

<!-- slide data-notes="" -->

##### 一、程序阅读 2（写出输出）

---

<div class="qslide" style="font-size:0.68em;line-height:1.38;text-align:left;">

阅读下面递归程序，写出输出，并简述调用过程：

```C
#include <stdio.h>

int f(int n) {
    if (n <= 1) return n;
    return n + f(n / 2);
}

int main(void) {
    printf("%d\n", f(10));
    return 0;
}
```

<div style="margin-top:8px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输出:</b> ____________________　<b>调用过程:</b> ________________________________
</div>

</div>

<!-- slide data-notes="" -->

##### 一、程序阅读 3（二维数组）

---

<div class="qslide" style="font-size:0.66em;line-height:1.34;text-align:left;">

阅读程序，写出输出（注意每行最大值的位置会被修改）：

```C
#include <stdio.h>

int main(void) {
    int a[3][4] = {{4, 1, 3, 2}, {2, 5, 6, 1}, {3, 0, 4, 7}};
    int i, j, sum = 0, best = 0;
    for (i = 0; i < 3; i++) {
        int col = 0;
        for (j = 1; j < 4; j++)
            if (a[i][j] > a[i][col]) col = j;
        a[i][col] = 0;
        sum += col;
        best += a[i][(col + 1) % 4];
    }
    printf("%d %d\n", sum, best);
    return 0;
}
```

<div style="margin-top:8px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输出:</b> ______________________________
</div>

</div>

<!-- slide data-notes="" -->

##### 一、程序阅读 4（结构体数组）

---

<div class="qslide" style="font-size:0.62em;line-height:1.3;text-align:left;">

阅读程序，写出前 3 行输出（按成绩降序；成绩相同按 id 降序）：

```C
#include <stdio.h>
struct Item { int id; int score; };
int main(void) {
    struct Item a[5] = {{3,12}, {1,8}, {3,7}, {2,8}, {1,6}};
    struct Item q[5];
    int i, j, k = 0;
    for (i = 0; i < 5; i++) {
        j = k - 1;
        while (j >= 0 && (q[j].score < a[i].score ||
               (q[j].score == a[i].score && q[j].id < a[i].id))) {
            q[j + 1] = q[j];
            j--;
        }
        q[j + 1] = a[i];
        k++;
    }
    for (i = 0; i < 3; i++)
        printf("%d %d\n", q[i].id, q[i].score);
    return 0;
}
```

<div style="margin-top:6px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输出:</b><br>____________________________<br>____________________________<br>____________________________
</div>

</div>

<!-- slide data-notes="" -->##### 二、程序填空 5（单链表删除）

---

<div class="qslide" style="font-size:0.68em;line-height:1.38;text-align:left;">

补全程序中 4 处空白，使 `remove_all` 删除链表中所有值为 `target` 的结点，返回新的头指针：

<div style="display:flex;align-items:flex-start;gap:16px;margin-top:6px;">

<div style="flex:1.05;min-width:0;">

```C
#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int value;
    struct node *next;
} Node;

Node *create_node(int v) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (p == NULL) return NULL;
    p->value = v;
    p->next = ______;          /* 【1】 */
    return p;
}
```

</div>

<div style="flex:0.95;min-width:0;">

```C
Node *remove_all(Node *head, int target) {
    Node *cur = head, *prev = NULL;
    while (cur != NULL) {
        if (cur->value == target) {
            Node *next = cur->next;
            if (prev == NULL)
                head = ______;  /* 【2】 */
            else
                prev->next = ______; /* 【3】 */
            free(cur);
            cur = next;
        } else {
            prev = cur;
            cur = cur->next;
        }
    }
    return head;
}

void print_list(Node *head) {
    for (Node *p = head; p != NULL; p = ______) /* 【4】 */
        printf("%d ", p->value);
    printf("\n");
}
```

</div>

</div>

</div>
<!-- slide data-notes="" -->

##### 二、程序填空 6（字符串与二维字符数组）

---

<div class="qslide" style="font-size:0.68em;line-height:1.38;text-align:left;">

补全程序中 4 处空白，统计有多少个单词中含有数字字符，并实现单词查找：

```C
#include <ctype.h>
#include <string.h>

int count_digit_words(char words[][32], int n) {
    int i, j, cnt = 0;
    for (i = 0; i < n; i++) {
        int has_digit = 0;
        for (j = 0; words[i][j] != ______; j++) { /* 【1】 */
            if (isdigit((unsigned char)words[i][j])) {
                ______;                          /* 【2】 */
                break;
            }
        }
        if (______) cnt++;                       /* 【3】 */
    }
    return cnt;
}

int find_word(char words[][32], int n, const char *target) {
    int i;
    for (i = 0; i < n; i++)
        if (strcmp(words[i], target) == ______) /* 【4】 */
            return i;
    return -1;
}
```

</div>

<!-- slide data-notes="" -->

##### 三、程序改错 7（二维数组统计）

---

<div class="qslide" style="font-size:0.60em;line-height:1.28;text-align:left;">

下面程序求每行最大值之和，并判断矩阵是否对称；共有 4 处错误，找出并改正：

```C
#include <stdio.h>
#define N 3

int row_max(int a[][N], int r) {
    int j, m = 0;                       /* FOUND 1 */
    for (j = 0; j <= N; j++)            /* FOUND 2 */
        if (a[r][j] > m)
            m = a[r][j];
    return m;
}

int is_symmetric(int a[][N]) {
    int i, j;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            if (a[i][j] != a[j][i])
                return 0;
    return 1;
}

int main(void) {
    int a[N][N] = {{1,2,3}, {2,4,5}, {3,5,6}};
    int i, total = 0;
    for (i = 0; i <= N; i++)           /* FOUND 3 */
        total += row_max(a, i);
    printf("total=%d\n", total);
    printf("sym=%s\n", is_symmetric(a[N][N]) ? "yes" : "no"); /* FOUND 4 */
    return 0;
}
```

</div>

<!-- slide data-notes="" -->

##### 三、程序改错 8（字符串与指针）

---

<div class="qslide" style="font-size:0.66em;line-height:1.34;text-align:left;">

下面程序把 `s` 转为大写后复制到 `t` 并比较；共有 4 处错误，找出并改正：

```C
#include <stdio.h>
#include <string.h>

void copy_upper(char *dst, const char *src) {
    int i;
    for (i = 0; src[i] != '\0'; i++)
        dst[i] = toupper(src[i]);       /* FOUND 1 */
    dst[i] = '\0';
}

int main(void) {
    char s[5] = "hello";                /* FOUND 2 */
    char t[20];
    copy_upper(s, t);                   /* FOUND 3 */
    printf("%s\n", t);
    if (strcmp(t, "HELLO") == 1)        /* FOUND 4 */
        printf("ok\n");
    return 0;
}
```

</div>

<!-- slide data-notes="" -->

##### 四、程序设计 9（函数与级数近似）

---

<div class="qslide" style="font-size:0.70em;line-height:1.42;text-align:left;">

编写函数 `double power(double x, int n)` 计算 `x^n`（n≥0），再编写 `double exp_series(double x, int n)` 用级数

`e^x = 1 + x + x^2/2! + x^3/3! + ...`

计算前 `n` 项（`n≥1`，即到 `x^(n-1)/(n-1)!` 为止）.

**main 要求：** 从键盘读入 `x` 和 `n`；若 `n≤0` 输出 `invalid input`；否则输出结果，保留 6 位小数.

**样例输入：** `1.0 5`　　**输出：** `2.708333`<br>
**边界：** `x=0`、`n=1`、`n<=0` 的情况.

</div>

<!-- slide data-notes="" -->

##### 四、程序设计 10（二维字符数组 + 文件）

---

<div class="qslide" style="font-size:0.70em;line-height:1.42;text-align:left;">

输入 `n`（1≤n≤20）个小写英文单词（长度≤19），存入二维字符数组 `char words[20][20]`：

- 删除重复单词（保留第一次出现的单词）；
- 按字典序从小到大排序；
- 将结果每行一个输出到屏幕，并写入文件 `words.txt`；

**样例输入：**
`6` 然后 `pear apple pear banana apple cat`

**样例输出：**
`apple` / `banana` / `cat` / `pear`

**自测：** n=1、全部相同、含重复、长度为 19 的单词.

</div>

<!-- slide data-notes="" -->

##### 四、程序设计 11（结构体排序 + 文件）

---

<div class="qslide" style="font-size:0.70em;line-height:1.42;text-align:left;">

定义结构体 `typedef struct { char name[20]; int score; } Student;`，输入 `n`（1≤n≤30）个学生的姓名和成绩：

- 按成绩从高到低排序；
- 成绩相同按姓名字典序升序排序；
- 将排序结果每行一个输出到屏幕，并写入 `scores.txt`；

**样例输入：**
`4` 然后 `Li 90`, `Wang 95`, `Zhao 90`, `Chen 85`

**样例输出：**
`Wang 95` / `Li 90` / `Zhao 90` / `Chen 85`

**自测：** n=1、成绩全部相同、姓名相同或前缀相同的情况.

</div>

<!-- slide data-notes="" -->

##### 训练建议

---

- 先按限时独立完成，再查看参考答案与测试要点：
  <a href="15-3-practice-answers.html">打开参考答案</a>
- 程序阅读：在纸上记录变量变化，不要只凭感觉.
- 程序填空/改错：先理解函数接口与边界，再动笔.
- 程序设计：先写输入/输出框架，再写核心函数；最后用边界数据自测.
- 多文件与链表综合练习可继续使用 `15-1-review` 中的手写任务与 `rpn-complete/` 目录.
- **进阶练习**：<a href="15-4-practice-advanced.html">15-4-practice-advanced.html</a>（答案：<a href="15-5-practice-advanced-answers.html">15-5-practice-advanced-answers.html</a>）
