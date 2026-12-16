---
presentation:
  margin: 0
  center: false
  transition: "convex"
  enableSpeakerNotes: true
  slideNumber: "c/t"
  navigationMode: "linear"
---

@import "../css/font-awesome-4.7.0/css/font-awesome.css"
@import "../css/theme/solarized.css"
@import "../css/logo.css"
@import "../css/font.css"
@import "../css/color.css"
@import "../css/margin.css"
@import "../css/table.css"
@import "../css/main.css"
@import "../plugin/zoom/zoom.js"
@import "../plugin/customcontrols/plugin.js"
@import "../plugin/customcontrols/style.css"
@import "../plugin/chalkboard/plugin.js"
@import "../plugin/chalkboard/style.css"
@import "../plugin/menu/menu.js"
@import "../js/anychart/anychart-core.min.js"
@import "../js/anychart/anychart-venn.min.js"
@import "../js/anychart/pastel.min.js"
@import "../js/anychart/venn-ml.js"

<!-- slide data-notes="" -->

<style>.lab3 pre code{font-size:14px!important;line-height:1.18!important;max-height:none!important;overflow:visible!important;} .lab3 pre{max-height:none!important;overflow:visible!important;} .lab3 code{font-size:0.92em;}</style>

<div class="bottom20"></div>

# 程序设计基础

<hr class="width50 center">

## 第三次 OJ 习题讲解

<div class="bottom8"></div>

### 计算机系 &nbsp;&nbsp; 杨已彪

<h4><a href="mailto:yangyibiao@nju.edu.cn">yangyibiao@nju.edu.cn</a></h4>

<!-- slide data-notes="" -->

##### 本讲提纲

---

<div class="lab3" style="font-size:0.72em;line-height:1.45;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
第三次 OJ 共五关：<b>循环处理整数位</b>、<b>有序枚举</b>与<b>过程模拟</b>。
</div>

<div style="display:flex;gap:12px;margin-top:10px;">

<div style="flex:1.1;padding:9px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>整数处理类</b><br>
第一关 丑数<br>
第二关 数位乘积<br>
第三关 整数翻转
</div>

<div style="flex:0.9;padding:9px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>模拟 / 找规律类</b><br>
第四关 环<br>
第五关 双环
</div>

</div>

<div style="margin-top:10px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
每题按 <b>题面与样例 → 思路 → 参考代码</b> 展开；先自己思考，再看代码。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 第一关 丑数：题面

---

<div class="lab3" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>任务：</b>丑数是只包含质因数 2、3、5 的正整数（即能写成 2<sup>x</sup>3<sup>y</sup>5<sup>z</sup>，x、y、z ≥ 0）。判断给定正整数 <code>n</code> 是否为丑数。
</div>

<div style="display:flex;gap:16px;margin-top:8px;">

<div style="flex:1;padding:7px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输入：</b>一个正整数 <code>n</code>（2 ≤ n ≤ 10000）<br>
<b>输出：</b>是丑数输出 <code>Yes</code>，否则输出 <code>No</code>
</div>

<div style="flex:1;padding:7px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>样例 1：</b><code>6</code> → <code>Yes</code><br>
6 = 2 × 3，只含质因数 2、3<br>
<b>样例 2：</b><code>14</code> → <code>No</code><br>
14 含质因数 7，不是丑数
</div>

</div>

<div style="margin-top:8px;padding:5px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>考察点：</b>循环与取模；反复除以 2、3、5。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 第一关 丑数：思路与代码

---

<div class="lab3" style="font-size:0.68em;line-height:1.40;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.05;min-width:0;">

```C
#include <stdio.h>

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1)
        return 1;

    while (n % 2 == 0) n /= 2;
    while (n % 3 == 0) n /= 3;
    while (n % 5 == 0) n /= 5;

    if (n == 1)
        printf("Yes\n");
    else
        printf("No\n");

    return 0;
}
```

</div>

<div style="flex:0.95;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>思路</b><br>
把 <code>n</code> 中所有因数 2、3、5 全部除掉：<br>
• 每次能整除就除以它，直到不能整除<br>
• 最后若剩下 1 → 只含 2、3、5 → <code>Yes</code><br>
• 否则还含其他质因数 → <code>No</code>
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b>用 <code>if</code> 只除一次不够，必须用 <code>while</code> 反复除；<code>n</code> 最终会被修改，无需保留原值。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 第二关 数位乘积：题面

---

<div class="lab3" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>任务：</b>输入正整数 <code>m</code>，重复以下操作：若 <code>m &lt; 10</code> 则输出并结束；否则令 <code>m</code> 等于它各位<b>非零数字</b>的乘积。
</div>

<div style="display:flex;gap:16px;margin-top:8px;">

<div style="flex:1;padding:7px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输入：</b>一个正整数 <code>m</code>（1 ≤ m ≤ 10000）<br>
<b>输出：</b>操作结束后的 <code>m</code>
</div>

<div style="flex:1;padding:7px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>样例：</b>输入 <code>12045</code> → 输出 <code>4</code><br>
（演示过程见下方）
</div>

</div>

<div style="margin-top:8px;padding:5px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>样例过程：</b>12045 → 1×2×4×5 = 40；40 → 4（0 不计）；4 &lt; 10，输出 <code>4</code>。<br>
<b>考察点：</b>嵌套循环 + <code>% 10</code> / <code>/ 10</code> 取每一位。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 第二关 数位乘积：思路与代码

---

<div class="lab3" style="font-size:0.68em;line-height:1.40;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.05;min-width:0;">

```C
#include <stdio.h>

int main(void)
{
    int m;
    if (scanf("%d", &m) != 1)
        return 1;

    while (m >= 10) {
        int prod = 1;
        int t = m;

        while (t > 0) {
            int d = t % 10;
            if (d != 0)
                prod *= d;
            t /= 10;
        }
        m = prod;
    }

    printf("%d\n", m);
    return 0;
}
```

</div>

<div style="flex:0.95;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>思路</b><br>
外层：只要 <code>m ≥ 10</code> 就继续变换<br>
内层：用 <code>t = m</code> 逐位取出数字<br>
• <code>d = t % 10</code> 取个位<br>
• <code>d != 0</code> 时才乘入 <code>prod</code><br>
• <code>t /= 10</code> 去掉个位<br>
最后 <code>m = prod</code> 进入下一轮
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b>直接把 <code>m</code> 拆位会丢失原值；用临时变量 <code>t</code> 保存；数字 0 不能乘进乘积。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 第三关 整数翻转：题面

---

<div class="lab3" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>任务：</b>输入一个 32 位有符号整数 <code>x</code>，输出将 <code>x</code> 的数字部分翻转后的整数；题目保证翻转后的数字不超出 32 位有符号整数范围。
</div>

<div style="display:flex;gap:16px;margin-top:8px;">

<div style="flex:1;padding:7px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输入：</b>一个 32 位有符号整数 <code>x</code><br>
<b>输出：</b>翻转后的整数
</div>

<div style="flex:1;padding:7px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>样例</b><br>
<code>123</code> → <code>321</code><br>
<code>-123</code> → <code>-321</code><br>
<code>-450</code> → <code>-54</code>（末尾 0 去掉）
</div>

</div>

<div style="margin-top:8px;padding:5px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>思路提示：</b>方法一：按整数翻转，构造新的数；方法二：按字符直接输出各位。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 整数翻转：方法一（整数构造）

---

<div class="lab3" style="font-size:0.68em;line-height:1.40;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.05;min-width:0;">

```C
#include <stdio.h>

int main(void)
{
    long long x;
    if (scanf("%lld", &x) != 1)
        return 1;

    int neg = 0;
    if (x < 0) {
        neg = 1;
        x = -x;
    }

    long long r = 0;
    while (x > 0) {
        r = r * 10 + x % 10;
        x /= 10;
    }

    if (neg) r = -r;
    printf("%lld\n", r);
    return 0;
}
```

</div>

<div style="flex:0.95;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>思路</b><br>
• 先记录符号，把负数转为正数处理<br>
• 每次取个位 <code>x % 10</code>，接到结果末尾：<code>r = r * 10 + d</code><br>
• 去掉个位：<code>x /= 10</code><br>
• 最后根据符号还原
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b><code>r</code> 初始为 0；<code>r * 10</code> 注意溢出（本题保证结果在 32 位内，用 <code>long long</code> 更稳妥）。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 整数翻转：方法二（逐位输出）

---

<div class="lab3" style="font-size:0.68em;line-height:1.40;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.05;min-width:0;">

```C
#include <stdio.h>

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1)
        return 1;

    if (n < 0) {
        printf("-");
        n = -n;
    } else if (n == 0) {
        printf("0");
        return 0;
    }

    int a;
    do {
        a = n % 10;
        n /= 10;
    } while (a == 0);     /* 先去掉末尾的 0 */

    printf("%d", a);
    while (n > 0) {
        printf("%d", n % 10);
        n /= 10;
    }
    return 0;
}
```

</div>

<div style="flex:0.95;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>思路</b><br>
• 不构造新整数，直接按数字顺序输出<br>
• 先输出负号（若有）<br>
• 单独处理 <code>n == 0</code><br>
• 用 <code>do-while</code> 跳过末尾的 0<br>
• 剩余数字逐位 <code>% 10</code> 输出
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b><code>n == 0</code> 要单独输出；末尾的 0 不能输出；用 <code>do-while</code> 保证至少取一次。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 第四关 环：题面

---

<div class="lab3" style="font-size:0.66em;line-height:1.40;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:16px;">

<div style="flex:1.25;min-width:0;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>规则：</b><code>n</code> 个格子围成圆环（编号 0..n−1）。从 <code>k</code> 出发，初始向前走，走 <code>m</code> 步；每次走到第 0 格（起点除外）就<b>转换方向</b>。
</div>

<div style="margin-top:6px;padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输入：</b>三个整数 <code>n k m</code>（4 ≤ n ≤ 100，0 ≤ k ≤ n−1，0 ≤ m ≤ 10000）<br>
<b>输出：</b>走 <code>m</code> 步后到达的格子编号<br>
<b>样例：</b><code>4 3 2</code> → <code>3</code><br>
过程：3 →(向前) 0（掉头）→(向后) 3
</div>

<div style="margin-top:6px;padding:5px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>考察点：</b>模拟（维护方向状态）或找规律（周期与奇偶性）。
</div>

</div>

<div style="flex:0.75;min-width:0;text-align:center;">
<img src="img/sy-4-huan.png" style="width:70%;max-width:220px;height:auto;">
<div style="font-size:0.85em;color:#586e75;">圆环示意图</div>
</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 环：思路一 公式法

---

<div class="lab3" style="font-size:0.68em;line-height:1.40;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.0;min-width:0;">

```C
#include <stdio.h>

int main(void)
{
    int n, k, m;
    if (scanf("%d%d%d", &n, &k, &m) != 3)
        return 1;

    int d = (k + m) / n;
    int r = (k + m) % n;

    if (r == 0)
        printf("0\n");
    else
        printf("%d\n", d % 2 == 0 ? r : n - r);

    return 0;
}
```

</div>

<div style="flex:1.0;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>思路</b><br>
先暂时按“一直向前”走 <code>k + m</code> 格：<br>
• <code>d = (k + m) / n</code>：经过 0 的次数<br>
• <code>r = (k + m) % n</code>：最后一次后的位置<br>
• <code>r == 0</code>：正好停在 0，输出 0<br>
• <code>d</code> 为偶数：方向与初始同向 → <code>r</code><br>
• <code>d</code> 为奇数：方向反向 → <code>n − r</code>
</div>

<div style="margin-top:6px;padding:5px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>验证：</b><code>n=4, k=3, m=2</code> → d=1, r=1，d 为奇数 → 4−1 = 3 ✓
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 环：思路二 模拟法

---

<div class="lab3" style="font-size:0.68em;line-height:1.38;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.05;min-width:0;">

```C
#include <stdio.h>

int main(void)
{
    int n, k, m;
    scanf("%d%d%d", &n, &k, &m);

    int forward = 1;      /* 1: 向前, 0: 向后 */

    while (m > 0) {
        if (forward) {
            if (k == n - 1) {
                k = 0;
                forward = 0;
            } else {
                k++;
            }
        } else {
            if (k == 0) {
                k = n - 1;
            } else if (k == 1) {
                k = 0;
                forward = 1;
            } else {
                k--;
            }
        }
        m--;
    }

    printf("%d\n", k);
    return 0;
}
```

</div>

<div style="flex:0.95;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>思路</b><br>
用 <code>forward</code> 记录方向：<br>
• 向前：<code>n-1 → 0</code> 时掉头<br>
• 向后：<code>0 → n-1</code> 继续向后；<code>1 → 0</code> 时掉头<br>
• 每走一步 <code>m--</code>
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b>到达 0 与离开 0 是两种不同情况；起点在 0 时不掉头。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 第五关 双环：题面

---

<div class="lab3" style="font-size:0.66em;line-height:1.40;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>规则：</b>左环有 <code>n1</code> 个格子、右环有 <code>n2</code> 个格子，编号 0 的格子由两环共用；位置记为 <code>(k, p)</code>，<code>p=0</code> 表示左环，<code>p=1</code> 表示右环。只能向前走。
</div>

<div style="display:flex;gap:16px;margin-top:7px;">

<div style="flex:1.25;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>走法：</b><br>
• 在左环第 0 格向前 → 右环第 1 格；在右环第 0 格向前 → 左环第 1 格<br>
• 左环 <code>n1-1</code> 向前 → 第 0 格左边；右环 <code>n2-1</code> 向前 → 第 0 格右边<br>
• 其余位置 <code>k → k+1</code>
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>输入：</b><code>n1 n2 k p m</code>　<b>输出：</b>走 <code>m</code> 步后的 <code>k' p'</code><br>
<b>样例：</b><code>4 5 3 0 2</code> → <code>1 1</code>
（(3,0) → (0,0) → (1,1)）
</div>

</div>

<div style="flex:0.75;min-width:0;text-align:center;">
<img src="img/sy-5-shuanghuan.png" style="width:96%;max-width:260px;height:auto;">
</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 第五关 双环：思路与代码

---

<div class="lab3" style="font-size:0.68em;line-height:1.40;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.05;min-width:0;">

```C
#include <stdio.h>

int main(void)
{
    int n1, n2, k, p, m;
    if (scanf("%d%d%d%d%d", &n1, &n2, &k, &p, &m) != 5)
        return 1;

    while (m > 0) {
        if (k == 0)
            p = 1 - p;        /* 在公共第 0 格，换到另一环 */

        k++;                  /* 向前走一步 */

        if (p == 0 && k == n1)
            k = 0;
        if (p == 1 && k == n2)
            k = 0;

        m--;
    }

    printf("%d %d\n", k, p);
    return 0;
}
```

</div>

<div style="flex:0.95;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>思路</b><br>
每一步只需处理三件事：<br>
1. 若在 <code>k == 0</code>，切换 <code>p</code>（哪一环）<br>
2. <code>k++</code> 前进一步<br>
3. 若超出当前环编号范围，<code>k = 0</code> 回到公共格
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b>第 0 格共用，到达 0 后下一轮先换环再前进；<code>p=0</code> 与 <code>p=1</code> 的边界分别是 <code>n1</code>、<code>n2</code>。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 小结：整数处理与模拟

---

<div class="lab3" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="display:flex;gap:12px;">

<div style="flex:1;padding:8px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>取位与翻转</b><br>
<code>d = n % 10</code> 取个位<br>
<code>n /= 10</code> 去个位<br>
<code>r = r * 10 + d</code> 构造翻转数
</div>

<div style="flex:1;padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>循环与边界</b><br>
反复操作直到条件不成立<br>
注意 0、负数、末尾 0<br>
用临时变量保护原值
</div>

</div>

<div style="display:flex;gap:12px;margin-top:8px;">

<div style="flex:1;padding:8px 11px;background:#eef4e6;border-left:4px solid #859900;border-radius:6px;">
<b>模拟题</b><br>
明确状态（方向 <code>forward</code> / 环编号 <code>p</code>）<br>
写清每一步的状态转移，再翻译成循环
</div>

<div style="flex:1;padding:8px 11px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:6px;">
<b>调试方法</b><br>
用小样例手算一遍，与程序逐步输出对照；先保证逻辑，再优化写法。
</div>

</div>

<div style="margin-top:9px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>课后练习：</b>把“环”的两种写法都实现一遍，比较公式法与模拟法的差别；再把“双环”的 <code>m</code> 改大测试效率。
</div>

</div>

---
