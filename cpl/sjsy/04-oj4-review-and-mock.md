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

<style>.lab4 pre code{font-size:13px!important;line-height:1.14!important;max-height:none!important;overflow:visible!important;} .lab4 pre{max-height:none!important;overflow:visible!important;} .lab4 code{font-size:0.92em;}</style>

<div class="bottom20"></div>

# 程序设计基础

<hr class="width50 center">

## 第四次 OJ 习题与模拟测试讲解

<div class="bottom8"></div>

### 计算机系 &nbsp;&nbsp; 杨已彪

<h4><a href="mailto:yangyibiao@nju.edu.cn">yangyibiao@nju.edu.cn</a></h4>

<!-- slide data-notes="" -->

##### 本讲提纲

---

<div class="lab4" style="font-size:0.72em;line-height:1.45;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
本次讲解：<b>第四次 OJ 五道关卡 + 模拟测试两道题</b>，重点是<b>数位处理、枚举与函数拆分</b>。
</div>

<div style="display:flex;gap:12px;margin-top:10px;">

<div style="flex:1.1;padding:9px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>OJ 五关</b><br>
第一关 等差数列判断<br>
第二关 同类等差数的和<br>
第三关 消灭奇偶<br>
第四关 人脸检测评价指标<br>
第五关 数字友好度
</div>

<div style="flex:0.9;padding:9px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>模拟测试</b><br>
质数 Plus<br>
不定方程
</div>

</div>

<div style="margin-top:10px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
每题统一按 <b>题面与样例 → 思路 → 参考代码</b> 展开；注意函数拆分与 <code>long long</code> 的使用。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 第一关 等差数列判断：题面

---

<div class="lab4" style="font-size:0.67em;line-height:1.42;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>定义：</b>不小于 10 的整数 <code>x</code> 称为“等差数”，当且仅当：<br>
• 十进制表示中不含 0；<br>
• 任意相邻两位“前一位 − 后一位”的差都相同且不为 0。<br>
<b>类别：</b>若首位与末位之和为 <code>p</code>，则 <code>x</code> 属于第 <code>p</code> 类。
</div>

<div style="display:flex;gap:14px;margin-top:7px;">

<div style="flex:1.05;padding:6px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输入：</b><code>n</code> 个待判断的非负整数，第一行 <code>n</code>，接下来 <code>n</code> 行每行一个 <code>x</code>（1 ≤ n ≤ 6000，0 ≤ x ≤ 2×10<sup>9</sup>）<br>
<b>输出：</b><code>n</code> 行，每行输出类别 <code>p</code>；不是等差数输出 <code>-1</code>
</div>

<div style="flex:0.95;padding:6px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>样例</b><br>
<code>135</code>：1−3=−2，3−5=−2 → 类 1+5=<code>6</code><br>
<code>102</code>：含 0 → <code>-1</code><br>
<code>123</code>：1−2=2−3=−1 → 类 1+3=<code>4</code>
</div>

</div>

<div style="margin-top:7px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>要求：</b>定义函数 <code>judge(x)</code>：是等差数返回类别 <code>p</code>，否则返回 <code>-1</code>。注意两位数的差不为 0；数据较大用 <code>long long</code>。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 第一关 等差数列判断：思路与代码

---

<div class="lab4" style="font-size:0.66em;line-height:1.38;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:16px;">

<div style="flex:1.15;min-width:0;">

```C
#include <stdio.h>

int judge(long long x)
{
    if (x < 10) return -1;

    int last = x % 10;          /* 末位 */
    if (last == 0) return -1;
    x /= 10;

    int prev = x % 10;          /* 倒数第二位 */
    if (prev == 0) return -1;
    int diff = prev - last;
    if (diff == 0) return -1;
    x /= 10;

    while (x > 0) {
        int d = x % 10;
        if (d == 0) return -1;
        if (d - prev != diff) return -1;
        prev = d;
        x /= 10;
    }
    return prev + last;         /* 首位 + 末位 */
}
```

</div>

<div style="flex:0.85;min-width:0;">

<div style="padding:5px 8px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>思路</b><br>
• 从右向左取出每一位<br>
• 任何一位为 0 → 返回 -1<br>
• 相邻两位的差必须都等于 <code>diff</code>，且 <code>diff ≠ 0</code><br>
• 循环结束后 <code>prev</code> 即首位，返回 <code>prev + last</code>
</div>

<div style="margin-top:5px;padding:5px 8px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b><code>x</code> 用 <code>long long</code>；别忘了判断前导位为 0；<code>diff</code> 必须在读入第二位时初始化。
</div>

</div>

</div>

<div style="margin-top:4px;padding:4px 8px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<code>main</code> 中读入 <code>n</code>，循环 <code>n</code> 次读入 <code>x</code> 并输出 <code>judge(x)</code>；每次判断 O(位数)。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 第二关 同类等差数的和：题面

---

<div class="lab4" style="font-size:0.68em;line-height:1.42;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>任务：</b>给定类别号 <code>p</code>，求类别号为 <code>p</code> 的所有等差数中：<br>
① 所有等差数的和；② 其中<b>首位大于末位</b>的那些等差数的和。不存在时输出两个 <code>-1</code>。
</div>

<div style="display:flex;gap:14px;margin-top:7px;">

<div style="flex:1;padding:6px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输入：</b>一个整数 <code>p</code>（0 ≤ p ≤ 10<sup>4</sup>）<br>
<b>输出：</b>一行两个整数，用空格隔开
</div>

<div style="flex:1;padding:6px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>样例：</b>输入 <code>17</code><br>
输出 <code>187 98</code><br>
（17 类有 89 和 98：和 187；首位 &gt; 末位的是 98）
</div>

</div>

<div style="margin-top:7px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>思路提示：</b>枚举首位 <code>f</code> 和末位 <code>l</code>（1..9，且 f+l=p），再枚举公差 <code>g</code>；用 <code>generate(f,l,g)</code> 构造对应的等差数。注意 <code>p ≥ 18</code> 时无解。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 第二关 同类等差数的和：思路与代码

---

<div class="lab4" style="font-size:0.66em;line-height:1.38;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>枚举：</b>首位 <code>f</code> 与末位 <code>l</code>（1..9，<code>f+l=p</code>）；再枚举公差 <code>g</code>，用 <code>make_num</code> 生成对应的等差数并累加。
</div>

<div style="display:flex;align-items:flex-start;gap:16px;margin-top:6px;">

<div style="flex:0.9;min-width:0;">

<div class="col-label">生成等差数 make_num</div>

```C
long long make_num(int f, int l, int g)
{
    long long num = f;
    int steps = (f > l ? f - l : l - f) / g;
    int cur = f;
    while (steps-- > 0) {
        cur = (f > l) ? cur - g : cur + g;
        num = num * 10 + cur;
    }
    return num;
}
```

</div>

<div style="flex:1.1;min-width:0;">

<div class="col-label">主程序：枚举并求和</div>

```C
int main(void)
{
    int p;
    if (scanf("%d", &p) != 1) return 1;
    if (p >= 18) { printf("-1 -1\n"); return 0; }

    long long sum = 0, sum_gt = 0;
    for (int f = 1; f <= 9; f++) {
        for (int l = 1; l <= 9; l++) {
            if (f + l != p) continue;
            int diff = f > l ? f - l : l - f;
            if (diff == 0) continue;
            for (int g = 1; g <= diff; g++) {
                if (diff % g != 0) continue;
                long long num = make_num(f, l, g);
                sum += num;
                if (f > l) sum_gt += num;
            }
        }
    }
    printf("%lld %lld\n",
           sum ? sum : -1, sum_gt ? sum_gt : -1);
    return 0;
}
```

</div>

</div>

<div style="margin-top:5px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>要点：</b><code>f + l == p</code> 且 <code>f ≠ l</code>；<code>g</code> 必须整除 <code>|f−l|</code>；<code>f &gt; l</code> 时同时累加到第二个和；<code>p ≥ 18</code> 直接输出两个 <code>-1</code>。<b>易错：</b>累加和可能超过 <code>int</code>，用 <code>long long</code>。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 第三关 消灭奇偶：题面

---

<div class="lab4" style="font-size:0.66em;line-height:1.42;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
对非负整数 <code>x</code> 定义 5 种变换：
</div>

<div style="display:flex;gap:12px;margin-top:7px;">

<div style="flex:1.1;min-width:0;padding:6px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>f(x)</b> = min{ x + ⌊x/10⌋ + 123456, 2×10<sup>9</sup> − x }<br>
<b>g(x)</b>：去掉 <code>x</code> 十进制中的奇数数字，保留偶数数字<br>
（如 1234 → 24；只剩奇数 → 0）<br>
<b>h(x)</b>：去掉偶数数字，保留奇数数字<br>
（如 1234 → 13；只剩偶数 → 0）
</div>

<div style="flex:0.9;min-width:0;padding:6px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>p(x) = h(f(g(x)))</b><br>
<b>q(x) = g(f(h(x)))</b><br>
输入 <code>x m</code>，再输入 <code>m</code> 个变换字符（f/g/h/p/q），每次对 <code>x</code> 做对应变换并输出结果。
</div>

</div>

<div style="margin-top:7px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>输入：</b>第一行 <code>x m</code>（1 ≤ m ≤ 6000，0 ≤ x ≤ 2×10<sup>8</sup>）<br>
<b>第二行：</b><code>m</code> 个字符，用空格分隔；<b>输出：</b><code>m</code> 行，每行一个结果<br>
<b>考察点：</b>把每种变换写成独立函数，再用循环/分支组合；结果用 <code>long long</code>。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 第三关 消灭奇偶：辅助函数 f / g / h

---

<div class="lab4" style="font-size:0.68em;line-height:1.38;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.1;min-width:0;">

```C
long long f(long long x)
{
    long long a = x + x / 10 + 123456;
    long long b = 2000000000LL - x;
    return a < b ? a : b;
}

long long g(long long x)   /* 保留偶数位 */
{
    long long sum = 0, place = 1;
    while (x > 0) {
        int d = x % 10;
        if (d % 2 == 0) {
            sum += d * place;
            place *= 10;
        }
        x /= 10;
    }
    return sum;
}

long long h(long long x)   /* 保留奇数位 */
{
    long long sum = 0, place = 1;
    while (x > 0) {
        int d = x % 10;
        if (d % 2 == 1) {
            sum += d * place;
            place *= 10;
        }
        x /= 10;
    }
    return sum;
}
```

</div>

<div style="flex:0.9;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>思路</b><br>
• <code>f</code> 直接按定义计算两个候选值取较小者<br>
• <code>g</code> / <code>h</code> 从个位开始扫描：<br>
&nbsp;&nbsp;保留符合条件的数字，用 <code>place</code> 记录当前位权<br>
• 不满足条件的数字直接跳过<br>
• 前导零自然被忽略（如 1234→24）
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b><code>2e9</code> 是 <code>double</code>，写成 <code>2000000000LL</code>；组合函数不要写错顺序。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 第三关 消灭奇偶：组合与主程序

---

<div class="lab4" style="font-size:0.68em;line-height:1.38;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.1;min-width:0;">

```C
long long p(long long x)
{
    return h(f(g(x)));
}

long long q(long long x)
{
    return g(f(h(x)));
}

int main(void)
{
    long long x;
    int m;
    if (scanf("%lld%d", &x, &m) != 2)
        return 1;

    for (int i = 0; i < m; i++) {
        char c;
        scanf(" %c", &c);
        if (c == 'f') x = f(x);
        else if (c == 'g') x = g(x);
        else if (c == 'h') x = h(x);
        else if (c == 'p') x = p(x);
        else if (c == 'q') x = q(x);
        printf("%lld\n", x);
    }
    return 0;
}
```

</div>

<div style="flex:0.9;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>要点</b><br>
• 组合函数直接复用 <code>f/g/h</code>，不要重复写逻辑<br>
• <code>scanf(" %c", &amp;c)</code> 的空格跳过空白字符<br>
• 每次变换后立刻更新 <code>x</code> 并输出<br>
• 使用 <code>long long</code> 避免中间结果溢出
</div>

<div style="margin-top:6px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>优点：</b>把“定义”逐条翻译成函数，组合关系一目了然，也更容易单独调试每个变换。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 第四关 人脸检测评价指标：题面

---

<div class="lab4" style="font-size:0.68em;line-height:1.42;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>任务：</b>给定两个矩形框（左下角坐标、右上角坐标），求它们<b>重叠部分的面积</b>。
</div>

<div style="display:flex;align-items:flex-start;gap:16px;margin-top:7px;">

<div style="flex:1.15;min-width:0;">

<div style="padding:6px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输入：</b>两行，每行四个整数 <code>x1 y1 x2 y2</code>，分别表示左下角和右上角坐标（−10<sup>4</sup> ≤ 坐标 ≤ 10<sup>4</sup>）；第一行是检测框，第二行是真实框。<br>
<b>输出：</b>重叠部分的面积（一个整数）
</div>

<div style="margin-top:6px;padding:6px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>样例：</b><br>
检测框 <code>0 0 4 4</code><br>
真实框 <code>2 2 5 5</code><br>
重叠区域为 [2,4]×[2,4]，面积 <code>4</code>
</div>

</div>

<div style="flex:0.85;min-width:0;text-align:center;">
<svg viewBox="0 0 360 215" style="display:block;width:100%;max-width:340px;height:auto;margin:0 auto;" role="img" aria-label="两个矩形框的重叠区域">
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <line x1="60" y1="20" x2="60" y2="180" stroke="#93a1a1" stroke-width="1"/>
    <line x1="60" y1="180" x2="220" y2="180" stroke="#93a1a1" stroke-width="1"/>
    <g stroke="#d6d6c8" stroke-width="1">
      <line x1="92" y1="20" x2="92" y2="180"/><line x1="124" y1="20" x2="124" y2="180"/>
      <line x1="156" y1="20" x2="156" y2="180"/><line x1="188" y1="20" x2="188" y2="180"/>
      <line x1="220" y1="20" x2="220" y2="180"/>
      <line x1="60" y1="148" x2="220" y2="148"/><line x1="60" y1="116" x2="220" y2="116"/>
      <line x1="60" y1="84" x2="220" y2="84"/><line x1="60" y1="52" x2="220" y2="52"/>
      <line x1="60" y1="20" x2="220" y2="20"/>
    </g>
    <g font-size="10" fill="#586e75">
      <text x="58" y="197">0</text><text x="90" y="197">1</text><text x="122" y="197">2</text>
      <text x="154" y="197">3</text><text x="186" y="197">4</text><text x="218" y="197">5</text>
      <text x="48" y="184">0</text><text x="48" y="152">1</text><text x="48" y="120">2</text>
      <text x="48" y="88">3</text><text x="48" y="56">4</text><text x="48" y="24">5</text>
    </g>
    <rect x="60" y="52" width="128" height="128" fill="#268bd2" fill-opacity="0.12" stroke="#268bd2" stroke-width="2"/>
    <rect x="124" y="20" width="96" height="96" fill="#dc322f" fill-opacity="0.10" stroke="#dc322f" stroke-width="2"/>
    <rect x="124" y="52" width="64" height="64" fill="#859900" fill-opacity="0.35" stroke="#859900" stroke-width="2" stroke-dasharray="4 3"/>
    <text x="72" y="70" font-size="14" font-weight="700" fill="#268bd2">A</text>
    <text x="200" y="36" font-size="14" font-weight="700" fill="#dc322f">B</text>
    <text x="156" y="99" font-size="12" fill="#586e75" text-anchor="middle">重叠</text>
  </g>
</svg>
<div style="font-size:0.85em;color:#586e75;line-height:1.35;">
蓝框 A：检测框 (0,0)–(4,4)<br>
红框 B：真实框 (2,2)–(5,5)<br>
绿框：重叠 [2,4]×[2,4]，面积 4
</div>
</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 第四关 人脸检测评价指标：思路与代码

---

<div class="lab4" style="font-size:0.68em;line-height:1.38;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:16px;">

<div style="flex:1.1;min-width:0;">

```C
#include <stdio.h>

long long max(long long a, long long b)
{
    return a > b ? a : b;
}

long long min(long long a, long long b)
{
    return a < b ? a : b;
}

int main(void)
{
    long long ax1, ay1, ax2, ay2;
    long long bx1, by1, bx2, by2;

    scanf("%lld%lld%lld%lld", &ax1, &ay1, &ax2, &ay2);
    scanf("%lld%lld%lld%lld", &bx1, &by1, &bx2, &by2);

    long long w = min(ax2, bx2) - max(ax1, bx1);
    long long h = min(ay2, by2) - max(ay1, by1);

    if (w < 0) w = 0;
    if (h < 0) h = 0;

    printf("%lld\n", w * h);
    return 0;
}
```

</div>

<div style="flex:0.9;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>思路</b><br>
重叠矩形的左右边界：<br>
&nbsp;&nbsp;左 = max(ax1, bx1)<br>
&nbsp;&nbsp;右 = min(ax2, bx2)<br>
上下边界同理；<br>
宽度 = 右 − 左，高度 = 上 − 下；小于 0 时取 0，面积为 <code>w * h</code>。
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>不要逐格枚举：</b>坐标范围达 2×10<sup>4</sup>，逐格循环会超时；用公式 O(1) 完成。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 第五关 数字友好度：题面

---

<div class="lab4" style="font-size:0.68em;line-height:1.42;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>定义：</b>两个数字 <code>a、b</code> 的友好度 = 它们之间（含端点）所有质数的和 ÷ <code>a×b</code>；若其间没有质数，则友好度为 <code>1 ÷ (a×b)</code>。<br>
<b>四个数字</b>的友好度 = 任意两个数字的友好度的最大值。
</div>

<div style="display:flex;gap:14px;margin-top:7px;">

<div style="flex:1;padding:6px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输入：</b>一行四个正整数（2 ≤ 每个数 ≤ 100）<br>
<b>输出：</b>四数友好度，保留 6 位小数
</div>

<div style="flex:1;padding:6px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>样例：</b><code>2 3 4 5</code><br>
<code>2</code> 与 <code>5</code> 之间有质数 2、3、5，和为 10，积为 10 → 友好度 1<br>
输出 <code>1.000000</code>
</div>

</div>

<div style="margin-top:7px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>要求：</b>实现函数计算两个数的友好度；主程序枚举 4 个数中的所有两两组合（共 6 对）取最大值。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 第五关 数字友好度：思路与代码

---

<div class="lab4" style="font-size:0.66em;line-height:1.38;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>函数拆分：</b><code>is_prime</code> 判断素数 → <code>score(a,b)</code> 求一对数的友好度 → 主程序枚举 4 个数的 6 对组合并取最大值。
</div>

<div style="display:flex;align-items:flex-start;gap:16px;margin-top:6px;">

<div style="flex:1;min-width:0;">

<div class="col-label">辅助函数 is_prime / score</div>

```C
int is_prime(int n)
{
    if (n < 2) return 0;
    for (int d = 2; d * d <= n; d++)
        if (n % d == 0) return 0;
    return 1;
}

double score(int a, int b)
{
    int lo = a < b ? a : b;
    int hi = a > b ? a : b;
    int sum = 0;

    for (int x = lo; x <= hi; x++)
        if (is_prime(x)) sum += x;

    if (sum == 0)
        return 1.0 / (a * b);
    return (double)sum / (a * b);
}
```

</div>

<div style="flex:1;min-width:0;">

<div class="col-label">主程序：枚举 6 对取最大值</div>

```C
int main(void)
{
    int v[4];
    for (int i = 0; i < 4; i++)
        scanf("%d", &v[i]);

    double best = 0.0;
    for (int i = 0; i < 4; i++)
        for (int j = i + 1; j < 4; j++) {
            double s = score(v[i], v[j]);
            if (s > best) best = s;
        }

    printf("%.6f\n", best);
    return 0;
}
```

</div>

</div>

<div style="margin-top:5px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b>除法前先把分子转成 <code>double</code>（<code>(double)sum / (a * b)</code>），否则整数除法会截断；<code>best</code> 初始化为 <code>0.0</code>；<code>is_prime(1)</code> 返回 0。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 模拟测试 第一题 质数 Plus：题面

---

<div class="lab4" style="font-size:0.68em;line-height:1.42;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>定义：</b>正整数 <code>n</code> 是“质数 Plus”，当且仅当：<br>
① <code>n</code> 本身是质数；② <code>n</code> 的逆序数也是质数；③ <code>n</code> 不是回文数（如 121 是回文数，不符合）。
</div>

<div style="display:flex;gap:14px;margin-top:8px;">

<div style="flex:1;padding:7px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输入：</b>两个正整数 <code>a b</code>（a ≤ b）<br>
<b>输出：</b>区间 [a, b] 内质数 Plus 的个数
</div>

<div style="flex:1;padding:7px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>样例：</b><code>10 20</code> → <code>2</code><br>
11 是回文数，不符合；<br>
13 → 31（质数）✓；17 → 71（质数）✓；19 → 91=7×13 ✗
</div>

</div>

<div style="margin-top:8px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>提示：</b>先写两个辅助函数：<code>is_prime(n)</code> 与 <code>reverse(n)</code>；再枚举区间内的数判断三个条件。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 模拟测试 第一题 质数 Plus：参考代码

---

<div class="lab4" style="font-size:0.68em;line-height:1.38;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.1;min-width:0;">

```C
#include <stdio.h>

int is_prime(int n)
{
    if (n < 2) return 0;
    for (int d = 2; d * d <= n; d++)
        if (n % d == 0) return 0;
    return 1;
}

int reverse_num(int n)
{
    int r = 0;
    while (n > 0) {
        r = r * 10 + n % 10;
        n /= 10;
    }
    return r;
}

int main(void)
{
    int a, b;
    scanf("%d%d", &a, &b);

    int count = 0;
    for (int n = a; n <= b; n++) {
        if (!is_prime(n)) continue;
        int rev = reverse_num(n);
        if (n != rev && is_prime(rev))
            count++;
    }

    printf("%d\n", count);
    return 0;
}
```

</div>

<div style="flex:0.9;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>要点</b><br>
• <code>is_prime</code> 先处理 <code>n &lt; 2</code><br>
• <code>reverse_num</code> 用循环逆序构造<br>
• 三个条件依次判断：<br>
&nbsp;&nbsp;质数 → 逆序 → 非回文<br>
• 用 <code>continue</code> 跳过非质数
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b>排除回文数用 <code>n != rev</code>；<code>1</code> 不是质数；逆序数可能为 0（如 10），<code>is_prime(0)</code> 返回 0。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 模拟测试 第二题 不定方程：题面

---

<div class="lab4" style="font-size:0.68em;line-height:1.42;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>任务：</b>求二元一次方程组的所有正整数解：<br>
<code>a1·x + b1·y + c1·z = d1</code><br>
<code>a2·x + b2·y + c2·z = d2</code>
</div>

<div style="display:flex;gap:14px;margin-top:8px;">

<div style="flex:1.1;padding:7px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输入：</b>两行，每行四个正整数 <code>a b c d</code>，分别表示一个方程 <code>ax+by+cz=d</code><br>
<b>输出：</b>每行一组解，格式 <code>x=值,y=值,z=值</code>；无解输出 <code>-1</code>
</div>

<div style="flex:0.9;padding:7px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>样例：</b><br>
输入：<br>
<code>1 1 1 6</code><br>
<code>1 2 3 12</code><br>
输出：<br>
<code>x=1,y=4,z=1</code><br>
<code>x=2,y=2,z=2</code>
</div>

</div>

<div style="margin-top:8px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>思路提示：</b>由于要求正整数解，可直接枚举 <code>x, y, z</code>；上界由 <code>a·x ≤ d</code> 等条件给出（两个方程都要满足）。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 模拟测试 第二题 不定方程：思路与代码

---

<div class="lab4" style="font-size:0.68em;line-height:1.38;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.08;min-width:0;">

```C
#include <stdio.h>

int main(void)
{
    long long a1, b1, c1, d1;
    long long a2, b2, c2, d2;

    if (scanf("%lld%lld%lld%lld", &a1, &b1, &c1, &d1) != 4)
        return 1;
    if (scanf("%lld%lld%lld%lld", &a2, &b2, &c2, &d2) != 4)
        return 1;

    int found = 0;

    for (long long x = 1; x * a1 <= d1 && x * a2 <= d2; x++)
        for (long long y = 1; y * b1 <= d1 && y * b2 <= d2; y++)
            for (long long z = 1; z * c1 <= d1 && z * c2 <= d2; z++) {
                if (a1 * x + b1 * y + c1 * z == d1 &&
                    a2 * x + b2 * y + c2 * z == d2) {
                    printf("x=%lld,y=%lld,z=%lld\n", x, y, z);
                    found = 1;
                }
            }

    if (!found)
        printf("-1\n");
    return 0;
}
```

</div>

<div style="flex:0.92;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>思路</b><br>
• 正整数解 → 从 1 开始枚举<br>
• 每个变量上界由两个方程的系数与常数确定<br>
• 枚举三个变量，同时验证两个方程<br>
• <code>found</code> 记录是否找到解
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b>两行输入都要检查；解按 <code>x</code> 从小到大输出；用 <code>long long</code> 防止乘法溢出。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 小结：本讲易错点

---

<div class="lab4" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="display:flex;gap:12px;">

<div style="flex:1;padding:8px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>数位处理</b><br>
<code>x % 10</code> 取个位，<code>x / 10</code> 去个位；注意 0 与最高位；用 <code>long long</code> 防溢出。
</div>

<div style="flex:1;padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>枚举与范围</b><br>
从题目条件推出枚举上界；无解要按题目要求输出；枚举前想清楚变量范围。
</div>

</div>

<div style="display:flex;gap:12px;margin-top:8px;">

<div style="flex:1;padding:8px 11px;background:#eef4e6;border-left:4px solid #859900;border-radius:6px;">
<b>函数拆分</b><br>
一个变换/一个判断写一个函数；组合关系直接用函数调用表达，便于检查与调试。
</div>

<div style="flex:1;padding:8px 11px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:6px;">
<b>常见错误</b><br>
整数除法截断；<code>2e9</code> 当作整数；忘记初始化；<code>scanf</code> 格式符与类型不匹配。
</div>

</div>

<div style="margin-top:9px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>上机建议：</b>先写清输入输出格式 → 手动跑一遍样例 → 再写函数；遇到 WA 时优先检查边界与类型。
</div>

</div>

---
