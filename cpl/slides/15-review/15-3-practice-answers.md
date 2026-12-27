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

## 专项训练题 · 参考答案

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)

<style>.ans pre code{font-size:11.5px!important;line-height:1.14!important;max-height:none!important;overflow:visible!important;}</style>

<!-- slide data-notes="" -->

##### 使用说明

---

- 对应练习卷：<a href="15-2-practice.html">15-2-practice.html</a>
- 建议先独立完成练习，再对照答案与测试要点.
- 程序设计题给出参考实现，解法不唯一；以功能、边界和输出格式正确为准.

<!-- slide data-notes="" -->

##### 程序阅读 1–2 答案

---

**1. 输出：**

```text
3 6 4 1 5 9 | 1
```

过程：`p` 指向 `a[1]`、`q` 指向 `a[4]`；`sum=1`，`a[1]` 变为 `1+5=6`；之后 `p` 指向 `a[3]`、`q` 指向 `a[2]`，条件 `p < q` 不成立，循环结束.

**2. 输出：**

```text
6 7
```

过程：`i=1` 触发 `continue`；`i=2` 执行 `s-=1`；`i=3` 执行 `s+=3`；`i=4` 跳过；`i=5` `s-=1`；`i=6` `s+=6`；最终 `i=6, s=7`.

<!-- slide data-notes="" -->

##### 程序阅读 3–4 答案

---

**3. 输出：**

```text
(1,2) (5,-2) (2,3) | -2
```

说明：`move(a+i, i, -i)` 依次修改三个点；乘积和为 `1*2 + 5*(-2) + 2*3 = -2`.

**4. 输出：**

```text
16 75
```

说明：`TWICE(x)` 展开为 `((x)+(x))`，每轮调用 `next_id()` 两次；循环中取到 `10..15`，和为 `75`；循环结束后下一次 `next_id()` 返回 `16`.

<!-- slide data-notes="" -->

##### 程序填空 5–6 答案

---

<div style="font-size:0.80em;line-height:1.38;text-align:left;">


**5. 文件与字符统计**

- 【1】`"r"`
- 【2】`fgetc(fp)`
- 【3】`isdigit((unsigned char)ch)`
- 【4】`fclose(fp)`

**6. 数组原地去重**

- 【1】`1`
- 【2】`k - 1`
- 【3】`k`
- 【4】`k`

说明：`k` 记录去重后有效长度；新元素与 `a[k-1]` 比较，不同则放到 `a[k]`.

</div>
<!-- slide data-notes="" -->

##### 程序改错 7 答案（数组循环左移）

---

- FOUND 1：`k = k / n;` → `k = k % n;`
- FOUND 2：`for (j = 0; j < n; j++)` → `for (j = 0; j < n - 1; j++)`
- FOUND 3：`a[n] = tmp;` → `a[n - 1] = tmp;`
- FOUND 4：`for (i = 0; i <= 6; i++)` → `for (i = 0; i < 6; i++)`

输出：

```text
3 4 5 6 1 2
```

<!-- slide data-notes="" -->

##### 程序改错 8 答案（文件读取与统计）

---

- FOUND 1：`fopen("data.txt", "w")` → `fopen("data.txt", "r")`
- FOUND 2：`if (fp = NULL)` → `if (fp == NULL)`
- FOUND 3：`while (fgets(line, 100, fp) == NULL)` → `while (fgets(line, 100, fp) != NULL)`
- FOUND 4：`printf("%d\n", line);` → `printf("%d\n", lines);`

说明：文件打开后必须检查 `fp == NULL`，循环读到 `NULL` 停止，最后输出 `lines`.

<!-- slide data-notes="" -->

##### 程序设计 9 参考实现

---

<div class="ans" style="font-size:0.60em;line-height:1.25;text-align:left;">

```C
#include <stdio.h>

int is_leap(int y) {
    return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
}

int days_in_month(int y, int m) {
    static int d[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if (m == 2 && is_leap(y)) return 29;
    return d[m];
}

int day_of_year(int y, int m, int d) {
    int i, s = 0;
    for (i = 1; i < m; i++) s += days_in_month(y, i);
    return s + d;
}

int main(void) {
    int y, m, d;
    if (scanf("%d%d%d", &y, &m, &d) != 3 ||
        y < 1 || m < 1 || m > 12 ||
        d < 1 || d > days_in_month(y, m)) {
        printf("invalid input\n");
        return 0;
    }
    printf("%d\n", day_of_year(y, m, d));
    return 0;
}
```

测试：`2024 3 1` → `61`；`2023 2 29` → `invalid input`.

</div>

<!-- slide data-notes="" -->

##### 程序设计 10 参考实现

---

<div class="ans" style="font-size:0.56em;line-height:1.22;text-align:left;">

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
    for (i = 0; i < m; i++)
        printf("%s\n", uniq[i]);
    return 0;
}
```

</div>

<!-- slide data-notes="" -->

##### 程序设计 11 参考实现

---

<div class="ans" style="font-size:0.56em;line-height:1.22;text-align:left;">

```C
#include <stdio.h>
#include <string.h>

typedef struct { char name[20]; int unit; int count; } Product;

int main(void) {
    int n, i, j;
    Product a[30], t;
    if (scanf("%d", &n) != 1 || n < 1 || n > 30) {
        printf("invalid input\n");
        return 0;
    }
    for (i = 0; i < n; i++)
        scanf("%19s%d%d", a[i].name, &a[i].unit, &a[i].count);

    for (i = 0; i < n - 1; i++)
        for (j = i + 1; j < n; j++)
            if (a[j].unit * a[j].count > a[i].unit * a[i].count ||
                (a[j].unit * a[j].count == a[i].unit * a[i].count &&
                 strcmp(a[j].name, a[i].name) < 0)) {
                t = a[i]; a[i] = a[j]; a[j] = t;
            }

    FILE *fp = fopen("stock.txt", "w");
    if (fp == NULL) { printf("file error\n"); return 1; }
    for (i = 0; i < n; i++) {
        int total = a[i].unit * a[i].count;
        printf("%s %d\n", a[i].name, total);
        fprintf(fp, "%s %d\n", a[i].name, total);
    }
    fclose(fp);
    return 0;
}
```

测试：`3 pen 5 10 bag 80 2 cup 12 5` → `bag 160` / `cup 60` / `pen 50`.

</div>

<!-- slide data-notes="" -->

##### 自测与常见失分点

---

- 阅读题：画变量/指针表；注意宏展开、静态变量、`continue` 跳转位置.
- 填空/改错：先明确函数原意，再检查文件模式、边界和返回.
- 编程题：先写输入校验与输出框架；文件题记得检查 `fopen` 并 `fclose`.
- 自测：空输入、单元素、边界值、重复值都要覆盖.
