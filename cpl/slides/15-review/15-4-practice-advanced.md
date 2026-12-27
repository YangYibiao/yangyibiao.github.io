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

## 专项训练题 · 进阶（考试风格）

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)

<style>.qslide pre code{font-size:12.5px!important;line-height:1.16!important;max-height:none!important;overflow:visible!important;}</style>

<!-- slide data-notes="" -->

##### 使用说明

---

- 本套题目为**原创考试风格进阶练习**，不包含考试原题，难度高于 `15-2-practice`.
- 建议限时 **120 分钟**独立完成，再对照参考答案与测试要点.
- 题型：程序阅读 4 题、程序填空 2 题、程序改错 2 题、程序设计 3 题.
- 建议先完成 `15-2-practice`，再用本套检验综合能力.
- 答案：<a href="15-5-practice-advanced-answers.html">15-5-practice-advanced-answers.html</a>

<!-- slide data-notes="" -->

##### 一、程序阅读 1（写出输出）

---

<div class="qslide" style="font-size:0.66em;line-height:1.34;text-align:left;">

阅读程序，写出输出（注意交换范围、下标位置和字符筛选）：

```C
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(void) {
    char s[] = "a1b2c3d4";
    int n = (int)strlen(s);
    for (int i = 0; i < n / 2; i++) {
        if (i % 2 == 0) {
            char t = s[i];
            s[i] = s[n - 1 - i];
            s[n - 1 - i] = t;
        }
    }
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (isdigit((unsigned char)s[i]) && (s[i] - '0') % 2 == 0)
            continue;
        s[k++] = s[i];
    }
    s[k] = '\0';
    printf("%s\n", s);
    return 0;
}
```

<div style="margin-top:6px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输出:</b> ______________________________
</div>

</div>

<!-- slide data-notes="" -->

##### 一、程序阅读 2（递推与计数器）

---

<div class="qslide" style="font-size:0.66em;line-height:1.34;text-align:left;">

阅读程序，写出输出，并说明 `cnt` 表示什么：

```C
#include <stdio.h>

int cnt = 0;

int f(int a, int b) {
    cnt++;
    if (a == 0) return b;
    if (b == 0) return a;
    if (a > b) return f(a - b, b);
    return f(a, b - a);
}

int main(void) {
    printf("%d %d\n", f(36, 15), cnt);
    return 0;
}
```

<div style="margin-top:8px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输出:</b> ____________________　<b>cnt 含义:</b> ______________________________
</div>

</div>

<!-- slide data-notes="" -->

##### 一、程序阅读 3（二维数组旋转与加权求和）

---

<div class="qslide" style="font-size:0.62em;line-height:1.28;text-align:left;">

阅读程序，写出输出（先完成每一行的左移，再计算加权和）：

```C
#include <stdio.h>

int main(void) {
    int a[3][4] = {{1,2,3,4}, {5,6,7,8}, {9,10,11,12}};
    int i, j, sum = 0;

    for (i = 0; i < 3; i++) {
        int t = a[i][0];
        for (j = 0; j < 3; j++)
            a[i][j] = a[i][j + 1];
        a[i][3] = t;
    }

    for (i = 0; i < 4; i++) {
        int col = i % 3;
        sum += a[col][i] * (i + 1);
        a[col][i] = 0;
    }
    printf("%d\n", sum);
    return 0;
}
```

<div style="margin-top:6px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输出:</b> ______________________________
</div>

</div>

<!-- slide data-notes="" -->

##### 一、程序阅读 4（结构体数组冒泡排序）

---

<div class="qslide" style="font-size:0.58em;line-height:1.24;text-align:left;">

阅读程序，写出输出（按 `key` 升序；`key` 相同按 `val` 降序）：

```C
#include <stdio.h>

struct Rec { int key; int val; };

int main(void) {
    struct Rec a[6] = {{2,4}, {1,5}, {2,3}, {3,1}, {1,2}, {3,6}};
    int i, j;
    for (i = 0; i < 5; i++)
        for (j = 0; j < 5 - i; j++)
            if (a[j].key > a[j + 1].key ||
                (a[j].key == a[j + 1].key && a[j].val < a[j + 1].val)) {
                struct Rec t = a[j];
                a[j] = a[j + 1];
                a[j + 1] = t;
            }
    for (i = 0; i < 6; i++)
        printf("%d-%d ", a[i].key, a[i].val);
    printf("\n");
    return 0;
}
```

<div style="margin-top:6px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输出:</b> ____________________________________________________________
</div>

</div>

<!-- slide data-notes="" -->

##### 二、程序填空 5（合并两个有序链表）

---

<div class="qslide" style="font-size:0.62em;line-height:1.3;text-align:left;">

`a`、`b` 是两个按 `value` 升序排列的带头结点的单链表（这里用哨兵结点 `dummy` 简化）。补全 `merge_list` 中 4 处空白：

```C
#include <stdlib.h>

typedef struct node {
    int value;
    struct node *next;
} Node;

Node *merge_list(Node *a, Node *b) {
    Node dummy;
    Node *tail = &dummy;
    dummy.next = NULL;

    while (a != NULL && b != NULL) {
        if (a->value <= b->value) {
            tail->next = ______;        /* 【1】 */
            a = a->next;
        } else {
            tail->next = ______;        /* 【2】 */
            b = b->next;
        }
        tail = ______;                  /* 【3】 */
    }
    tail->next = ______;                /* 【4】 */
    return dummy.next;
}
```

</div>

<!-- slide data-notes="" -->

##### 二、程序填空 6（二维字符数组去重与排序）

---

<div class="qslide" style="font-size:0.64em;line-height:1.32;text-align:left;">

补全 4 处空白，使 `unique_words` 原地去重，`sort_words` 按字典序升序排序：

```C
#include <string.h>

int unique_words(char words[][32], int n) {
    int i, j, m = 0;
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++)
            if (strcmp(words[i], words[j]) == ______) /* 【1】 */
                break;
        if (j == ______) {                  /* 【2】 */
            strcpy(words[m], words[i]);
            m++;
        }
    }
    return m;
}

void sort_words(char words[][32], int n) {
    int i, j;
    char tmp[32];
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if (strcmp(words[j], words[j + 1]) ______ 0) { /* 【3】 */
                strcpy(tmp, words[j]);
                strcpy(words[j], words[j + 1]);
                strcpy(words[j + 1], ______);     /* 【4】 */
            }
}
```

</div>

<!-- slide data-notes="" -->

##### 三、程序改错 7（矩阵转置与对称判断）

---

<div class="qslide" style="font-size:0.52em;line-height:1.16;text-align:left;">

程序求转置矩阵元素之和并判断是否对称；共有 4 处错误，找出并改正：

```C
#include <stdio.h>
#define N 3

void transpose(int a[][N], int b[][N]) {
    int i, j;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            b[i][j] = a[j][i];
}

int is_sym(int a[][N]) {
    int i, j;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            if (a[i][j] != a[j][i])
                return 0;
    return 1;
}

int main(void) {
    int a[N][N] = {{1,2,3}, {4,5,6}, {7,8,9}};
    int b[N][N];
    int i, j, sum = 1;                    /* FOUND 1 */
    transpose(a, b);
    for (i = 0; i <= N; i++)              /* FOUND 2 */
        for (j = 0; j < N; j++)
            sum += b[i][j];
    printf("sum=%d\n", sum);
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++)
            printf("%d%c", b[i][j], j == N ? '\n' : ' '); /* FOUND 3 */
    }
    printf("sym=%s\n", is_sym(b[N][N]) ? "yes" : "no");  /* FOUND 4 */
    return 0;
}
```

</div>

<!-- slide data-notes="" -->

##### 三、程序改错 8（字符串反转与比较）

---

<div class="qslide" style="font-size:0.62em;line-height:1.3;text-align:left;">

程序把 `s` 反转复制到 `t` 并验证；共有 4 处错误，找出并改正：

```C
#include <stdio.h>
#include <string.h>

void reverse_copy(const char *src, char *dst) {
    int i, n = strlen(src);
    for (i = 0; i <= n; i++)              /* FOUND 1 */
        dst[i] = src[n - i];              /* FOUND 2 */
    dst[n] = '\0';
}

int main(void) {
    char s[6] = "abcdef";                 /* FOUND 3 */
    char t[7];
    reverse_copy(s, t);
    printf("%s\n", t);
    if (strcmp(t, "fedcba") = 0)          /* FOUND 4 */
        printf("ok\n");
    return 0;
}
```

</div>

<!-- slide data-notes="" -->

##### 四、程序设计 9（字符串压缩与还原 + 文件）

---

<div class="qslide" style="font-size:0.66em;line-height:1.38;text-align:left;">

编写两个函数：

- `void compress(const char *src, char *dst)`：将只含小写字母的字符串压缩为“字符+连续次数”，例如 `aaabbc` → `a3b2c1`，`abcd` → `a1b1c1d1`.
- `void decompress(const char *src, char *dst)`：把压缩串还原（次数可能为多位数）.

**main 要求：** 输入长度≤100的小写字母串，调用 `compress`，输出压缩结果并写入 `encoded.txt`；再调用 `decompress`，若还原结果与原串相同输出 `same`，否则输出 `different`.

**样例：** 输入 `aaabbc` → 输出 `a3b2c1` / `same`<br>
**自测：** 单字符、全相同、连续长度超过 9、全不同.

</div>

<!-- slide data-notes="" -->

##### 四、程序设计 10（函数 + 二分法求根）

---

<div class="qslide" style="font-size:0.68em;line-height:1.42;text-align:left;">

编写函数 `double f(double x)` 计算 `f(x) = x^3 - x - 1`；  
编写函数 `double bisect(double l, double r, int n)` 用二分法求 `f(x)=0` 在 `[l, r]` 内的根，迭代 `n` 次.

**main 要求：** 输入 `l`、`r` 和 `n`；若 `l >= r`、`n <= 0` 或 `f(l) * f(r) > 0`，输出 `invalid input`；否则输出根，保留 6 位小数.

**样例输入：** `1 2 100`　　**输出：** `1.324718`<br>
**边界：** 根在端点、`n=1`、区间端点函数异号检查.

</div>

<!-- slide data-notes="" -->

##### 四、程序设计 11（二维字符数组词频统计 + 文件）

---

<div class="qslide" style="font-size:0.64em;line-height:1.36;text-align:left;">

输入 `n`（1≤n≤30）个小写英文单词（长度≤19），存入二维字符数组 `char words[30][20]`：

- 统计每个不同单词出现的次数；
- 按出现次数从高到低排序，次数相同按单词字典序升序；
- 每行输出 `单词 次数` 到屏幕，并写入 `freq.txt`（每行一个 `单词 次数`）.

**样例输入：**
`6` 然后 `red blue red green blue red`

**样例输出：**
`red 3` / `blue 2` / `green 1`

**自测：** 频次相同、所有单词相同、n=1、含多个不同单词.

</div>

<!-- slide data-notes="" -->

##### 训练建议

---

- 先限时独立完成，再查看参考答案与测试要点：
  <a href="15-5-practice-advanced-answers.html">打开进阶答案</a>
- 进阶题重点练过程跟踪、边界情况、指针/二维数组和函数拆分.
- 读程序题一定要画变量表；改错题先写出“原意”再定位错误.
- 如果本套题吃力，建议先回看 `15-1-review` 的易错点串讲与手写重点.
