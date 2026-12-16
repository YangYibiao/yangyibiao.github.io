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

<style>.cal pre code{font-size:13.5px!important;line-height:1.18!important;max-height:none!important;overflow:visible!important;} .cal pre{max-height:none!important;overflow:visible!important;} .cal code{font-size:0.92em;}</style>

<div class="bottom20"></div>

# 程序设计基础

<hr class="width50 center">

## 专题：计算器 Calculator.c

<div class="bottom8"></div>

### 计算机系 &nbsp;&nbsp; 杨已彪

<h4><a href="mailto:yangyibiao@nju.edu.cn">yangyibiao@nju.edu.cn</a></h4>

<!-- slide data-notes="" -->

##### 程序目标与评分

---

<div class="cal" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>目标：</b>读入一行四则运算表达式（含括号、变量赋值），计算并输出结果；程序按“词法分析 → 语法分析与求值 → 变量赋值”分层实现。
</div>

<div style="display:flex;gap:14px;margin-top:9px;">

<div style="flex:1;padding:8px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>必做部分（70 分）</b><br>
• 整数四则运算 <code>+ − * /</code><br>
• 括号与运算优先级<br>
• 基本表达式求值
</div>

<div style="flex:1;padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>选做部分</b><br>
• 连续变量赋值（10 分）<br>
• 浮点数支持（10 分）<br>
• 负数支持（10 分）
</div>

</div>

<div style="margin-top:9px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>示例：</b>输入 <code>4 + 3 * ( 2 - 1 )</code>，按运算规则结果为 <code>7</code>。先理解整体流程，再逐步实现各部分。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 总览：三个阶段

---

<div class="cal" style="font-size:0.72em;line-height:1.45;text-align:left;">

<div style="display:flex;gap:12px;">

<div style="flex:1;padding:9px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>① 词法分析</b><br>
把输入字符串按空格切分为 token（变量、数字、运算符），保存到数组中。
</div>

<div style="flex:1;padding:9px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>② 语法分析与求值</b><br>
检查括号、运算符和表达式结构；利用优先级和结合性递归求出表达式的值。
</div>

<div style="flex:1;padding:9px 11px;background:#eef4e6;border-left:4px solid #859900;border-radius:6px;">
<b>③ 变量赋值</b><br>
识别 <code>=</code> 语句，用变量表记录变量名和值；支持连续赋值。
</div>

</div>

<div style="margin-top:10px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>数据流：</b>输入字符串 → <code>Token tokens[1024]</code> → 递归求值 <code>eval(l, r)</code> → 输出数值或错误；遇到赋值语句时由 <code>evalAssign()</code> 处理并更新变量表。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 例子：`4 + 3 * ( 2 - 1 )`

---

<div class="cal" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
把表达式按空格拆成 token，先看 <code>4 + 3 * ( 2 - 1 )</code> 的 token 序列：
</div>

<div style="margin-top:8px;padding:6px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">

<table style="width:100%;border-collapse:collapse;font-size:0.95em;text-align:center;">
<tr style="font-weight:700;color:#268bd2;">
<td>NUM</td><td>OP</td><td>NUM</td><td>OP</td><td>OP</td><td>NUM</td><td>OP</td><td>NUM</td><td>OP</td>
</tr>
<tr style="font-size:1.15em;">
<td><code>4</code></td><td><code>+</code></td><td><code>3</code></td><td><code>*</code></td><td><code>(</code></td><td><code>2</code></td><td><code>-</code></td><td><code>1</code></td><td><code>)</code></td>
</tr>
</table>

</div>

<div style="margin-top:9px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>求值顺序：</b>先算括号 <code>( 2 - 1 ) = 1</code>，再算 <code>3 * 1 = 3</code>，最后 <code>4 + 3 = 7</code>。<br>
主运算符是第一个 <code>+</code>：它把表达式分成 <code>4</code> 和 <code>3 * ( 2 - 1 )</code> 两部分。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 词法分析：切分 token

---

<div class="cal" style="font-size:0.68em;line-height:1.40;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.05;min-width:0;">

<div class="col-label">Token 结构</div>

```C
typedef struct token {
    enum {
        VAR, NUM, OP   /* 变量、数字、运算符 */
    } type;
    char str[32];
} Token;

Token tokens[1024];    /* 连续存放所有 token */
```

<div style="margin-top:6px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
按空格把输入表达式切分成若干段；每段保存到 <code>str</code>，并判断它属于 <code>VAR</code>、<code>NUM</code> 还是 <code>OP</code>。
</div>

</div>

<div style="flex:0.95;min-width:0;">

<div style="padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>四类判断</b><br>
• 数字：由数字（及可选小数点）组成 → <code>NUM</code><br>
• 运算符：<code>+ − * / ( ) =</code> → <code>OP</code><br>
• 变量：由字母/数字组成且不是数字 → <code>VAR</code><br>
• 其他 → 词法错误
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b>输入的读取与切分要分开考虑；<code>str</code> 要预留字符串结束符 <code>'\0'</code> 的位置（数组长度 32，最多存 31 个字符）。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 词法分析：读入与数值转换

---

<div class="cal" style="font-size:0.68em;line-height:1.40;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.1;min-width:0;">

<div class="col-label">读入一行 token</div>

```C
int n = 0;
while (scanf("%s", tokens[n++].str) != EOF) {
    char c = getchar();
    if (c == '\n') {
        /* 一行结束：处理 tokens[0..n-1] */
        n = 0;
    }
}
```

<div class="col-label" style="margin-top:5px;">转换为整数 / 浮点数</div>

```C
int iVal;
sscanf(token.str, "%d", &iVal);

double fVal;
sscanf(token.str, "%lf", &fVal);
```

</div>

<div style="flex:0.9;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>要点</b><br>
• <code>%s</code> 会跳过前导空白，适合按空格切分；<br>
• 用 <code>getchar()</code> 查看 token 后的字符，判断是否到行尾 <code>'\n'</code>；<br>
• 需要数值时再用 <code>sscanf</code> 把 <code>str</code> 转成 <code>int</code> 或 <code>double</code>。
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b><code>n++</code> 先使用再自增，注意数组下标不要越界；<code>sscanf</code> 的格式符要与目标类型匹配。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 语法分析与表达式求值：总体思路

---

<div class="cal" style="font-size:0.70em;line-height:1.42;text-align:left;">

<div style="display:flex;gap:16px;">

<div style="flex:1;padding:8px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>语法分析</b><br>
检查表达式的逻辑正确性：括号是否匹配、运算符位置是否合法、是否缺少操作数。
</div>

<div style="flex:1;padding:8px 11px;background:#eef4e6;border-left:4px solid #859900;border-radius:6px;">
<b>表达式求值</b><br>
把表达式拆成“左部分 运算符 右部分”，递归求值；括号、负号作为特殊情况处理。
</div>

</div>

<div style="margin-top:9px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>核心接口：</b>用区间 <code>[l, r]</code> 表示要处理的 token 范围，函数 <code>eval(l, r)</code> 返回该子表达式的值；语法分析通常可以和在求值过程中一起完成。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 求值函数 eval(l, r) 的分支

---

<div class="cal" style="font-size:0.68em;line-height:1.40;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
递归函数 <code>eval(l, r)</code> 对区间内的 token 按以下顺序判断：
</div>

<div style="margin-top:6px;padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">

```C
eval(l, r) {
    if (l > r) {
        /* 空区间：表达式错误，返回 error */
    } else if (l == r) {
        /* 只有一个 token：数字/变量取值；若是运算符则错误 */
    } else if (checkParentheses(l, r)) {
        return eval(l + 1, r - 1);      /* 去掉最外层括号 */
    } else if (checkMinus(l, r)) {
        return minus(eval(l + 1, r));   /* 处理一元负号 */
    } else {
        int op = find_main_op(l, r);    /* 找优先级最低的主运算符 */
        Value left  = eval(l, op - 1);
        Value right = eval(op + 1, r);
        return meetValue(left, right, op);
    }
}
```

</div>

<div style="margin-top:6px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>顺序很重要：</b>先处理空区间/单 token，再剥掉最外层括号、判断负号，最后才按主运算符拆分。
</div>

</div>

---

<!-- slide data-notes="" -->

##### checkParentheses：能否去掉最外层括号

---

<div class="cal" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>目标：</b>判断 <code>[l, r]</code> 是否整体被一对匹配的括号包住。
</div>

<div style="display:flex;gap:14px;margin-top:8px;">

<div style="flex:1;padding:8px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>判断步骤</b><br>
1. 最左端不是 <code>(</code> 或最右端不是 <code>)</code> → <code>false</code><br>
2. 从左到右扫描括号深度：<code>(</code> 加 1，<code>)</code> 减 1；<br>
3. 如果中途深度变为 0（且还没扫完）→ 外层不是同一对括号 → <code>false</code><br>
4. 扫完且深度为 0 → <code>true</code>
</div>

<div style="flex:1;padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>例子</b><br>
<code>1 + 1</code>：左右端不是括号 → <code>false</code><br>
<code>( 1 + 1 )</code>：整体匹配 → <code>true</code><br>
<code>( 1 + 1 ) + ( 1 + 1 )</code>：第一段后深度已为 0 → <code>false</code><br>
<code>( 1 + ( 2 + 3 ) )</code>：整体匹配 → <code>true</code>
</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### checkMinus：判断是否是整个表达式的一元负号

---

<div class="cal" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
负号的优先级很低，类似于整个表达式外层包了一对括号：<b>只有当 [l, r] 找不到主运算符时，才考虑把开头的负号当作一元负号</b>。
</div>

<div style="display:flex;gap:14px;margin-top:8px;">

<div style="flex:1;padding:8px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>判断条件</b><br>
1. 区间第一个 token 不是 <code>-</code> → <code>false</code><br>
2. 从 l+1 到 r 尝试找主运算符；若找不到 → 说明整个式子可以看作 <code>-(...)</code>，返回 <code>true</code><br>
3. 若找到了主运算符（如 <code>- 3 + 4</code> 中的 <code>+</code>）→ <code>false</code>，交给主运算符拆分
</div>

<div style="flex:1;padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>例子</b><br>
<code>- 3</code> → 一元负号<br>
<code>- 3 + 4</code> → 主运算符是 <code>+</code>，按 <code>(-3) + 4</code> 拆分<br>
<code>- ( 3 + 4 )</code> → 外层括号处理完后整体是一元负号
</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 寻找主运算符

---

<div class="cal" style="font-size:0.68em;line-height:1.40;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>观点：</b>主运算符是当前表达式<b>最后被计算</b>的运算符——优先级最低；同优先级时按结合性确定（左结合取最右边的，右结合取最左边的）。
</div>

<div style="display:flex;gap:14px;margin-top:8px;">

<div style="flex:1.05;padding:8px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>扫描规则</b><br>
• 只考虑 <code>OP</code> 类型的 token<br>
• 跳过括号内的运算符（用括号深度判断）<br>
• 优先级：<code>+ -</code> 最低，<code>* /</code> 较高<br>
• 从左到右扫描：遇到<b>更低或相同</b>优先级的运算符就更新主运算符（左结合）<br>
• 找不到运算符 → 说明需要继续处理括号/负号或报错
</div>

<div style="flex:1;padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>例子</b><br>
<code>1 + 2 * 3</code> → 主运算符 <code>+</code><br>
<code>1 - 2 - 3</code> → 主运算符是第二个 <code>-</code>（左结合）<br>
<code>4 + 3 * ( 2 - 1 )</code> → 主运算符是 <code>+</code>（括号内的 <code>-</code> 跳过）
</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 减号还是负号？

---

<div class="cal" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
扫描 token 时，遇到 <code>-</code> 需要判断它是二元减号还是一元负号——看它<b>前一个 token</b>。
</div>

<div style="display:flex;gap:14px;margin-top:8px;">

<div style="flex:1;padding:8px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>二元减号</b><br>
前一个 token 是 <code>NUM</code> 或 <code>VAR</code>：<br>
&nbsp;&nbsp;<code>a - 1</code>，<code>4 - 1</code><br>
前一个 token 是右括号 <code>)</code>：<br>
&nbsp;&nbsp;<code>( 1 + 2 ) - 3</code>
</div>

<div style="flex:1;padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>一元负号</b><br>
其他情况，如开头、左括号后、另一个运算符后：<br>
&nbsp;&nbsp;<code>- 3</code>，<code>( - 3 + 4 )</code>，<code>2 * - 3</code>
</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 变量赋值：数据结构

---

<div class="cal" style="font-size:0.68em;line-height:1.40;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1;min-width:0;">

<div class="col-label">值 Value</div>

```C
typedef struct value {
    enum {
        INT, FLOAT, ERROR
    } type;
    union {
        int iVal;
        double fVal;
    } val;
} Value;
```

<div class="col-label" style="margin-top:5px;">变量表 Assignment</div>

```C
typedef struct assignment {
    char name[32];
    Value val;
} Assignment;

Assignment vars[128];
int varsLen = 0;
```

</div>

<div style="flex:1;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>要点</b><br>
• 用 <code>Value</code> 统一表示“整数值 / 浮点值 / 错误”<br>
• <code>type</code> 与 <code>union</code> 配合：同一时刻只使用其中一个成员<br>
• 变量表用数组保存多个 <code>(name, Value)</code> 对，<code>varsLen</code> 记录当前变量个数
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错：</b>读取 <code>union</code> 时必须先看 <code>type</code>；变量名数组要留 <code>'\0'</code> 空间，存入前检查变量表是否已满。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 变量赋值：evalAssign 与连续赋值

---

<div class="cal" style="font-size:0.68em;line-height:1.40;text-align:left;">

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.05;min-width:0;">

```C
Value evalAssign(int l, int r)
{
    if (there exists "=") {   /* 赋值语句 */
        Variable var = ...;   /* 等号左边是变量 */
        Value val = evalAssign(op + 1, r);
        save(var, val);       /* 存入变量表 */
        return val;
    } else {                  /* 普通表达式 */
        return eval(l, r);
    }
}
```

</div>

<div style="flex:1;min-width:0;">

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>思路</b><br>
• 先判断当前范围内是否存在顶层 <code>=</code><br>
• 存在：左边是变量名，右边递归调用 <code>evalAssign</code>（支持连续赋值 <code>a = b = c = 1</code>）<br>
• 结果存入变量表并返回<br>
• 不存在：按普通表达式调用 <code>eval(l, r)</code>
</div>

<div style="margin-top:6px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>连续赋值：</b><code>a = b = c = 1</code> 从右向左依次赋值：<code>c=1</code>，<code>b=1</code>，<code>a=1</code>。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 类型提升

---

<div class="cal" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
当二元运算的两个操作数类型不同时，需要在 <code>meetValue(v1, v2, op)</code> 中进行<b>类型提升</b>。
</div>

<div style="display:flex;gap:14px;margin-top:8px;">

<div style="flex:1;padding:8px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>提升规则</b><br>
• 只要有一个操作数是 <code>FLOAT</code>，另一个也转换为 <code>double</code>，结果为 <code>FLOAT</code><br>
• 两个都是 <code>INT</code>：按整数运算，结果为 <code>INT</code><br>
• 任一操作数为 <code>ERROR</code> 或除数为 0 → 返回 <code>ERROR</code>
</div>

<div style="flex:1;padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>示例</b><br>
<code>3 + 2.5</code> → 3 提升为 <code>3.0</code>，结果 <code>5.5</code><br>
<code>5 / 2</code> → 整数除法，结果 <code>2</code><br>
<code>5.0 / 2</code> → 结果 <code>2.5</code>
</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 错误处理

---

<div class="cal" style="font-size:0.66em;line-height:1.38;text-align:left;">

<div style="display:flex;gap:14px;">

<div style="flex:1;padding:8px 11px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:6px;">
<b>词法错误</b><br>
不合法的 token：无法归类为变量、整数、浮点数或运算符。<br>
→ 在<b>词法分析</b>阶段报告。
</div>

<div style="flex:1;padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>语法错误</b><br>
表达式结构不合法，或使用了未定义的变量。<br>
→ 在<b>语法分析 / 表达式求值</b>阶段报告。
</div>

</div>

<div style="margin-top:9px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>常见语法错误：</b><br>
• 区间为空 <code>l &gt; r</code>（缺少操作数）<br>
• 只剩单个 token 且是运算符 <code>l == r</code><br>
• 括号不匹配（<code>checkParentheses</code> 相关检查失败）<br>
• 找不到主运算符（<code>eval</code> 无法拆分）<br>
• 在表达式中引用了未定义的变量
</div>

<div style="margin-top:7px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>设计建议：</b>用 <code>Value</code> 的 <code>ERROR</code> 类型统一向上传递错误；一旦出现错误就停止计算，避免继续使用非法值。
</div>

</div>

---

<!-- slide data-notes="" -->

##### 小结与实现路线

---

<div class="cal" style="font-size:0.70em;line-height:1.45;text-align:left;">

<div style="display:flex;gap:12px;">

<div style="flex:1;padding:8px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>阶段 1</b><br>
完成读入、切分 token、<code>Token</code> 结构；先用简单数字表达式验证词法分析。
</div>

<div style="flex:1;padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>阶段 2</b><br>
实现 <code>eval</code>：单 token、括号、负号、主运算符；测试 <code>4 + 3 * ( 2 - 1 )</code>。
</div>

<div style="flex:1;padding:8px 11px;background:#eef4e6;border-left:4px solid #859900;border-radius:6px;">
<b>阶段 3</b><br>
加入变量表、<code>evalAssign</code>、类型提升与错误处理；逐步完成选做部分。
</div>

</div>

<div style="margin-top:9px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>实现要点：</b>先把整体流程跑通，再添加新功能；每加一个功能都用小样例验证，保持函数职责清晰。
</div>

</div>

---
