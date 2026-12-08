---
password: "***REMOVED***"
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

## 结构体

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)



<!-- slide data-notes="" -->

##### 本讲主线: 从“打包数据”到“任务清单”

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
- 任务清单
</div>

</div>

<div style="margin-top:14px;padding:7px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;font-size:0.76em;line-height:1.45;">
<b>主线:</b> 先学会描述一个对象，再学会组织多个对象，最后用结构体数组完成一个小系统.
</div>

---
<!-- slide data-notes="" -->

##### 结构体: 把一件事的字段打包

---

<div style="font-size:0.72em;line-height:1.5;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>问题:</b> 数组只能存同类型元素；一个任务有编号、标题、优先级、完成状态，拆成多个数组后，信息就失联了。
</div>

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:12px;">

<div style="flex:1.05;">

<div class="col-label">一个任务</div>

```C
struct {
  int id;
  char title[TITLE_LEN+1];
  int priority;
  int done;
} task1, task2;
```

</div>

<div style="flex:0.95;">

- 成员可以具有不同的类型
- 成员有名字，访问时写名字
- 结构体把逻辑相关的数据打包成一个对象

<div style="margin-top:8px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #268bd2;border-radius:4px;">
task1 和 task2 都是“任务”，每个都有自己的 id、title、priority、done.
</div>

</div>

</div>

<div style="display:flex;align-items:stretch;gap:14px;margin-top:16px;">

<div style="flex:1;padding:10px 12px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:6px;">
<b>拆成多个数组</b><br>
<code>id[]</code>　<code>title[]</code><br>
<code>priority[]</code>　<code>done[]</code><br>
<span style="color:#586e75;">只能靠下标“猜”它们属于同一任务</span>
</div>

<div style="align-self:center;font-size:1.6em;color:#268bd2;">→</div>

<div style="flex:1;padding:10px 12px;background:#eef4e6;border-left:4px solid #859900;border-radius:6px;">
<b>一个结构体</b><br>
<code>task1 = { id, title, priority, done }</code><br>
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
struct task {
  int id;
  char title[TITLE_LEN+1];
  int priority;
  int done;
};
```

<div class="col-label" style="margin-top:10px;">2. 声明变量</div>

```C
struct task task1, task2;
```

</div>

<div style="flex:0.9;">

- <code>struct task</code> 是类型；<code>task</code> 是结构体标记（tag）
- 右大括号后的分号不能省
- <code>struct</code> 不能省略：<code>task task1;</code> 是错的
- 标记有独立名字空间，可以与普通变量同名

<div style="margin-top:8px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
也可以把“定义类型”和“声明变量”合并：
<div style="margin-top:4px;"><code>struct task { … } task1, task2;</code></div>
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
struct task task1;   /* 假设从地址 2000 开始，TITLE_LEN = 25 */
```

<div style="display:flex;align-items:stretch;gap:4px;margin-top:14px;">

<div style="flex:0 0 9%;padding:12px 4px;background:#dceaf5;border:2px solid #268bd2;border-radius:5px;text-align:center;">
<b>id</b><br><small>4B</small>
</div>
<div style="flex:0 0 42%;padding:12px 4px;background:#f5e7c8;border:2px solid #b58900;border-radius:5px;text-align:center;">
<b>title</b><br><small>26B（25 字符 + '\0'）</small>
</div>
<div style="flex:0 0 12%;padding:12px 4px;background:#dceaf5;border:2px solid #268bd2;border-radius:5px;text-align:center;">
<b>priority</b><br><small>4B</small>
</div>
<div style="flex:0 0 9%;padding:12px 4px;background:#dceaf5;border:2px solid #268bd2;border-radius:5px;text-align:center;">
<b>done</b><br><small>4B</small>
</div>

</div>

<div style="display:flex;gap:4px;margin-top:4px;color:#586e75;font-size:0.85em;">
<div style="flex:0 0 9%;">2000</div>
<div style="flex:0 0 42%;">2004</div>
<div style="flex:0 0 12%;">2030</div>
<div style="flex:0 0 9%;">2034</div>
</div>

<div style="margin-top:14px;padding:7px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
- 成员不是各自独立的变量，而是同一个结构体对象的一部分<br>
- 结构体整体赋值时，会复制这一整块内存（包括成员数组）
</div>

</div>

---
<!-- slide data-notes="" -->

##### 初始化结构体变量

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.7em;line-height:1.5;text-align:left;">

<div style="flex:1.15;">

```C
struct task {
 int id;
 char title[TITLE_LEN+1];
 int priority;
 int done;
} task1 = {1, "复习指针", 2},
  task2 = {2, "写实验报告", 1};
```

</div>

<div style="flex:0.85;">

- 初始化式按成员声明顺序赋值
- 成员数可以少于结构体成员数
- 剩余成员自动初始化为 0
- C99 也支持指定初始化式：<code>{.id = 1, .priority = 2}</code>

<div style="margin-top:8px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
初始化式中的表达式必须是常量（C99 对自动变量有所放宽）.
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
printf("%d\n", task1.id);
printf("%s\n", task1.title);

task1.id = 258;
task1.priority++;

scanf("%d", &task1.priority);
```

</div>

<div style="flex:0.85;">

- 用 <code>.</code> 访问成员：<code>结构体.成员</code>
- 成员是左值，可以赋值、自增
- <code>.</code> 的优先级很高，高于 <code>&</code>
- <code>scanf</code> 要传成员地址：<code>&amp;task1.priority</code>

<div style="margin-top:8px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<code>scanf("%d", task1.priority)</code> 错在少了 <code>&amp;</code>.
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
struct { int id; char title[20]; } a, b;

a = b;       /* OK: 整体复制所有成员 */
if (a == b)  /* 编译错误 */
  printf("same\n");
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
要比较就写函数，逐成员比较：
<code>a.id == b.id &amp;&amp; strcmp(a.title,b.title) == 0</code>
</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/struct-compare.c" style="display:inline-block;margin-top:8px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 struct-compare.c</a>

</div>

</div>

---
<!-- slide data-notes="" -->

##### typedef: 给结构体一个真正的类型名

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.7em;line-height:1.5;text-align:left;">

<div style="flex:1.1;">

```C
typedef struct {
  int id;
  char title[TITLE_LEN+1];
  int priority;
  int done;
} Task;

Task task1, task2;
```

</div>

<div style="flex:0.9;">

<table style="width:100%;border-collapse:collapse;font-size:0.9em;">
<tr><th style="text-align:left;padding:3px 5px;border-bottom:1px solid #d6d6c8;">写法</th><th style="text-align:left;padding:3px 5px;border-bottom:1px solid #d6d6c8;">变量声明</th></tr>
<tr><td style="padding:3px 5px;"><code>struct task</code></td><td style="padding:3px 5px;"><code>struct task t;</code></td></tr>
<tr><td style="padding:3px 5px;"><code>typedef … Task</code></td><td style="padding:3px 5px;"><code>Task t;</code></td></tr>
</table>

- <code>Task</code> 是类型名，用法像 <code>int</code>
- <code>struct task</code> 的标记仍然存在
- 后面链表代码会继续使用结构体标记

</div>

</div>

---
<!-- slide data-notes="" -->

##### 枚举: 给“少量取值”起名字

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.7em;line-height:1.5;text-align:left;">

<div style="flex:1.05;">

<div class="col-label">直接写整数</div>

```C
int s;
s = 2;   /* 2 代表红心？ */
```

<div class="col-label" style="margin-top:8px;">用宏命名</div>

```C
#define CLUBS    0
#define DIAMONDS 1
#define HEARTS   2
#define SPADES   3
```

</div>

<div style="flex:0.95;">

<div style="padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>问题:</b><br>
- 看不出 <code>s</code> 只有 4 种取值<br>
- <code>2</code> 的含义不明确<br>
- 宏没有类型，调试器里也看不到名字
</div>

<div style="margin-top:8px;padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>枚举:</b> 把可能的值列出来，并给每个值一个名字.
</div>

```C
enum suit {CLUBS, DIAMONDS, HEARTS, SPADES};
enum suit s = HEARTS;
```

</div>

</div>

---
<!-- slide data-notes="" -->

##### 枚举的声明与取值

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.7em;line-height:1.5;text-align:left;">

<div style="flex:1.1;">

<div class="col-label">标记 / typedef</div>

```C
enum suit {CLUBS, DIAMONDS, HEARTS, SPADES};
enum suit s1, s2;

typedef enum {CLUBS, DIAMONDS, HEARTS, SPADES} Suit;
Suit s3, s4;
```

<div class="col-label" style="margin-top:8px;">默认值 / 显式值</div>

```C
enum suit {CLUBS=1, DIAMONDS=2, HEARTS=3, SPADES=4};
enum EGA {BLACK, LT_GRAY=7, DK_GRAY, WHITE=15};
```

</div>

<div style="flex:0.9;">

- 枚举常量默认从 0 开始，依次加 1
- 可以显式指定任意整数，也可以重复
- 未指定时，比前一个常量值大 1

<div style="margin-top:8px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<code>BLACK=0, LT_GRAY=7, DK_GRAY=8, WHITE=15</code>
</div>

</div>

</div>

---
<!-- slide data-notes="" -->

##### 枚举本质上就是整数

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.7em;line-height:1.5;text-align:left;">

<div style="flex:1.05;">

```C
int i;
enum {CLUBS, DIAMONDS, HEARTS, SPADES} s;

i = DIAMONDS;   /* i = 1 */
s = 0;          /* s = CLUBS */
s++;            /* s = DIAMONDS */
i = s + 2;      /* i = 3 */
```

</div>

<div style="flex:0.95;">

- 枚举常量可以和普通整数混用
- <code>s</code> 在内存里仍是整型
- 枚举提供“名字”，**不提供额外的类型检查**

<div style="margin-top:8px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
不要依赖枚举阻止非法赋值；需要时用 <code>switch</code> 做显式分支.
</div>

</div>

</div>

---
<!-- slide data-notes="" -->

##### 枚举演示: 数字怎么变回名字

---

<div style="font-size:0.66em;line-height:1.45;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
枚举常量在内存里是整数；直接 <code>printf("%d", HEARTS)</code> 只会打印 2。要打印名字，需要显式映射。
</div>

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:10px;">

<div style="flex:1.15;">

```C
enum suit { CLUBS, DIAMONDS, HEARTS, SPADES };

const char *suit_name(enum suit s)
{
    switch (s) {
    case CLUBS:    return "CLUBS";
    case DIAMONDS: return "DIAMONDS";
    case HEARTS:   return "HEARTS";
    case SPADES:   return "SPADES";
    }
    return "UNKNOWN";
}
```

</div>

<div style="flex:0.85;">

<div class="col-label">运行结果</div>

```text
0 -> CLUBS
1 -> DIAMONDS
2 -> HEARTS
3 -> SPADES
```

```C
for (int i = CLUBS; i <= SPADES; i++)
  printf("%d -> %s\n", i,
         suit_name((enum suit)i));
```

</div>

</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/enum-demo.c" style="display:inline-block;margin-top:6px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 enum-demo.c</a>

</div>

---
<!-- slide data-notes="" -->

##### const struct: 只读访问

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.68em;line-height:1.5;text-align:left;">

<div style="flex:1.1;">

```C
void print_task(const struct task *p)
{
  printf("%d %s\n", p->id, p->title);
  /* p->priority = 3;   编译错误: 不能通过 p 修改 */
}

const struct task fixed = {1, "复习指针", 2, 0};
```

</div>

<div style="flex:0.9;">

- <code>const struct task *p</code>：不能通过 <code>p</code> 修改成员，也避免复制整个结构体
- <code>const struct task fixed</code>：初始化后成员只读
- 读 <code>p-&gt;title</code> 可以；写 <code>p-&gt;priority</code> 编译错误
- <code>const</code> 是编译器检查，不是“编译期常量”

<div style="margin-top:8px;padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
结构体作为参数时，<code>const struct task *</code> 比按值传参更省复制，也表达“只读”.
</div>

</div>

</div>

---
<!-- slide data-notes="" -->

##### 结构体作为参数和返回值

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.66em;line-height:1.45;text-align:left;">

<div style="flex:1.15;">

```C
void print_task(struct task p)
{
  printf("%d %s %d\n", p.id, p.title, p.priority);
}

struct task build_task(int id, const char *title, int priority)
{
  struct task p;
  p.id = id;
  strcpy(p.title, title);
  p.priority = priority;
  return p;
}
```

</div>

<div style="flex:0.85;">

- 结构体可以按值传参，也可以按值返回
- 传参/返回时会复制整个结构体
- 结构体很大时，复制开销大
- 可以改用“指向结构体的指针”避免复制；成员访问改用 <code>-&gt;</code>

<div style="margin-top:8px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<code>p-&gt;id</code> 等价于 <code>(*p).id</code>
</div>

</div>

</div>

---
<!-- slide data-notes="" -->

##### 嵌套的结构体

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.68em;line-height:1.5;text-align:left;">

<div style="flex:1.1;">

```C
struct person_name {
  char first[FIRST_NAME_LEN+1];
  char middle_initial;
  char last[LAST_NAME_LEN+1];
};

struct student {
  struct person_name name;
  int id, age;
  char sex;
};
```

</div>

<div style="flex:0.9;">

- 结构体可以包含数组，也可以包含另一个结构体
- 访问嵌套成员要连续使用 <code>.</code>
- <code>student1.name.first</code> 表示“学生的名字中的 first”

```C
strcpy(student1.name.first, "Fred");
```

<div style="margin-top:8px;padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
结构体与数组可以无限组合：数组元素可以是结构体，结构体成员也可以是数组.
</div>

</div>

</div>

---
<!-- slide data-notes="" -->

##### 结构体数组: 一个简单的任务清单

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.7em;line-height:1.5;text-align:left;">

<div style="flex:1.05;">

```C
struct task tasks[100];
```

- <code>tasks[i]</code> 是第 i 个任务
- <code>tasks[i].id</code> 访问成员
- <code>tasks[i].title[0]</code> 访问标题中的字符
- <code>print_task(tasks[i])</code> 把任务传给函数

</div>

<div style="flex:0.95;">

<div style="padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
结构体数组把“多个对象”组织成一张表；用下标选中对象，再用 <code>.</code> 选中字段.
</div>

<div style="margin-top:8px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
这也是后面“任务清单”程序的数据结构基础.
</div>

</div>

</div>

---
<!-- slide data-notes="" -->

##### 初始化结构体数组

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.64em;line-height:1.4;text-align:left;">

<div style="flex:1.1;">

```C
struct dialing_code {
  char *country;
  int code;
};

const struct dialing_code country_codes[] =
  { {"Argentina", 54}, {"Bangladesh", 880},
    {"Brazil", 55},    {"China", 86},
    {"France", 33},    {"Japan", 81} };
```

</div>

<div style="flex:0.9;">

- 外层大括号是数组，每个内层大括号是一个结构体
- 内层大括号可以省略，但不建议
- 数组元素在程序运行期间不改变时，可以加 <code>const</code>
- C99 指定初始化：<code>{[0].id = 1, [0].priority = 2}</code>

</div>

</div>

---
<!-- slide data-notes="" -->

##### 程序: 维护任务清单

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.68em;line-height:1.45;text-align:left;">

<div style="flex:1.05;">

```text
Enter operation code: a
Enter task id: 1
Enter task title: 复习指针
Enter priority: 2

Enter operation code: c
Enter task id: 1

Enter operation code: p
ID   Title          Priority   Status
1    复习指针       2          done
```

</div>

<div style="flex:0.95;">

- 任务存放在 <code>struct task tasks[]</code> 中
- <code>num_tasks</code> 跟踪当前任务数
- 支持添加、搜索、完成、打印
- 主循环读操作码，<code>switch</code> 分发到各函数

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/tasklist.c" style="display:inline-block;margin-top:8px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 tasklist.c</a>

</div>

</div>

---
<!-- slide data-notes="" -->

##### 课堂编码: 任务清单（struct 版）

---

<div style="font-size:0.7em;line-height:1.45;text-align:left;">

==任务==: 补全 <code>tasklist.c</code>，任务必须存放在 <code>struct task tasks[MAX_TASKS]</code> 中；不得用多个并行数组替代.

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:10px;">

<div style="flex:1.05;">

<b>必做</b>

1. <code>find_task</code>: 按编号查找，返回下标；找不到返回 <code>-1</code>.<br>
2. <code>add_task</code>: 先判重、再判满，读入 id/title/priority，新任务 <code>done=0</code>，<code>num_tasks++</code>.

<div style="margin-top:8px;"><b>进阶 / 挑战</b></div>

3. <code>search_task</code>: 打印标题、优先级、状态；找不到输出 <code>Task not found.</code><br>
4. <code>complete_task</code>: 找到则将 <code>done</code> 置 1.<br>
5. <code>print_tasks</code>: 打印表头，再逐行输出所有任务.

</div>

<div style="flex:0.95;">

样例操作：

```text
a 1 复习指针 2
s 1
c 1
p
q
```

<div style="margin-top:8px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
先完成必做两个函数；添加前先 <code>find_task</code> 判重，再检查数组是否已满.
</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/tasklist.c" style="display:inline-block;margin-top:8px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 tasklist.c</a>

</div>

</div>

</div>

---
<!-- slide data-notes="" -->

##### 任务参考: 五个函数的实现

---

<div id="task-ref" style="font-size:0.6em;line-height:1.4;text-align:left;">

<style>#task-ref pre code{font-size:12px!important;line-height:1.2!important;}</style>

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
只展示五个函数体；结构体定义、全局数组和 <code>main</code> 已在 <code>tasklist.c</code> 中。
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:7px;">

<div style="flex:1;min-width:0;">

```C
int find_task(int id)
{
  for (int i = 0; i < num_tasks; i++)
    if (tasks[i].id == id)
      return i;
  return -1;
}

void add_task(void)
{
  int id, priority;
  char title[TITLE_LEN + 1];

  printf("Enter task id: ");
  scanf("%d", &id);

  if (find_task(id) != -1) {
    printf("Task already exists.\n");
    return;
  }
  if (num_tasks == MAX_TASKS) {
    printf("Task list is full.\n");
    return;
  }

  printf("Enter task title: ");
  scanf(" %25[^\n]", title);
  printf("Enter priority: ");
  scanf("%d", &priority);

  tasks[num_tasks].id = id;
  strcpy(tasks[num_tasks].title, title);
  tasks[num_tasks].priority = priority;
  tasks[num_tasks].done = 0;
  num_tasks++;
}
```

</div>

<div style="flex:1;min-width:0;">

```C
void search_task(void)
{
  int id;
  printf("Enter task id: ");
  scanf("%d", &id);

  int i = find_task(id);
  if (i == -1) {
    printf("Task not found.\n");
    return;
  }

  printf("ID: %d\n", tasks[i].id);
  printf("Title: %s\n", tasks[i].title);
  printf("Priority: %d\n", tasks[i].priority);
  printf("Status: %s\n",
         tasks[i].done ? "done" : "not done");
}

void complete_task(void)
{
  int id;
  printf("Enter task id: ");
  scanf("%d", &id);

  int i = find_task(id);
  if (i == -1) {
    printf("Task not found.\n");
    return;
  }
  tasks[i].done = 1;
}

void print_tasks(void)
{
  printf("ID   Title                 Priority   Status\n");
  for (int i = 0; i < num_tasks; i++) {
    printf("%-4d %-21s %-10d %s\n",
           tasks[i].id, tasks[i].title,
           tasks[i].priority,
           tasks[i].done ? "done" : "not done");
  }
}
```

</div>

</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/tasklist-impl.c" style="display:inline-block;margin-top:5px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 tasklist-impl.c</a>

</div>

---
<!-- slide data-notes="" -->

##### 课堂小测

---

1. 用结构体标记 `point` 声明含 `int x, y;` 的类型，并定义变量 `pt`；再用 typedef 定义类型名 `Point` 怎么写？

2. 已知 `struct point { int x, y; } p;`，`p.x` 中的 `.` 运算符优先级如何？`scanf("%d", &p.x)` 为什么不能写成 `scanf("%d", p.x)`？

3. 代码阅读: `struct { int x; } a, b; a.x = 1; b = a; b.x = 2;` 执行后 `a.x` 是多少？这说明结构体赋值是"复制"还是"共享"？

4. 纠错: `struct task a, b; if (a == b) ...` 错在哪里？应怎么改？

---


<!-- slide data-notes="" -->

#####

---

<div class="bottom20"></div>

<hr class="width50 center">

## 未完待续

---


