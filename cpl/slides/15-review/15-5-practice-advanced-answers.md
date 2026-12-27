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

## 专项训练题 · 进阶参考答案

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)

<style>.ans pre code{font-size:11.5px!important;line-height:1.14!important;max-height:none!important;overflow:visible!important;}</style>

<!-- slide data-notes="" -->

##### 使用说明

---

- 对应进阶练习卷：<a href="15-4-practice-advanced.html">15-4-practice-advanced.html</a>
- 建议先独立完成练习，再对照答案与测试要点.
- 程序设计题给出参考实现，解法不唯一；以功能、边界和输出格式正确为准.

<!-- slide data-notes="" -->

##### 程序阅读 1–2 答案

---

**1. 输出：**

```text
13cbda
```

过程：`i=0` 交换 `s[0]` 与 `s[7]`，`i=2` 交换 `s[2]` 与 `s[5]`，得到 `4132cbda`；再去掉偶数数字 `4`、`2`，得到 `13cbda`.

**2. 输出：**

```text
3 7
```

说明：`f(a,b)` 用反复相减求最大公因子，返回 `3`；`cnt` 统计函数 `f` 被调用的总次数，共 `7` 次.

<!-- slide data-notes="" -->

##### 程序阅读 3–4 答案

---

**3. 输出：**

```text
56
```

三行循环左移后为：

```text
2  3  4  1
6  7  8  5
10 11 12 9
```

加权和：`2*1 + 7*2 + 12*3 + 1*4 = 56`.

**4. 输出：**

```text
1-5 1-2 2-4 2-3 3-6 3-1 
```

说明：按 `key` 升序，`key` 相同按 `val` 降序.

<!-- slide data-notes="" -->

##### 程序填空 5–6 答案

---

<div style="font-size:0.78em;line-height:1.35;text-align:left;">


**5. 合并两个有序链表**

- 【1】`a`
- 【2】`b`
- 【3】`tail->next`
- 【4】`(a != NULL) ? a : b`

**6. 二维字符数组去重与排序**

- 【1】`0`
- 【2】`m`
- 【3】`>`
- 【4】`tmp`

说明：`strcmp` 相等返回 `0`；冒泡排序按字典序升序，比较结果 `> 0` 时交换.

</div>
<!-- slide data-notes="" -->

##### 程序改错 7 答案

---

**7. 矩阵转置与对称判断（4 处）**

- FOUND 1：`int sum = 1;` → `int sum = 0;`
- FOUND 2：`for (i = 0; i <= N; i++)` → `for (i = 0; i < N; i++)`
- FOUND 3：`j == N ? '\n' : ' '` → `j == N - 1 ? '\n' : ' '`
- FOUND 4：`is_sym(b[N][N])` → `is_sym(b)`（或 `&b[0][0]`）

输出：

```text
sum=45
1 4 7
2 5 8
3 6 9
sym=no
```

---
<!-- slide data-notes="" -->

##### 程序改错 8 答案

---

**8. 字符串反转与比较（4 处）**

- FOUND 1：`for (i = 0; i <= n; i++)` → `for (i = 0; i < n; i++)`
- FOUND 2：`dst[i] = src[n - i];` → `dst[i] = src[n - 1 - i];`
- FOUND 3：`char s[6] = "abcdef";` → `char s[7] = "abcdef";`（或 `char s[] = "abcdef";`）
- FOUND 4：`strcmp(t, "fedcba") = 0` → `strcmp(t, "fedcba") == 0`

输出：`fedcba`，随后输出 `ok`.

---
<!-- slide data-notes="" -->

##### 程序设计 9 参考实现

---

<div class="ans" style="display:flex;align-items:flex-start;gap:14px;font-size:0.56em;line-height:1.22;text-align:left;">

<div style="flex:1;min-width:0;">

```C
#include <stdio.h>
#include <string.h>

void compress(const char *src, char *dst) {
    int i = 0, k = 0;
    while (src[i] != '\0') {
        char ch = src[i];
        int cnt = 0;
        while (src[i] == ch) {
            cnt++;
            i++;
        }
        dst[k++] = ch;
        char d[12];
        int t = 0;
        while (cnt > 0) {
            d[t++] = (char)('0' + cnt % 10);
            cnt /= 10;
        }
        for (int j = t - 1; j >= 0; j--)
            dst[k++] = d[j];
    }
    dst[k] = '\0';
}
```

</div>

<div style="flex:1;min-width:0;">

```C
void decompress(const char *src, char *dst) {
    int i = 0, k = 0;
    while (src[i] != '\0') {
        char ch = src[i++];
        int cnt = 0;
        while (src[i] >= '0' && src[i] <= '9') {
            cnt = cnt * 10 + (src[i] - '0');
            i++;
        }
        for (int j = 0; j < cnt; j++)
            dst[k++] = ch;
    }
    dst[k] = '\0';
}

int main(void) {
    char src[101], enc[210], dec[210];
    if (scanf("%100s", src) != 1) return 0;
    compress(src, enc);
    decompress(enc, dec);
    printf("%s\n%s\n", enc,
           strcmp(src, dec) == 0 ? "same" : "different");
    FILE *fp = fopen("encoded.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "%s\n", enc);
        fclose(fp);
    }
    return 0;
}
```

</div>

</div>

<!-- slide data-notes="" -->

##### 程序设计 10 参考实现

---

<div class="ans" style="font-size:0.58em;line-height:1.26;text-align:left;">

```C
#include <stdio.h>
#include <math.h>

double f(double x) {
    return x * x * x - x - 1.0;
}

double bisect(double l, double r, int n) {
    double mid = l;
    for (int i = 0; i < n; i++) {
        mid = (l + r) / 2.0;
        if (fabs(f(mid)) < 1e-12) return mid;
        if (f(l) * f(mid) <= 0)
            r = mid;
        else
            l = mid;
    }
    return (l + r) / 2.0;
}

int main(void) {
    double l, r;
    int n;
    if (scanf("%lf%lf%d", &l, &r, &n) != 3 ||
        l >= r || n <= 0 || f(l) * f(r) > 0) {
        printf("invalid input\n");
        return 0;
    }
    printf("%.6f\n", bisect(l, r, n));
    return 0;
}
```

测试：`1 2 100` → `1.324718`；`2 1 100` → `invalid input`.

</div>

<!-- slide data-notes="" -->

##### 程序设计 11 参考实现

---

<style>#ans11 pre code{font-size:10.5px!important;line-height:1.08!important;}</style>
<div id="ans11" class="ans" style="font-size:0.56em;line-height:1.22;text-align:left;">

```C
#include <stdio.h>
#include <string.h>

int main(void) {
    int n, i, j, m = 0, cnt[30], tmpc;
    char words[30][20], uniq[30][20], tmpw[20];
    if (scanf("%d", &n) != 1 || n < 1 || n > 30) {
        printf("invalid input\n");
        return 0;
    }
    for (i = 0; i < n; i++)
        if (scanf("%19s", words[i]) != 1) return 0;
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++)
            if (strcmp(words[i], uniq[j]) == 0) { cnt[j]++; break; }
        if (j == m) { strcpy(uniq[m], words[i]); cnt[m] = 1; m++; }
    }
    for (i = 0; i < m - 1; i++)
        for (j = i + 1; j < m; j++)
            if (cnt[j] > cnt[i] ||
                (cnt[j] == cnt[i] && strcmp(uniq[j], uniq[i]) < 0)) {
                strcpy(tmpw, uniq[i]); strcpy(uniq[i], uniq[j]); strcpy(uniq[j], tmpw);
                tmpc = cnt[i]; cnt[i] = cnt[j]; cnt[j] = tmpc;
            }
    FILE *fp = fopen("freq.txt", "w");
    if (fp == NULL) { printf("file error\n"); return 1; }
    for (i = 0; i < m; i++) {
        printf("%s %d\n", uniq[i], cnt[i]);
        fprintf(fp, "%s %d\n", uniq[i], cnt[i]);
    }
    fclose(fp);
    return 0;
}
```

测试：`6 red blue red green blue red` → `red 3` / `blue 2` / `green 1`.

</div>

<!-- slide data-notes="" -->

##### 自测与常见失分点

---

- 阅读题：先手写变量表；数组交换、下标 `n-1-i`、递归调用次数要逐步跟踪.
- 填空/改错：先明确函数“原意”，再检查边界、返回值和指针更新.
- 编程题：先写输入/输出框架，再补核心函数；记得边界与文件写入.
- 文件：`fopen` 判 `NULL`；写完关闭 `fclose`.
- 自测：空串/单元素/全相同/重复值/多位数等边界都要覆盖.
