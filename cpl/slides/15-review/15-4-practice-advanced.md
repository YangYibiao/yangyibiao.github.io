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

## 专项训练题 · 进阶（考试风格）

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)

<style>.qslide pre code{font-size:12.5px!important;line-height:1.16!important;max-height:none;overflow:visible;}</style>

<!-- slide data-notes="" -->

##### 使用说明

---

- 本套题目为**原创考试风格进阶练习**，主题与题型顺序已重新打散，不包含考试原题.
- 建议限时 **120 分钟**独立完成，再对照参考答案与测试要点.
- 题型：程序阅读 4 题、程序填空 2 题、程序改错 2 题、程序设计 3 题.
- 标准基础练习：<a href="15-2-practice.html">15-2-practice.html</a>
- 答案：<a href="15-5-practice-advanced-answers.html">15-5-practice-advanced-answers.html</a>

<!-- slide data-notes="" -->

##### 一、程序阅读 1（递归与全局计数）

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

<div style="margin-top:7px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输出:</b> ____________________　<b>cnt 含义:</b> ______________________________
</div>

</div>

<!-- slide data-notes="" -->

##### 一、程序阅读 2（二维数组旋转与加权求和）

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

##### 一、程序阅读 3（函数指针数组）

---

<div class="qslide" style="font-size:0.66em;line-height:1.34;text-align:left;">

阅读程序，写出输出（注意 `fp[i % 2]` 调用的是哪个函数）：

```C
#include <stdio.h>

int inc(int x) { return x + 1; }
int dbl(int x) { return x * 2; }

int main(void) {
    int a[4] = {2, 5, 7, 3};
    int (*fp[2])(int) = {inc, dbl};
    int s = 0;
    for (int i = 0; i < 4; i++)
        s += fp[i % 2](a[i]);
    printf("%d\n", s);
    return 0;
}
```

<div style="margin-top:6px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输出:</b> ______________________________
</div>

</div>

<!-- slide data-notes="" -->

##### 一、程序阅读 4（typedef 结点与指针链）

---

<div class="qslide" style="font-size:0.64em;line-height:1.3;text-align:left;">

阅读程序，写出输出（注意每个结点 `next` 指向哪里）：

```C
#include <stdio.h>

typedef struct node {
    int value;
    struct node *next;
} Node;

int main(void) {
    Node n[4];
    for (int i = 0; i < 4; i++) {
        n[i].value = (i + 1) * 10;
        n[i].next = (i < 3) ? &n[i + 1] : NULL;
    }
    Node *p = &n[0];
    int sum = 0;
    while (p != NULL) {
        if (p->value % 20 == 0) sum += p->value;
        else sum -= p->value;
        p = p->next;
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

##### 二、程序填空 5（合并两个有序链表）

---

<div class="qslide" style="font-size:0.64em;line-height:1.3;text-align:left;">

`a`、`b` 是两个按 `value` 升序排列的带头结点的单链表（用哨兵结点 `dummy` 简化）。补全 `merge_list` 中 4 处空白：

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

##### 二、程序填空 6（指针数组与字符串排序）

---

<div class="qslide" style="font-size:0.66em;line-height:1.34;text-align:left;">

`names` 是字符串指针数组；补全 `sort_names` 与 `find_name` 中 4 处空白：

```C
#include <string.h>

void sort_names(char *names[], int n) {
    int i, j;
    char *tmp;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if (strcmp(names[j], names[j + 1]) ______ 0) { /* 【1】 */
                tmp = names[j];
                names[j] = names[j + 1];
                names[j + 1] = ______;        /* 【2】 */
            }
}

int find_name(char *names[], int n, const char *key) {
    int i;
    for (i = 0; i < n; i++)
        if (strcmp(names[i], key) == ______)  /* 【3】 */
            return i;
    return ______;                            /* 【4】 */
}
```

</div>

<!-- slide data-notes="" -->

##### 三、程序改错 7（单链表删除结点）

---

<div class="qslide" style="font-size:0.56em;line-height:1.22;text-align:left;">

程序删除链表中值为 `target` 的第一个结点；共有 4 处错误，找出并改正：

```C
#include <stdio.h>

typedef struct node {
    int value;
    struct node *next;
} Node;

Node *remove_node(Node *head, int target) {
    Node *cur = head, prev = NULL;        /* FOUND 1 */
    while (cur != NULL && cur->value != target) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) return NULL;         /* FOUND 2 */
    if (prev = NULL)                      /* FOUND 3 */
        head = cur->next;
    else
        prev->next = cur;                 /* FOUND 4 */
    return head;
}

int main(void) {
    Node c = {3, NULL}, b = {2, &c}, a = {1, &b};
    Node *head = &a;
    head = remove_node(head, 2);
    for (Node *p = head; p != NULL; p = p->next)
        printf("%d ", p->value);
    printf("\n");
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

<div class="qslide" style="font-size:0.68em;line-height:1.4;text-align:left;">

编写两个函数：

- `void compress(const char *src, char *dst)`：将只含小写字母的字符串压缩为“字符+连续次数”，例如 `aaabbc` → `a3b2c1`，`abcd` → `a1b1c1d1`；
- `void decompress(const char *src, char *dst)`：把压缩串还原（次数可能为多位数）.

**main 要求：** 输入长度≤100的小写字母串，调用 `compress`，输出压缩结果并写入 `encoded.txt`；再调用 `decompress`，若还原结果与原串相同输出 `same`，否则输出 `different`.

**样例：** 输入 `aaabbc` → 输出 `a3b2c1` / `same`<br>
**自测：** 单字符、全相同、连续长度超过 9、全不同.

</div>

<!-- slide data-notes="" -->

##### 四、程序设计 10（大整数加法）

---

<div class="qslide" style="font-size:0.68em;line-height:1.4;text-align:left;">

输入两个非负大整数（每个长度不超过 100，只含数字字符），计算并输出它们的和；不能直接使用 `int`/`long long` 存放整个数.

**要求：**
- 若输入不是纯数字，输出 `invalid input`；
- 用字符串保存输入，数组保存逐位结果，处理进位；
- 输出结果不能有多余前导零（结果 0 输出 `0`）.

**样例：** 输入 `123 89` → 输出 `212`；输入 `99999999999999999999 1` → 输出 `100000000000000000000`<br>
**自测：** 不同长度、连续进位、结果为 0、含非数字.

</div>

<!-- slide data-notes="" -->

##### 四、程序设计 11（二维字符数组词频统计）

---

<div class="qslide" style="font-size:0.68em;line-height:1.4;text-align:left;">

输入 `n`（1≤n≤30）个小写英文单词（长度≤19），存入二维字符数组 `char words[30][20]`：

- 统计每个不同单词出现的次数；
- 按出现次数从高到低排序，次数相同按单词字典序升序；
- 每行输出 `单词 次数` 到**屏幕**（本题不要求写文件）.

**样例输入：** `6` 然后 `red blue red green blue red`<br>
**样例输出：** `red 3` / `blue 2` / `green 1`

**自测：** 频次相同、所有单词相同、n=1、含多个不同单词.

</div>

<!-- slide data-notes="" -->

##### 训练建议

---

- 先限时独立完成，再查看参考答案与测试要点：
  <a href="15-5-practice-advanced-answers.html">打开进阶答案</a>
- 阅读题要画变量/指针变化表；改错题先写“原意”再定位错误.
- 如果本套题吃力，建议先回看 `15-1-review` 的易错点串讲与手写重点.
