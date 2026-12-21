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
@import "https://cdn.bootcdn.net/ajax/libs/jquery/3.5.0/jquery.js"



<!-- slide data-notes="" -->

<div class="bottom20"></div>

# 智能程序设计（C语言）

<hr class="width50 center">

## 结构体基础

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)



<!-- slide data-notes="" -->

##### 本讲主线: 从“打包数据”到“运动员名单”

---

<div style="display:flex;align-items:stretch;gap:18px;font-size:0.72em;line-height:1.5;text-align:left;">

<div style="flex:1;padding:10px 12px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<div class="col-label">结构体基础</div>
- 变量与成员<br>
- 内存布局<br>
- 初始化与访问<br>
- 整体赋值
</div>

<div style="flex:1;padding:10px 12px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<div class="col-label">类型工具</div>
- <code>struct</code> 标记<br>
- <code>typedef</code><br>
- 枚举 <code>enum</code><br>
- <code>const</code>
</div>

<div style="flex:1;padding:10px 12px;background:#eef4e6;border-left:4px solid #859900;border-radius:6px;">
<div class="col-label">组合与应用</div>
- 参数与返回值<br>
- 嵌套结构体<br>
- 结构体数组<br>
- 运动员名单
</div>

</div>

<div style="margin-top:14px;padding:7px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;font-size:0.76em;line-height:1.45;">
<b>主线:</b> 先学会描述一个对象，再学会组织多个对象，最后用结构体数组完成一个运动员名单.
</div>

---

<!-- slide data-notes="" -->

##### 结构体: 把一件事的字段打包

---

<div style="font-size:0.72em;line-height:1.5;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>问题:</b> 数组只能存同类型元素；一个运动员有姓名、年龄、性别、运动类型、国籍、积分，拆成多个数组后，信息就失联了。
</div>

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:12px;">

<div style="flex:1.05;">

<div class="col-label">一个运动员</div>

```C
struct {
  char name[NAME_LEN+1];
  int age;
  char gender;
  char sport;
  char nation[NATION_LEN+1];
  int score;
} player1, player2;
```

</div>

<div style="flex:0.95;">

- 成员可以具有不同的类型
- 成员有名字，访问时写名字
- 结构体把逻辑相关的数据打包成一个对象

<div style="margin-top:8px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
player1 和 player2 都是“运动员”，每个都有自己的 name、age、gender、sport、nation、score.
</div>

</div>

</div>

<div style="display:flex;align-items:stretch;gap:14px;margin-top:16px;">

<div style="flex:1;padding:10px 12px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:6px;">
<b>拆成多个数组</b><br>
<code>names[]</code>　<code>ages[]</code>　<code>sports[]</code><br>
<code>nations[]</code>　<code>scores[]</code><br>
<span style="color:#586e75;">只能靠下标“猜”它们属于同一运动员</span>
</div>

<div style="align-self:center;font-size:1.6em;color:#268bd2;">→</div>

<div style="flex:1;padding:10px 12px;background:#eef4e6;border-left:4px solid #859900;border-radius:6px;">
<b>一个结构体</b><br>
<code>player1 = { name, age, gender, sport, nation, score }</code><br>
<span style="color:#586e75;">字段属于同一个对象，关系明确</span>
</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 先定义类型，再声明变量

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.7em;line-height:1.5;text-align:left;">

<div style="flex:1.1;">

<div class="col-label">1. 定义结构体类型</div>

```C
struct player {
  char name[NAME_LEN+1];
  int age;
  char gender;
  char sport;
  char nation[NATION_LEN+1];
  int score;
};
```

<div class="col-label" style="margin-top:10px;">2. 声明变量</div>

```C
struct player player1, player2;
```

</div>

<div style="flex:0.9;">

- <code>struct player</code> 是类型；<code>player</code> 是结构体标记（tag）
- 右大括号后的分号不能省
- <code>struct</code> 不能省略：<code>player player1;</code> 是错的
- 标记有独立名字空间，可以与普通变量同名

<div style="margin-top:8px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
也可以把“定义类型”和“声明变量”合并：
<div style="margin-top:4px;"><code>struct player { … } player1, player2;</code></div>
</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 结构体变量在内存里怎么放

---

<div style="font-size:0.7em;line-height:1.5;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
成员按声明顺序排列，结构体整体是一段连续内存；实际编译器可能插入对齐填充.
</div>

```C
struct player a;   /* 假设从地址 2000 开始，NAME_LEN = 25，NATION_LEN = 15 */
```

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:10px;">

<div style="flex:1.05;">

<table style="width:100%;border-collapse:collapse;font-size:0.92em;text-align:left;">
<tr><th style="padding:4px 6px;border-bottom:1px solid #d6d6c8;">成员</th><th style="padding:4px 6px;border-bottom:1px solid #d6d6c8;">大小</th><th style="padding:4px 6px;border-bottom:1px solid #d6d6c8;">起始地址</th></tr>
<tr><td style="padding:4px 6px;"><code>name</code></td><td style="padding:4px 6px;">26B</td><td style="padding:4px 6px;">2000</td></tr>
<tr><td style="padding:4px 6px;"><code>age</code></td><td style="padding:4px 6px;">4B</td><td style="padding:4px 6px;">2028</td></tr>
<tr><td style="padding:4px 6px;"><code>gender</code></td><td style="padding:4px 6px;">1B</td><td style="padding:4px 6px;">2032</td></tr>
<tr><td style="padding:4px 6px;"><code>sport</code></td><td style="padding:4px 6px;">1B</td><td style="padding:4px 6px;">2033</td></tr>
<tr><td style="padding:4px 6px;"><code>nation</code></td><td style="padding:4px 6px;">16B</td><td style="padding:4px 6px;">2034</td></tr>
<tr><td style="padding:4px 6px;"><code>score</code></td><td style="padding:4px 6px;">4B</td><td style="padding:4px 6px;">2052</td></tr>
</table>

</div>

<div style="flex:0.95;">

<div style="padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>对齐填充:</b> <code>age</code> 前有 2B（2026–2027），<code>score</code> 前有 2B（2050–2051）；整个结构体约 56B。不同编译器可能略有差异.
</div>

<div style="margin-top:8px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
- 成员不是各自独立的变量，而是同一个结构体对象的一部分<br>
- 结构体整体赋值时，会复制这一整块内存（包括成员数组）
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 验证: 用 sizeof / offsetof 看布局

---

<div class="sizeof-demo" style="font-size:0.6em;line-height:1.38;text-align:left;">

<style>.sizeof-demo pre code{font-size:13px!important;line-height:1.12!important;max-height:none!important;overflow:visible!important;}</style>

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<code>sizeof</code> 是运算符，给出整个结构体占多少字节；<code>offsetof</code> 是 <code>&lt;stddef.h&gt;</code> 里的宏（不是函数），给出成员相对结构体开头的字节偏移。两者一起看，就能看到对齐填充.
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:8px;">

<div style="flex:1.15;min-width:0;">

```C
#include <stdio.h>
#include <stddef.h>

#define NAME_LEN 25
#define NATION_LEN 15

struct player {
  char name[NAME_LEN+1];
  int age;
  char gender;
  char sport;
  char nation[NATION_LEN+1];
  int score;
};

int main(void)
{
  printf("sizeof = %zu\n", sizeof(struct player));
  printf("name   @ %zu\n", offsetof(struct player, name));
  printf("age    @ %zu\n", offsetof(struct player, age));
  printf("gender @ %zu\n", offsetof(struct player, gender));
  printf("sport  @ %zu\n", offsetof(struct player, sport));
  printf("nation @ %zu\n", offsetof(struct player, nation));
  printf("score  @ %zu\n", offsetof(struct player, score));
  return 0;
}
```

</div>

<div style="flex:0.85;min-width:0;">

<div class="col-label">运行结果（x86-64）</div>

```text
sizeof = 56
name   @ 0
age    @ 28
gender @ 32
sport  @ 33
nation @ 34
score  @ 52
```

<div style="margin-top:5px;padding:5px 8px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<code>name</code> 占 0–25；<code>age</code> 前有 2B 填充（26–27）；<code>score</code> 前有 2B 填充（50–51）；总大小 56B.
</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/7-recursion-struct-basics/code/struct-linked/sizeof-demo.c" style="display:inline-block;margin-top:6px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 sizeof-demo.c</a>

</div>

</div>

<div style="margin-top:5px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
不同编译器/平台可能不同；把程序在自己的机器上跑一遍最可靠.
</div>

</div>

---

<!-- slide data-notes="" -->

##### 初始化结构体变量

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.7em;line-height:1.5;text-align:left;">

<div style="flex:1.15;">

```C
struct player {
  char name[NAME_LEN+1];
  int age;
  char gender;
  char sport;
  char nation[NATION_LEN+1];
  int score;
} a1 = {"C罗", 41, 'M', 'F', "葡萄牙", 900},
  a2 = {"梅西", 39, 'M', 'F', "阿根廷", 850};
```

</div>

<div style="flex:0.85;">

- 初始化式按成员声明顺序赋值
- 成员数可以少于结构体成员数
- 剩余成员自动初始化为 0
- C99 也支持指定初始化式：<code>{.name = "C罗", .score = 900}</code>
- 花括号只能用于初始化；普通赋值不能写 <code>p = { ... };</code>（C99 可用复合字面量 <code>(struct player){ ... }</code>）

<div style="margin-top:8px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
年龄和积分只作示例数据；初始化式中的表达式必须是常量（C99 对自动变量有所放宽）.
</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 访问结构体的成员

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.7em;line-height:1.5;text-align:left;">

<div style="flex:1.15;">

```C
printf("%s\n", a1.name);
printf("%d\n", a1.age);
printf("%c\n", a1.sport);

a1.age = 42;
a1.score += 10;

scanf("%d", &a1.age);
```

</div>

<div style="flex:0.85;">

- 用 <code>.</code> 访问成员：<code>结构体.成员</code>
- 成员是左值，可以赋值、自增
- <code>.</code> 的优先级很高，高于 <code>&</code>
- <code>scanf</code> 要传成员地址：<code>&amp;a1.age</code>

<div style="margin-top:8px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<code>scanf("%d", a1.age)</code> 错在少了 <code>&amp;</code>.
</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 整体赋值可以，整体比较不行

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.7em;line-height:1.5;text-align:left;">

<div style="flex:1.1;">

```C
struct player a = {"C罗", 41, 'M', 'F', "葡萄牙", 900};
struct player b = {"梅西", 39, 'M', 'F', "阿根廷", 850};

a = b;                         /* OK: 整体复制所有成员 */

/* if (a == b) ... */          /* 编译错误：结构体不能整体比较 */
if (strcmp(a.name, b.name) == 0 && a.age == b.age)
  printf("same\n");             /* 示例：逐成员比较 */
```

</div>

<div style="flex:0.9;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>赋值:</b> 合法；连结构体里的数组也会复制.
</div>

<div style="margin-top:8px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>比较:</b> C 没有整体比较；<code>==</code> 不能用于结构体.
</div>

<div style="margin-top:8px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
代码里注释掉的 <code>if (a == b)</code> 是编译错误；下面展示的是正确的逐成员比较。实际项目建议封装成 <code>same_player(a, b)</code> 函数.
</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/7-recursion-struct-basics/code/struct-linked/struct-compare.c" style="display:inline-block;margin-top:8px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 struct-compare.c</a>

</div>

</div>

---

<!-- slide data-notes="" -->

##### typedef: 给结构体一个真正的类型名

---

<div style="display:flex;align-items:flex-start;gap:20px;font-size:0.60em;line-height:1.34;text-align:left;">

<div style="flex:1.15;min-width:0;">

```C
typedef struct player {
  char name[NAME_LEN+1];
  int age;
  char gender;
  char sport;
  char nation[NATION_LEN+1];
  int score;
} Player;

struct player p1;   /* 用结构体标记 */
Player p2;          /* 用 typedef 别名 */
```

<div style="margin-top:5px;padding:4px 7px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>一行两件事:</b> 声明标记 <code>struct player</code> + 定义别名 <code>Player</code>；两者是同一类型，可互相赋值、传参.
</div>

</div>

<div style="flex:0.85;min-width:0;">

<table style="width:100%;border-collapse:collapse;font-size:0.92em;">
<tr><th style="text-align:left;padding:2px 4px;border-bottom:1px solid #d6d6c8;">写法</th><th style="text-align:left;padding:2px 4px;border-bottom:1px solid #d6d6c8;">变量声明</th></tr>
<tr><td style="padding:2px 4px;"><code>struct player</code></td><td style="padding:2px 4px;"><code>struct player a;</code></td></tr>
<tr><td style="padding:2px 4px;"><code>Player</code></td><td style="padding:2px 4px;"><code>Player a;</code></td></tr>
</table>

- <code>Player</code> 是类型名，用法像 <code>int</code>
- 结构标记 <code>struct player</code> 仍然可用
- 链表常见合并写法:<br><code>typedef struct node { ... } Node;</code>
- 内部自引用仍写 <code>struct node *next</code>（别名还没定义完）

</div>

</div>

---
<!-- slide data-notes="" -->

#####

---

<div class="bottom20"></div>

<hr class="width50 center">

## 未完待续

---


