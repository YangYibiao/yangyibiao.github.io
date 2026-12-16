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

<style>.lab1 pre code{font-size:14px!important;line-height:1.2!important;max-height:none!important;overflow:visible!important;} .lab1 pre{max-height:none!important;overflow:visible!important;} .lab1 code{font-size:0.92em;}</style>

<div class="bottom20"></div>

# 程序设计基础

<hr class="width50 center">

## 上机实验 第一次：调试与基础训练

<div class="bottom8"></div>

### 计算机系 &nbsp;&nbsp; 杨已彪

<h4><a href="mailto:yangyibiao@nju.edu.cn">yangyibiao@nju.edu.cn</a></h4>

<!-- slide data-notes="" -->

##### 本讲提纲

---

<div class="lab1" style="font-size:0.72em;line-height:1.45;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
本次上机目标：<b>能看懂报错、会调试、按“题面 → 思路 → 代码”完成基础题</b>。
</div>

<div style="display:flex;gap:14px;margin-top:10px;">

<div style="flex:1;padding:9px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>① 调试基础</b><br>
常见编译错误与逻辑错误<br>
<code>%c</code> 与空白字符
</div>

<div style="flex:1;padding:9px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>② 基础题 1–2</b><br>
数据回显：类型与格式化 I/O<br>
中国剩余定理：公式与取模
</div>

<div style="flex:1;padding:9px 11px;background:#eef4e6;border-left:4px solid #859900;border-radius:6px;">
<b>③ 基础题 3–4</b><br>
一组圆的周长和：循环与浮点<br>
Guess Number：条件、循环与标志
</div>

</div>

<div style="margin-top:10px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
每道题都按 <b>题面与样例 → 思路 → 参考代码 → 易错点</b> 的顺序展开。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 常见错误：先学会看报错

---

<div class="lab1" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="display:flex;gap:16px;">

<div style="flex:1;padding:8px 11px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:6px;">
<b>编译错误（编译器直接指出）</b><br>
<div style="margin-top:4px;">• <b>中文标点</b>：<code>；</code> <code>，</code> <code>“ ”</code> → 改为英文 <code>;</code> <code>,</code> <code>""</code></div>
<div style="margin-top:4px;">• <b>缺少分号</b>或大括号不配对</div>
<div style="margin-top:4px;">• <code>scanf</code> 读普通变量忘记写 <code>&amp;</code></div>
<div style="margin-top:4px;">• 使用了未包含的头文件（如 <code>sqrt</code> 需要 <code>&lt;math.h&gt;</code>）</div>
</div>

<div style="flex:1;padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>逻辑错误（编译通过，但结果不对）</b><br>
<div style="margin-top:4px;">• <b>变量未初始化</b>：<code>int sum;</code> 直接累加</div>
<div style="margin-top:4px;">• <b>整数除法截断</b>：<code>1 / 2 == 0</code>，应写 <code>1.0 / 2</code></div>
<div style="margin-top:4px;">• <b>运算符混用</b>：<code>^</code> 是按位异或，不是乘方</div>
<div style="margin-top:4px;">• <code>%</code> 只能用于整数；<code>sqrt</code> 参数是 <code>double</code></div>
</div>

</div>

<div style="margin-top:8px;padding:5px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>调试顺序：</b>先消灭编译错误 → 用样例核对 → 再检查边界输入（0、负数、最大最小值）。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 调试演示：数据回显

---

<div class="lab1" style="font-size:0.66em;line-height:1.42;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>任务：</b>读入 5 个不同类型的数据，再按原顺序输出，练习整数类型与格式化输入输出。
</div>

<div style="display:flex;gap:16px;margin-top:7px;">

<div style="flex:1;min-width:0;">

<div class="col-label">输入样例</div>

```text
-1 2147483648 -2147483649
4294967296 a
```

<div class="col-label" style="margin-top:5px;">输出样例</div>

```text
-1 2147483648 -2147483649 4294967296 a
```

</div>

<div style="flex:1;min-width:0;">

<table style="width:100%;border-collapse:collapse;font-size:0.92em;">
<tr><th style="padding:3px 5px;border-bottom:1px solid #93a1a1;text-align:left;">数据</th><th style="padding:3px 5px;border-bottom:1px solid #93a1a1;text-align:left;">类型</th><th style="padding:3px 5px;border-bottom:1px solid #93a1a1;text-align:left;">格式</th></tr>
<tr><td style="padding:3px 5px;"><code>-1</code></td><td style="padding:3px 5px;"><code>int</code></td><td style="padding:3px 5px;"><code>%d</code></td></tr>
<tr><td style="padding:3px 5px;"><code>2147483648</code></td><td style="padding:3px 5px;"><code>unsigned int</code></td><td style="padding:3px 5px;"><code>%u</code></td></tr>
<tr><td style="padding:3px 5px;"><code>-2147483649</code></td><td style="padding:3px 5px;"><code>long long</code></td><td style="padding:3px 5px;"><code>%lld</code></td></tr>
<tr><td style="padding:3px 5px;"><code>4294967296</code></td><td style="padding:3px 5px;"><code>unsigned long long</code></td><td style="padding:3px 5px;"><code>%llu</code></td></tr>
<tr><td style="padding:3px 5px;"><code>a</code></td><td style="padding:3px 5px;"><code>char</code></td><td style="padding:3px 5px;"><code>%c</code></td></tr>
</table>

</div>

</div>

<div style="margin-top:6px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>观察：</b><code>2147483648</code> 超出 <code>int</code> 正数范围，<code>4294967296</code> 超出 32 位无符号范围——<b>类型选错或格式用错都会读错/输出错</b>。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 数据回显：参考代码

---

<div class="lab1" style="font-size:0.68em;line-height:1.42;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.15;min-width:0;">

```C
#include <stdio.h>

int main(void)
{
    int a;
    unsigned int b;
    long long c;
    unsigned long long d;
    char e;

    scanf("%d%u%lld", &a, &b, &c);
    scanf("%llu %c", &d, &e);

    printf("%d %u %lld %llu %c\n",
           a, b, c, d, e);
    return 0;
}
```

</div>

<div style="flex:0.85;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>要点</b><br>
• 每个变量的<b>类型</b>与 <code>scanf/printf</code> 的<b>格式符</b>必须一一对应<br>
• <code>scanf</code> 的普通变量参数前要加 <code>&amp;</code><br>
• <code>%c</code> 会读入空白字符；格式串开头的空格可跳过空白
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b>用 <code>%d</code> 读 <code>2147483648</code> 会溢出；<code>long long</code> 要配 <code>%lld</code>，<code>unsigned long long</code> 要配 <code>%llu</code>。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 调试演示：`%c` 与空白字符

---

<div class="lab1" style="font-size:0.68em;line-height:1.42;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<code>%c</code> <b>不会自动跳过空格、回车</b>，容易读到“看不见的字符”。调试时建议用 <code>[%c]</code> 把字符括起来观察。
</div>

<div style="display:flex;gap:18px;margin-top:7px;">

<div style="flex:1.05;min-width:0;">

<div class="col-label">现象</div>

```C
int n;
char ch;
scanf("%d", &n);
scanf("%c", &ch);      /* 读到空格或回车 */
printf("n=%d, ch=[%c]\n", n, ch);
```

<div class="col-label" style="margin-top:5px;">修正</div>

```C
scanf(" %c", &ch);     /* 空格：跳过前导空白 */
```

</div>

<div style="flex:0.95;min-width:0;">

<div style="padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>输入：</b><code>42 a</code><br>
<b>错误写法输出：</b><code>n=42, ch=[ ]</code><br>
<b>修正后输出：</b><code>n=42, ch=[a]</code>
</div>

<div style="margin-top:7px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键：</b>格式串里的空格表示“跳过任意多个空白字符”；<code>" %c"</code> 常用于读一个非空白字符。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 中国剩余定理：题面

---

<div class="lab1" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>任务：</b>一堆物品的数量 <code>n</code> 满足三个余数条件，求满足条件的最小非负整数 <code>n</code>。
</div>

<div style="display:flex;gap:16px;margin-top:8px;">

<div style="flex:1.05;padding:7px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>条件</b><br>
<code>n % 3 == a</code><br>
<code>n % 5 == b</code><br>
<code>n % 7 == c</code>
</div>

<div style="flex:0.95;padding:7px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>歌谣提示</b><br>
三人同行七十稀 → <code>× 70</code><br>
五树梅花廿一支 → <code>× 21</code><br>
七子团圆正半月 → <code>× 15</code><br>
除百零五便得知 → <code>mod 105</code>
</div>

</div>

<div style="margin-top:8px;padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输入：</b>一行三个整数 <code>a b c</code>（0 ≤ a &lt; 3，0 ≤ b &lt; 5，0 ≤ c &lt; 7）<br>
<b>输出：</b>一个整数，满足条件的最小非负解<br>
<b>样例：</b>输入 <code>2 3 2</code> → 输出 <code>23</code>（23%3=2，23%5=3，23%7=2）
</div>

</div>

---

<!-- slide data-notes="" -->

##### 中国剩余定理：思路与代码

---

<div class="lab1" style="font-size:0.68em;line-height:1.42;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.05;min-width:0;">

<div class="col-label">参考代码</div>

```C
#include <stdio.h>

int main(void)
{
    int a, b, c;

    if (scanf("%d%d%d", &a, &b, &c) != 3)
        return 1;

    int ans = (70 * a + 21 * b + 15 * c) % 105;
    printf("%d\n", ans);
    return 0;
}
```

</div>

<div style="flex:0.95;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>公式：</b><code>n = (70a + 21b + 15c) % 105</code><br>
70、21、15 分别满足对另外两个模数整除、对本模数余 1；105 = 3×5×7。
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>代码规范：</b>缩进统一、运算符两侧留空格、一行一条语句——可读性直接影响调试效率。
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b>忘记 <code>% 105</code> 会得到大于 104 的解；<code>%</code> 两侧必须是整数。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 一组圆的周长和：题面

---

<div class="lab1" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>任务：</b>给定正整数 <code>n</code>，求所有直径为正整数且不超过 <code>n</code> 的圆的周长之和（取 <code>π = 3.14</code>）。
</div>

<div style="display:flex;gap:16px;margin-top:8px;">

<div style="flex:1;padding:7px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>输入：</b>一个正整数 <code>n</code>（1 ≤ n ≤ 500）<br>
<b>输出：</b>一个数，周长之和，保留 6 位小数
</div>

<div style="flex:1;padding:7px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>样例：</b>输入 <code>3</code><br>
输出 <code>18.840000</code><br>
因为 <code>3.14 × (1 + 2 + 3) = 18.84</code>
</div>

</div>

<div style="margin-top:8px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>提示：</b>直径为 <code>i</code> 的圆周长是 <code>π × i</code>；把所有 <code>i = 1, 2, …, n</code> 的周长累加起来。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 一组圆的周长和：思路与代码

---

<div class="lab1" style="font-size:0.68em;line-height:1.42;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.05;min-width:0;">

<div class="col-label">参考代码</div>

```C
#include <stdio.h>

int main(void)
{
    int n;
    double pi = 3.14;

    if (scanf("%d", &n) != 1)
        return 1;

    double sum = 0.0;
    for (int i = 1; i <= n; i++)
        sum += pi * i;

    printf("%.6f\n", sum);
    return 0;
}
```

</div>

<div style="flex:0.95;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>要点</b><br>
• <code>sum</code> 要初始化为 <code>0.0</code><br>
• 圆周率与结果用 <code>double</code> 保存<br>
• 循环范围是 <code>1 ≤ i ≤ n</code><br>
• <code>%.6f</code> 保留 6 位小数
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b>把 <code>sum</code> 写成 <code>int</code> 会丢掉小数部分；忘记初始化会累加随机值。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### Guess Number：题面

---

<div class="lab1" style="font-size:0.68em;line-height:1.42;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>任务：</b>程序先读入目标数字 <code>target</code>（100 以内的正整数），再读入 7 次猜测并给出反馈。
</div>

<div style="display:flex;gap:16px;margin-top:8px;">

<div style="flex:1;padding:7px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>反馈规则</b><br>
猜小了（guess &lt; target）→ 输出 <code>-1</code><br>
猜大了（guess &gt; target）→ 输出 <code>1</code><br>
猜中了（guess == target）→ 输出 <code>0</code>
</div>

<div style="flex:1;padding:7px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>最终结果</b><br>
7 次反馈结束后：<br>
如果 7 次中猜中过 → <code>Congratulation</code><br>
否则 → <code>Failed</code>
</div>

</div>

<div style="margin-top:8px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>输入：</b>目标数 + 7 个猜测（共 8 个整数）<br>
<b>输出：</b>7 个反馈，再输出最终结果
</div>

</div>

---

<!-- slide data-notes="" -->

##### Guess Number：思路与参考代码

---

<div class="lab1" style="font-size:0.68em;line-height:1.42;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:16px;">

<div style="flex:1.05;min-width:0;">

<div class="col-label">参考代码</div>

```C
#include <stdio.h>

int main(void)
{
    int target;
    if (scanf("%d", &target) != 1)
        return 1;

    int flag = 0;

    for (int i = 0; i < 7; i++) {
        int guess;
        scanf("%d", &guess);

        if (guess < target) {
            printf("-1 ");
        } else if (guess > target) {
            printf("1 ");
        } else {
            printf("0 ");
            flag = 1;
        }
    }

    if (flag)
        printf("Congratulation");
    else
        printf("Failed");

    return 0;
}
```

</div>

<div style="flex:0.95;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>思路</b><br>
1. <code>flag</code> 记录是否猜中过<br>
2. <code>for</code> 循环 7 次，每次读入一个猜测<br>
3. 三种情况分别输出反馈；猜中时置 <code>flag = 1</code><br>
4. 循环结束后根据 <code>flag</code> 输出结果
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b>不要写 7 段重复的 <code>if</code>；比较用 <code>==</code> 而不是 <code>=</code>；<code>flag</code> 只置 1 不清零。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 小结与上机检查清单

---

<div class="lab1" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="display:flex;gap:12px;">

<div style="flex:1;padding:8px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>类型与格式</b><br>
<code>int → %d</code>，<code>unsigned int → %u</code>，<code>long long → %lld</code>，<code>unsigned long long → %llu</code>，<code>char → %c</code>
</div>

<div style="flex:1;padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>输入细节</b><br>
<code>scanf</code> 普通变量前加 <code>&amp;</code>；<code>%c</code> 前加空格跳过空白；每次读入后想想“类型对不对”。
</div>

</div>

<div style="display:flex;gap:12px;margin-top:8px;">

<div style="flex:1;padding:8px 11px;background:#eef4e6;border-left:4px solid #859900;border-radius:6px;">
<b>数学与循环</b><br>
整数除法会截断；取模用 <code>%</code>；小数用 <code>double</code>；输出指定小数用 <code>%.6f</code>。
</div>

<div style="flex:1;padding:8px 11px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:6px;">
<b>控制与标志</b><br>
重复操作交给循环；用 <code>flag</code> 汇总状态；条件判断用 <code>==</code>。
</div>

</div>

<div style="margin-top:9px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>上机检查：</b>编译通过 → 样例通过 → 边界测试（0、负数、最大最小值、空行）→ 代码缩进与命名规范。
</div>

</div>

---
