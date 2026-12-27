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
3 7
```

说明：`f(a,b)` 用反复相减求最大公因子，返回 `3`；`cnt` 统计函数 `f` 被调用的总次数，共 `7` 次.

**2. 输出：**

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

<!-- slide data-notes="" -->

##### 程序阅读 3–4 答案

---

**3. 输出：**

```text
27
```

说明：`fp[0]=inc`、`fp[1]=dbl`；依次计算 `inc(2)=3`、`dbl(5)=10`、`inc(7)=8`、`dbl(3)=6`，和为 `27`.

**4. 输出：**

```text
20
```

说明：4 个结点值依次为 `10,20,30,40`，其中 20、40 加，10、30 减：`-10+20-30+40=20`.

<!-- slide data-notes="" -->

##### 程序填空 5–6 答案

---

<div style="font-size:0.80em;line-height:1.38;text-align:left;">


**5. 合并两个有序链表**

- 【1】`a`
- 【2】`b`
- 【3】`tail->next`
- 【4】`(a != NULL) ? a : b`

**6. 指针数组与字符串排序**

- 【1】`>`
- 【2】`tmp`
- 【3】`0`
- 【4】`-1`

说明：`strcmp` 相等返回 `0`；排序时比较结果 `> 0` 交换指针，而非交换字符串内容.

</div>
<!-- slide data-notes="" -->

##### 程序改错 7 答案（单链表删除结点）

---

- FOUND 1：`Node *cur = head, prev = NULL;` → `Node *prev = NULL;`
- FOUND 2：`if (cur == NULL) return NULL;` → `if (cur == NULL) return head;`
- FOUND 3：`if (prev = NULL)` → `if (prev == NULL)`
- FOUND 4：`prev->next = cur;` → `prev->next = cur->next;`

输出：

```text
1 3
```

<!-- slide data-notes="" -->

##### 程序改错 8 答案（字符串反转与比较）

---

- FOUND 1：`for (i = 0; i <= n; i++)` → `for (i = 0; i < n; i++)`
- FOUND 2：`dst[i] = src[n - i];` → `dst[i] = src[n - 1 - i];`
- FOUND 3：`char s[6] = "abcdef";` → `char s[7] = "abcdef";`（或 `char s[] = "abcdef";`）
- FOUND 4：`strcmp(t, "fedcba") = 0` → `strcmp(t, "fedcba") == 0`

输出：`fedcba`，随后输出 `ok`.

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

<div class="ans" style="font-size:0.58em;line-height:1.25;text-align:left;">

```C
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(void) {
    char a[105], b[105];
    int res[110];
    if (scanf("%104s%104s", a, b) != 2) return 0;
    int la = (int)strlen(a), lb = (int)strlen(b);
    for (int i = 0; i < la; i++)
        if (!isdigit((unsigned char)a[i])) { printf("invalid input\n"); return 0; }
    for (int i = 0; i < lb; i++)
        if (!isdigit((unsigned char)b[i])) { printf("invalid input\n"); return 0; }

    int i = la - 1, j = lb - 1, k = 0, carry = 0;
    while (i >= 0 || j >= 0 || carry) {
        int s = carry;
        if (i >= 0) s += a[i--] - '0';
        if (j >= 0) s += b[j--] - '0';
        res[k++] = s % 10;
        carry = s / 10;
    }
    for (int t = k - 1; t >= 0; t--)
        printf("%d", res[t]);
    printf("\n");
    return 0;
}
```

测试：`123 89` → `212`；`99999999999999999999 1` → `100000000000000000000`.

</div>

<!-- slide data-notes="" -->

##### 程序设计 11 参考实现

---

<div class="ans" style="font-size:0.58em;line-height:1.26;text-align:left;">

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
    for (i = 0; i < m; i++)
        printf("%s %d\n", uniq[i], cnt[i]);
    return 0;
}
```

测试：`6 red blue red green blue red` → `red 3` / `blue 2` / `green 1`.

</div>

<!-- slide data-notes="" -->

##### 自测与常见失分点

---

- 阅读题：手写变量/指针表；递归题记录调用次数；宏展开注意多次求值.
- 填空/改错：先明确函数“原意”，再检查边界、返回值和指针更新.
- 编程题：先写输入/输出框架，再补核心函数；记得边界与进位.
- 文件：`fopen` 判 `NULL`；写完关闭 `fclose`.
- 自测：空串/单元素/全相同/重复值/多位数等边界都要覆盖.
