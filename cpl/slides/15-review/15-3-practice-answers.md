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

## 专项训练题 · 参考答案

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)

<style>.ans pre code{font-size:12.5px!important;line-height:1.16!important;max-height:none!important;overflow:visible!important;}</style>

<!-- slide data-notes="" -->

##### 使用说明

---

- 对应练习卷：<a href="15-2-practice.html">15-2-practice.html</a>
- 建议先独立完成练习，再对照答案与测试要点.
- 程序设计题给出的是参考实现，解法不唯一；只要功能、边界和输出格式正确即可.

<!-- slide data-notes="" -->

##### 程序阅读 1–2 答案

---

**1. 输出：**

```text
b3e
```

过程：`aB3dE` 先大小写互换得 `Ab3De`；再保留数字或小写字母，得到 `b3e`.

**2. 输出：**

```text
18
```

过程：`f(1)=1`；`f(2)=2+f(1)=3`；`f(5)=5+f(2)=8`；`f(10)=10+f(5)=18`.

<!-- slide data-notes="" -->

##### 程序阅读 3–4 答案

---

**3. 输出：**

```text
5 5
```

说明：三行最大值列号依次为 `0, 2, 3`，`sum = 0+2+3 = 5`；最大值置 0 后 `best = 1 + 1 + 3 = 5`.

**4. 输出：**

```text
3 12
2 8
1 8
```

说明：插入排序按 `score` 降序、`id` 降序排列；前 3 项为 `(3,12), (2,8), (1,8)`.

<!-- slide data-notes="" -->

##### 程序填空 5–6 答案

---

<div style="font-size:0.82em;line-height:1.42;text-align:left;">


**5. 单链表删除**

- 【1】`NULL`
- 【2】`next`
- 【3】`next`（或 `cur->next`，但 `cur` 即将释放，推荐用前面保存的 `next`）
- 【4】`p->next`

**6. 字符串与二维字符数组**

- 【1】`'\0'`
- 【2】`has_digit = 1`
- 【3】`has_digit`
- 【4】`0`

说明：`strcmp` 相等返回 `0`；`isdigit` 传参前转 `unsigned char` 更稳妥.

</div>
<!-- slide data-notes="" -->

##### 程序改错 7–8 答案

---

**7. 二维数组统计（4 处）**

1. `int m = 0;` → `int m = a[r][0];`（防止全为负数时出错）
2. `for (j = 0; j <= N; j++)` → `for (j = 1; j < N; j++)`（或 `j=0; j<N`）
3. `for (i = 0; i <= N; i++)` → `for (i = 0; i < N; i++)`
4. `is_symmetric(a[N][N])` → `is_symmetric(a)`（或 `&a[0][0]`）

输出：

```text
total=14
sym=yes
```

**8. 字符串与指针（4 处）**

1. 增加 `#include <ctype.h>`，并写 `toupper((unsigned char)src[i])`
2. `char s[5] = "hello";` → `char s[6] = "hello";` 或 `char s[] = "hello";`
3. `copy_upper(s, t);` → `copy_upper(t, s);`
4. `strcmp(t, "HELLO") == 1` → `strcmp(t, "HELLO") == 0`

输出：`HELLO`，随后输出 `ok`.

<!-- slide data-notes="" -->

##### 程序设计 9 参考实现

---

<div class="ans" style="font-size:0.60em;line-height:1.26;text-align:left;">

```C
#include <stdio.h>

double power(double x, int n) {
    double p = 1.0;
    for (int i = 0; i < n; i++) p *= x;
    return p;
}

double fact(int n) {
    double f = 1.0;
    for (int i = 2; i <= n; i++) f *= i;
    return f;
}

double exp_series(double x, int n) {
    double sum = 0.0;
    for (int k = 0; k < n; k++)
        sum += power(x, k) / fact(k);
    return sum;
}

int main(void) {
    double x;
    int n;
    if (scanf("%lf%d", &x, &n) != 2 || n <= 0) {
        printf("invalid input\n");
        return 0;
    }
    printf("%.6f\n", exp_series(x, n));
    return 0;
}
```

测试：`1.0 5` → `2.708333`；`0 1` → `1.000000`；`2.0 0` → `invalid input`.

</div>

<!-- slide data-notes="" -->

##### 程序设计 10 参考实现

---

<div class="ans" style="font-size:0.55em;line-height:1.22;text-align:left;">

```C
#include <stdio.h>
#include <string.h>

int main(void) {
    int n, i, j, m = 0;
    char words[20][20], uniq[20][20], tmp[20];

    if (scanf("%d", &n) != 1 || n < 1 || n > 20) {
        printf("invalid input\n");
        return 0;
    }
    for (i = 0; i < n; i++)
        scanf("%19s", words[i]);

    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++)
            if (strcmp(words[i], uniq[j]) == 0) break;
        if (j == m) strcpy(uniq[m++], words[i]);
    }
    for (i = 0; i < m - 1; i++)
        for (j = i + 1; j < m; j++)
            if (strcmp(uniq[i], uniq[j]) > 0) {
                strcpy(tmp, uniq[i]);
                strcpy(uniq[i], uniq[j]);
                strcpy(uniq[j], tmp);
            }

    FILE *fp = fopen("words.txt", "w");
    if (fp == NULL) { printf("file error\n"); return 1; }
    for (i = 0; i < m; i++) {
        printf("%s\n", uniq[i]);
        fprintf(fp, "%s\n", uniq[i]);
    }
    fclose(fp);
    return 0;
}
```

</div>

<!-- slide data-notes="" -->

##### 程序设计 11 参考实现

---

<div class="ans" style="font-size:0.58em;line-height:1.24;text-align:left;">

```C
#include <stdio.h>
#include <string.h>

typedef struct { char name[20]; int score; } Student;

int main(void) {
    int n, i, j;
    Student a[30], t;

    if (scanf("%d", &n) != 1 || n < 1 || n > 30) {
        printf("invalid input\n");
        return 0;
    }
    for (i = 0; i < n; i++)
        scanf("%19s%d", a[i].name, &a[i].score);

    for (i = 0; i < n - 1; i++)
        for (j = i + 1; j < n; j++)
            if (a[j].score > a[i].score ||
                (a[j].score == a[i].score &&
                 strcmp(a[j].name, a[i].name) < 0)) {
                t = a[i]; a[i] = a[j]; a[j] = t;
            }

    FILE *fp = fopen("scores.txt", "w");
    if (fp == NULL) { printf("file error\n"); return 1; }
    for (i = 0; i < n; i++) {
        printf("%s %d\n", a[i].name, a[i].score);
        fprintf(fp, "%s %d\n", a[i].name, a[i].score);
    }
    fclose(fp);
    return 0;
}
```

</div>

<!-- slide data-notes="" -->

##### 自测与常见失分点

---

- 先看题目规定的输入格式、输出格式、换行和固定输出信息.
- 字符串题检查：`'\0'` 是否保留、数组是否够大、比较是否用 `strcmp`.
- 二维数组/指针题检查：下标范围、参数类型、`&a[0][0]` 与 `a` 的区别.
- 链表题先处理空表/表头/表尾，明确 `prev/cur/next` 的更新顺序.
- 文件题检查 `fopen` 是否返回 `NULL`，结束记得 `fclose`.
- 交卷前用样例、空输入、单元素、重复值、边界值各测一次.
