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

<style>.lab2 pre code{font-size:13.5px!important;line-height:1.17!important;max-height:none!important;overflow:visible!important;} .lab2 pre{max-height:none!important;overflow:visible!important;} .lab2 code{font-size:0.92em;}</style>

<div class="bottom20"></div>

# 程序设计基础

<hr class="width50 center">

## 上机实验 第二次：循环进阶

<div class="bottom8"></div>

### 计算机系 &nbsp;&nbsp; 杨已彪

<h4><a href="mailto:yangyibiao@nju.edu.cn">yangyibiao@nju.edu.cn</a></h4>

<!-- slide data-notes="" -->

##### 本讲提纲

---

<div class="lab2" style="font-size:0.72em;line-height:1.45;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
本次上机主题：<b>用循环维护多个状态、用嵌套循环判断素数</b>。
</div>

<div style="display:flex;gap:14px;margin-top:10px;">

<div style="flex:1;padding:9px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>① 循环易错点</b><br>
循环变量初值、边界与更新<br>
<code>break</code> / 标志变量的用法
</div>

<div style="flex:1;padding:9px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>② 第二大与第二小</b><br>
一次遍历维护四个量<br>
注意更新顺序与初值
</div>

<div style="flex:1;padding:9px 11px;background:#eef4e6;border-left:4px solid #859900;border-radius:6px;">
<b>③ 找素数</b><br>
枚举 <code>2..n</code>，逐个试除<br>
嵌套循环与 <code>break</code>
</div>

</div>

<div style="margin-top:10px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
每道题按 <b>题面与样例 → 思路 → 参考代码 → 易错点</b> 展开，先自己写再对照。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 循环易错点回顾

---

<div class="lab2" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="display:flex;gap:14px;">

<div style="flex:1;padding:8px 11px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:6px;">
<b>写法问题</b><br>
<div style="margin-top:4px;">• 循环条件里把 <code>==</code> 写成 <code>=</code></div>
<div style="margin-top:4px;">• <code>for</code> 的循环变量边界差一（如 <code>i &lt;= n</code> 与 <code>i &lt; n</code>）</div>
<div style="margin-top:4px;">• 忘记更新循环变量，或更新位置写错</div>
<div style="margin-top:4px;">• <code>break</code> 只会跳出<b>当前这一层</b>循环</div>
</div>

<div style="flex:1;padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>逻辑问题</b><br>
<div style="margin-top:4px;">• 标志变量没有在<b>每轮</b>重置（如 <code>is_prime = 1</code>）</div>
<div style="margin-top:4px;">• 循环结束后才判断，但循环内没有保存结果</div>
<div style="margin-top:4px;">• 初值设置不当：最值问题要考虑数据范围的边界</div>
<div style="margin-top:4px;">• <code>scanf</code> 忘记 <code>&amp;</code> 或读入失败未检查</div>
</div>

</div>

<div style="margin-top:8px;padding:5px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>调试方法：</b>在循环内打印关键变量（如当前元素、当前最大值、标志值），对照样例一步步核对。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 第二大与第二小：题面

---

<div class="lab2" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>任务：</b>给定 <code>n</code> 个互不相同的整数，求其中的<b>第二大</b>与<b>第二小</b>的数。
</div>

<div style="display:flex;gap:16px;margin-top:8px;">

<div style="flex:1;padding:7px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输入</b><br>
第一行：<code>n</code>（2 ≤ n ≤ 100）<br>
第二行：<code>n</code> 个互不相同的整数，范围 −10<sup>8</sup> ~ 10<sup>8</sup>
</div>

<div style="flex:1;padding:7px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>输出</b><br>
两个整数：<b>第二大</b>的数，<b>第二小</b>的数
</div>

</div>

<div style="margin-top:8px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>样例输入：</b><br>
<code>10</code><br>
<code>11 44 22 33 99 88 77 0 66 55</code><br>
<b>样例输出：</b><code>88 11</code><br>
<b>考察点：</b>一次遍历维护多个最值，注意更新顺序。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 第二大与第二小：思路

---

<div class="lab2" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
维护四个变量：<code>max1, max2</code>（最大、次大）与 <code>min1, min2</code>（最小、次小）；每读入一个数就尝试更新。
</div>

<div style="display:flex;gap:14px;margin-top:8px;">

<div style="flex:1;padding:8px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>更新最大值与次大值</b><br>
若 <code>t &gt; max1</code>：<br>
&nbsp;&nbsp;<code>max2 = max1; max1 = t;</code><br>
否则若 <code>t &gt; max2</code>：<br>
&nbsp;&nbsp;<code>max2 = t;</code>
</div>

<div style="flex:1;padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>更新最小值与次小值</b><br>
若 <code>t &lt; min1</code>：<br>
&nbsp;&nbsp;<code>min2 = min1; min1 = t;</code><br>
否则若 <code>t &lt; min2</code>：<br>
&nbsp;&nbsp;<code>min2 = t;</code>
</div>

</div>

<div style="margin-top:8px;padding:5px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>初值：</b>数据在 ±10<sup>8</sup> 内，可取 <code>INF = 1000000001</code>，令 <code>max1 = max2 = -INF</code>，<code>min1 = min2 = INF</code>。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 第二大与第二小：参考代码

---

<div class="lab2" style="font-size:0.68em;line-height:1.40;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.12;min-width:0;">

```C
#include <stdio.h>

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1)
        return 1;

    const int INF = 1000000001;
    int max1 = -INF, max2 = -INF;
    int min1 = INF, min2 = INF;

    for (int i = 0; i < n; i++) {
        int t;
        scanf("%d", &t);

        if (t > max1) {
            max2 = max1;
            max1 = t;
        } else if (t > max2) {
            max2 = t;
        }

        if (t < min1) {
            min2 = min1;
            min1 = t;
        } else if (t < min2) {
            min2 = t;
        }
    }

    printf("%d %d\n", max2, min2);
    return 0;
}
```

</div>

<div style="flex:0.88;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>要点</b><br>
• 互不相同 → 用 <code>else if</code> 即可<br>
• 先移动旧的最大值再写入新的最大值<br>
• 每次读入一个数就更新，时间复杂度 O(n)
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b>写成 <code>max2 = t; max1 = t;</code> 会丢掉原来的 <code>max1</code>；初值不能取 0（数据可能全为负数）。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 找素数：题面

---

<div class="lab2" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>任务：</b>给定大于 1 的正整数 <code>n</code>，按从小到大输出所有不超过 <code>n</code> 的素数，每个占一行。
</div>

<div style="display:flex;gap:16px;margin-top:8px;">

<div style="flex:1;padding:7px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输入</b><br>
一个正整数 <code>n</code>（2 ≤ n ≤ 200）
</div>

<div style="flex:1;padding:7px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>输出</b><br>
≤ n 的所有素数，每行一个
</div>

</div>

<div style="margin-top:8px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>样例：</b>输入 <code>9</code> → 输出<br>
<code>2</code><br><code>3</code><br><code>5</code><br><code>7</code><br>
<b>考察点：</b>嵌套循环与试除；<b>提示：</b>素数是大于 1 且除了 1 和自身外没有其他因数的整数。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 找素数：思路与参考代码

---

<div class="lab2" style="font-size:0.68em;line-height:1.40;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
外层枚举 <code>x = 2..n</code>；内层用 <code>d = 2..√x</code> 试除，能整除则 <code>x</code> 不是素数。
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:7px;">

<div style="flex:1.1;min-width:0;">

```C
#include <stdio.h>

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1)
        return 1;

    for (int x = 2; x <= n; x++) {
        int is_prime = 1;

        for (int d = 2; d * d <= x; d++) {
            if (x % d == 0) {
                is_prime = 0;
                break;
            }
        }

        if (is_prime)
            printf("%d\n", x);
    }
    return 0;
}
```

</div>

<div style="flex:0.9;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>要点</b><br>
• <code>is_prime</code> 在每个 <code>x</code> 开始时重置为 1<br>
• 找到因数后 <code>break</code> 跳出内层循环<br>
• <code>d * d &lt;= x</code> 等价于 <code>d &lt;= √x</code>，避免浮点误差
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b><code>break</code> 只跳出内层；置 <code>is_prime = 0</code> 后才能区分“试完”与“提前退出”。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 小结与上机检查

---

<div class="lab2" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="display:flex;gap:12px;">

<div style="flex:1;padding:8px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>多状态维护</b><br>
先确定每个变量的含义与初值；更新时注意先后顺序，避免覆盖旧值。
</div>

<div style="flex:1;padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>嵌套循环</b><br>
外层控制枚举对象，内层负责判断；<code>break</code> 只影响当前层。
</div>

</div>

<div style="display:flex;gap:12px;margin-top:8px;">

<div style="flex:1;padding:8px 11px;background:#eef4e6;border-left:4px solid #859900;border-radius:6px;">
<b>边界与规模</b><br>
看数据范围选初值与类型；<code>n = 2</code>、全负数、全正数都要测试。
</div>

<div style="flex:1;padding:8px 11px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:6px;">
<b>调试建议</b><br>
先跑样例，再打印循环中的关键变量；确认每一步都与手算一致。
</div>

</div>

<div style="margin-top:9px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>课后练习：</b>把“找素数”改成函数 <code>int is_prime(int x)</code>，再求 2..n 中素数的个数与总和。
</div>

</div>

---
