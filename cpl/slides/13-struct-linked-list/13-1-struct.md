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

##### 提纲

---

- 结构体变量: 把相关的数据打包

- 声明、初始化与操作

- 结构体类型与 typedef

- 枚举与 const

- 结构体作为参数和返回值

- 嵌套的结构体

- 结构体数组与案例: 任务清单

---


<!-- slide data-notes="" -->


##### 结构体变量

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.2;font-size:0.6em;">

```C{.line-numbers}
struct {
  int id;
  char title[TITLE_LEN+1];
  int priority;
  int done;
} task1, task2;
```

</div>

<div style="flex:1;font-size:0.6em;">

结构体与数组的特性不同. 

- 结构体的元素(成员)不需要具有相同的类型. 

- 成员有名字——访问时==写名字==, 不写位置。

在某些语言中, 结构体称为记录, 成员称为字段. 

一个任务有编号、标题、优先级和完成状态——数组只能存同类型, 拆成四个数组就互不关联了。==结构体==把一件事物的信息==打包==在一起: 

声明两个结构体变量, 存任务清单里的任务信息:

</div>

</div>

<svg viewBox="0 0 400 125" style="display:block;width:900px;max-width:100%;height:auto;flex-shrink:0;margin:0 auto;" role="img" aria-label="三个平行数组与一个结构体的对比">
  <defs>
    <marker id="struct-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="8" y="14" font-size="10" fill="#dc322f">拆成多个数组</text>
    <text x="210" y="14" font-size="10" fill="#268bd2">一个结构体 (打包)</text>

    <rect x="8" y="24" width="120" height="30" rx="3" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.2"/>
    <text x="14" y="43" font-size="8.5" fill="#073642">id: 1</text>
    <rect x="8" y="54" width="120" height="30" rx="3" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.2"/>
    <text x="14" y="73" font-size="8.5" fill="#073642">title: "复习指针"</text>
    <rect x="8" y="84" width="120" height="30" rx="3" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.2"/>
    <text x="14" y="103" font-size="8.5" fill="#073642">priority: 2</text>

    <text x="134" y="64" font-size="8" fill="#dc322f" text-anchor="middle">各自独立</text>
    <text x="134" y="76" font-size="8" fill="#dc322f" text-anchor="middle">独立内存</text>

    <line x1="150" y1="69" x2="204" y2="69" stroke="#268bd2" stroke-width="1.6" marker-end="url(#struct-arrow)"/>
    <text x="177" y="61" font-size="8.5" fill="#268bd2" text-anchor="middle">打包</text>

    <rect x="210" y="24" width="150" height="90" rx="5" fill="#fdf6e3" stroke="#268bd2" stroke-width="2"/>
    <line x1="210" y1="54" x2="360" y2="54" stroke="#93a1a1" stroke-width="1"/>
    <line x1="210" y1="84" x2="360" y2="84" stroke="#93a1a1" stroke-width="1"/>
    <text x="220" y="43" font-size="8.5" fill="#073642">id: 1</text>
    <text x="220" y="73" font-size="8.5" fill="#073642">title: "复习指针"</text>
    <text x="220" y="103" font-size="8.5" fill="#073642">priority: 2</text>

    <path d="M366,24 L374,24 L374,114 L366,114" fill="none" stroke="#859900" stroke-width="1.3"/>
    <text x="378" y="72" font-size="8" fill="#859900">连续</text>

    <text x="8" y="122" font-size="8.5" fill="#586e75">数组只能存同类型; 结构体成员可不同类型, 按名字访问</text>
  </g>
</svg>

<!-- slide data-notes="" -->


##### 结构体变量: 内存布局

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1;font-size:0.6em;">

<div style="text-align:center;">三个成员按==声明顺序==连续存放:</div>



</div>

<div style="flex:1.1;font-size:0.6em;">

- 数组是一段连续内存——结构体内部同样是"一段连续内存, 成员依次排开"

- 这也解释了结构体为什么能==整体赋值== (把整段内存复制过去)

</div>

</div>

<!-- slide data-notes="" -->


##### 声明结构体变量

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.2;font-size:0.6em;">

```C{.line-numbers}
struct {
  int id;
  char title[TITLE_LEN+1];
  int priority;
  int done;
} task1, task2;

struct {
  char name[TITLE_LEN+1];
  int id;
  char sex;
} employee1, employee2;
```

</div>

<div style="flex:1;font-size:0.58em;line-height:1.35;">

<div style="display:flex;align-items:flex-start;gap:24px;">



<div style="flex:1;">

假设: 

- task1位于地址2000. 

- 整数占用4个字节. 

- TITLE_LEN的值为25. 

- 成员之间没有间隙.


结构体的抽象示意: 



成员的值将在稍后放入盒子中.


每个结构体代表一种新的作用域. 

在该作用域内声明的任何名称都不会与程序中的其他名称冲突. 

每个结构体都为它的成员设置了独立的名字空间.

</div>

</div>

</div>

</div>

<!-- slide data-notes="" -->


##### 初始化结构体变量

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.2;font-size:0.6em;">

```C
struct {
 int id;
 char title[TITLE_LEN+1];
 int priority;
 int done;
} task1 = {1, "复习指针", 2},
  task2 = {2, "写实验报告", 1};
```

</div>

<div style="flex:1;font-size:0.6em;">

<div style="display:flex;align-items:flex-start;gap:24px;">



<div style="flex:1;">

声明结构体变量的同时可以初始化:



结构体初始化式遵循类似于数组初始化式的规则. 

结构体初始化式中使用的表达式必须是常量. (这个限制在 C99 中放宽了)

初始化式的成员数可以少于它所初始化的结构体. 

任何"剩余的"成员用 0 作为其初始值.

</div>

</div>

</div>

</div>

<!-- slide data-notes="" -->


##### 对结构体的操作

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.3;font-size:0.6em;">

```C{.line-numbers}
printf("Task id: %d\n", task1.id);
printf("Task title: %s\n", task1.title);
printf("Priority: %d\n", task1.priority);
```

```C
task1.id = 258;     
 /* changes task1's task id */
task1.priority++;
 /* changes task1's priority */
```

```C
scanf("%d", &task1.priority);
```

</div>

<div style="flex:1;font-size:0.6em;">

<div style="display:flex;align-items:flex-start;gap:24px;">



<div style="flex:1;">

要访问结构体中的成员, 首先写出结构体的名称, 然后写一个句点, 再写出成员的名称. 

打印 task1 成员值的语句:

结构体的成员是左值. 

它们可以做赋值的目标, 也可以出现在自增/自减表达式里:

用于访问结构体成员的句点实际上是一个 C 运算符. 

它比几乎所有运算符优先级都高。例子:

`.`运算符优先级高于`&`运算符, 因此`&`计算task1.priority的地址.


结构体另一个常用操作是赋值: 

`task2 = task1;`

该语句的效果是将 task1.id 复制到task2.id, 将 task1.title 复制到 task2.title , 依此类推.

</div>

</div>

</div>

</div>

<!-- slide data-notes="" -->


##### 对结构体的操作 (续)

---

<div style="font-size:0.94em;">

`=`运算符无法用于复制数组, 但在复制结构体时也会复制嵌在结构体中的数组. 

有的程序员利用此属性创建"空"结构体来封装稍后将复制的数组: 

```C
struct { int a[10]; } a1, a2;
a1 = a2;
 /* legal, since a1 and a2 are structures */
```

</div>

---


<!-- slide data-notes="" -->


##### 演示: 结构体能赋值, 不能比

---

<div style="font-size:0.8em;">

```C
struct { int id; char title[20]; } a, b;

a = b;                  /* OK: 整体赋值 (连数组都复制) */
if (a == b)             /* 编译错误! C 不提供整体比较 */
    printf("same\n");
```

</div>

编译报错 (GCC): `invalid operands to binary '=='`

- 整体赋值 `a = b` 合法, 结构体里的数组也跟着复制了

- 但 `a == b` ==编译不通过==——C 只给了赋值, 没给比较

- 想比较就写函数, ==逐成员比==: `a.id == b.id && strcmp(a.title, b.title) == 0`

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/struct-compare.c" style="display:inline-block;margin-top:8px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 struct-compare.c</a>

---

<!-- slide data-notes="" -->


##### 结构体类型

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.4;font-size:0.58em;">

```C{.line-numbers}
struct task {
  int id;
  char title[TITLE_LEN+1];
  int priority;
  int done;
};
```

```C
struct task {
 int id;
 char title[TITLE_LEN+1];
 int priority;
 int done;
} task1, task2;
```

```C
struct task task1 = {1, "复习指针", 2};
struct task task2;
task2 = task1; /* legal; both tasks have the same type */
```

</div>

<div style="flex:1;font-size:0.56em;line-height:1.22;">

<div style="display:flex;align-items:flex-start;gap:24px;">



<div style="flex:1;">

要声明多个成员相同的结构体变量, 需要一个代表"类型"的名称:

- 声明一个"结构体标记"

- 使用typedef定义类型名

名为task的结构体标记的声明 (注意分号必须跟在右大括号后):

task标记可用于声明变量 (struct不能省略):

`struct task task1, task2;`

`task task1, task2;   /*** WRONG ***/`

task不是类型名; 结构体标记只在struct后有意义, 因此不会与其他名称冲突.

结构体标记的声明可与结构体变量的声明相结合; 所有声明为struct task类型的结构体相互兼容:



</div>

</div>

</div>

</div>

<!-- slide data-notes="" -->


##### 定义结构体类型 (typedef)

---

除了声明结构体标记, 还可以用typedef定义真实的类型名——一个名为Task的类型的定义: 

```C
typedef struct {
  int id;
  char title[TITLE_LEN+1];
  int priority;
  int done;
} Task;
```

Task的使用方式与内置类型相同: 

`Task task1, task2;`


命名结构体时可以选择结构体标记或typedef; 后面讲到链表时, 还会用到结构体标记.

---


<!-- slide data-notes="" -->


##### 枚举

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.4;font-size:0.6em;">

```C
int s;   /* s will store a suit */
…
s = 2;   /* 2 represents "hearts" */
```

```C{.line-numbers}
#define SUIT     int
#define CLUBS    0
#define DIAMONDS 1
#define HEARTS   2
#define SPADES   3
```

</div>

<div style="flex:1;font-size:0.6em;">

在许多程序中, 我们需要只有少量有意义的值的变量.

存扑克牌花色的变量只该有 4 种值: 梅花、方片、红心、黑桃。

可以把花色声明成整数, 用一组编码表示四种花色:

这样做的问题:
- 读代码的人看不出 s 只有 4 种可能值。
- 2 的意义不明确.

用宏给花色"类型"和四个名字——思路可行, 但还有更好的办法:

</div>

</div>

<!-- slide data-notes="" -->

##### 枚举 (续)

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.4;font-size:0.6em;">

```C
SUIT s;
…
s = HEARTS;
```

</div>

<div style="flex:1;font-size:0.6em;">

上一个示例的改进版本:

但宏的问题:
- 没有指出宏表示具有相同"类型"的值.
- 如果可能值的数量很多, 那么为每个值定义一个宏是很麻烦的.
- 预处理器会删除名称 CLUBS、DIAMONDS、HEARTS 和 SPADES, 因此它们在调试期间将不可用.

C 提供了一种特殊类型, 专为具有少量可能值的变量而设计.

**枚举类型**是其值由程序员列出("枚举")的类型.

每个值都必须有一个名称(枚举常量).

</div>

</div>

<!-- slide data-notes="" -->


##### 枚举标记和类型名称

---

与结构体一样, 有两种命名枚举的方法: 声明标记或使用typedef创建真正的类型名称. 

枚举标记类似于结构体标记: 
`enum suit {CLUBS, DIAMONDS, HEARTS, SPADES};`

suit变量将以下列方式声明: 
`enum suit s1, s2;`


也可以使用typedef把Suit定义为类型名称: 
```C
typedef enum {CLUBS, DIAMONDS, HEARTS, SPADES} Suit;
Suit s1, s2;
```

在 C89 中, 使用typedef命名枚举是创建布尔类型的极好方法: 
`typedef enum {FALSE, TRUE} Bool;`

---


<!-- slide data-notes="" -->


##### 枚举作为整数 (1/2): 默认值与显式值

---

<style>.enum-int pre{font-size:16px;line-height:1.25;padding:6px 10px;margin:4px 0;}.enum-int pre code{max-height:none;padding:2px 4px;overflow:hidden!important;}</style>

<div style="display:flex;align-items:flex-start;gap:24px;">

<div class="enum-int" style="flex:1.25;font-size:0.6em;">

```C
enum suit {CLUBS = 1, DIAMONDS = 2,
          HEARTS = 3, SPADES = 4};
```

```C
enum dept {RESEARCH = 20,
          PRODUCTION = 10, SALES = 25};
```

```C
enum EGA_colors {BLACK, LT_GRAY = 7,
                DK_GRAY, WHITE = 15};
```

</div>

<div style="flex:1;font-size:0.6em;">

在系统内部, C 将枚举常量视为整数: 默认从 0 开始, 依次加 1——花色枚举中 CLUBS、DIAMONDS、HEARTS、SPADES 分别为 0、1、2、3.

- 可为枚举常量指定任意整数值, 不必按顺序; 两个常量取相同值也合法.

- 未指定值时, 比前一个常量大 1; 第一个默认为 0.

EGA_colors 中: BLACK 为 0, LT_GRAY 为 7, DK_GRAY 为 8, WHITE 为 15.

</div>

</div>

---


<!-- slide data-notes="" -->


##### 枚举作为整数 (2/2): 与普通整数混用

---

<style>.enum-int pre{font-size:16px;line-height:1.25;padding:6px 10px;margin:4px 0;}.enum-int pre code{max-height:none;padding:2px 4px;overflow:hidden!important;}</style>

<div style="display:flex;align-items:flex-start;gap:24px;">

<div class="enum-int" style="flex:1.1;font-size:0.62em;">

```C{.line-numbers}
int i;
enum {CLUBS, DIAMONDS, HEARTS, SPADES} s;

i = DIAMONDS;   /* i is now 1            */
s = 0;          /* s is now 0 (CLUBS)    */
s++;            /* s is now 1 (DIAMONDS) */
i = s + 2;      /* i is now 3            */
```

</div>

<div style="flex:1;font-size:0.65em;line-height:1.55;">

枚举值可以==与普通整数混合==——`s` 被视为整型变量, 枚举常量就是整数 0、1、2、3 的名称.

- `i = DIAMONDS;` → i 为 1
- `s = 0;` → s 变成 CLUBS
- `s++;` → s 变成 DIAMONDS
- `i = s + 2;` → i 为 3

<div style="margin-top:10px;padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
枚举提供“名字”，但不提供额外的类型检查；需要更强约束时，后续可用 `enum` 配合 switch 做分支。
</div>

</div>

</div>

---


<!-- slide data-notes="" -->


##### 类型限定符 (const 等)

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.3;font-size:0.6em;">

```C
const int n = 10;
const int tax_brackets[] =
  {750, 2250, 3750, 5250, 7000};
```

```C
const int n = 10;
static int a[n]; /*** 错误的: 静态数组长度必须是常量表达式 ***/
```

</div>

<div style="flex:1;font-size:0.6em;">

类型限定符: ==const== (只读) 与 ==volatile== (少见); C99 还有 ==restrict== (只用于指针). 例子:

把对象声明成 const 的好处: 
- ==const== 是一种文档（自说明）. 
- 允许编译器检查对象的值是否未更改. 
- 提醒编译器对象可以存储在ROM(只读存储器)中.


const 与 `#define` 不同: 宏只做==文本替换==（没有类型、没有作用域，调试器中不可见）；const 对象==有类型、有作用域、有地址==，但不是常量表达式，不能用作 static 数组长度等场合。

</div>

</div>

<!-- slide data-notes="" -->


##### 结构体作为参数和返回值

---

<style>.struct-param pre{font-size:16px;line-height:1.25;padding:6px 10px;margin:4px 0;}.struct-param pre code{max-height:none;padding:2px 4px;overflow:hidden!important;}</style>

<div style="display:flex;align-items:flex-start;gap:24px;">

<div class="struct-param" style="flex:1.35;font-size:0.55em;">

```C{.line-numbers}
void print_task(struct task p)
{
  printf("Task id: %d\n", p.id);
  printf("Task title: %s\n", p.title);
  printf("Priority: %d\n", p.priority);
}
```

```C
print_task(task1);
```

```C{.line-numbers}
struct task build_task(int id,
                       const char *title,
                       int priority)
{
  struct task p;

  p.id = id;
  strcpy(p.title, title);
  p.priority = priority;
  return p;
}
```

```C
task1 = build_task(1, "复习指针", 2);
```

</div>

<div style="flex:1;font-size:0.6em;">

函数可以有结构体类型的参数和返回值.

- `print_task`: 调用时把 task1 的==所有成员复制==给形参 p.

- `build_task`: 构造并返回 `struct task`; 返回时同样复制所有成员.

- 结构体很大时复制开销大, 可以改用指向结构体的指针来代替结构体本身.

- 通过指针访问成员要用 `->` 运算符; 之前见过指针作参数/返回值 (swap、max_min), 用法完全一样, 后面讲链表时细讲.

</div>

</div>

<!-- slide data-notes="" -->


##### 嵌套的结构体

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.3;font-size:0.6em;">

```C{.line-numbers}
struct person_name {
  char first[FIRST_NAME_LEN+1];
  char middle_initial;
  char last[LAST_NAME_LEN+1];
};
```

```C{.line-numbers}
struct student {
  struct person_name name;
  int id, age;
  char sex;
} student1, student2;
```

</div>

<div style="flex:1;font-size:0.6em;">

<div style="display:flex;align-items:flex-start;gap:24px;">



<div style="flex:1;">

结构体和数组可以无限制地组合. 

数组可以有结构体作为元素, 结构体可以包含数组和结构体作为成员. 

将一个结构体嵌套在另一个结构体中通常很有用. 

假设 person_name 是这样的结构体:

我们可以使用person_name作为更大结构体的一部分:

访问student1的名字、中间名首字母或姓氏需两次应用`.`运算符: 

`strcpy(student1.name.first, "Fred");`

</div>

</div>

</div>

</div>

<!-- slide data-notes="" -->


##### 结构体数组

---

数组和结构体的最常见组合之一是其元素是结构体的数组. 

这种数组可以作为一个简单的任务清单. 

能够存储100个任务信息的结构体task数组: 

`struct task tasks[100];`


通过取下标来访问数组中的任务: 
`print_task(tasks[i]);`

访问结构体task中的成员需要结合使用下标和成员选择: 
`tasks[i].id = 883;`

访问任务标题中的单个字符需要先取下标, 然后是选择成员, 然后再取下标: 
`tasks[i].title[0] = '\0';`

---


<!-- slide data-notes="" -->


##### 初始化结构体数组

---

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.4;font-size:0.6em;">

```C
struct dialing_code {
  char *country;
  int code;
};

const struct dialing_code country_codes[] =
  { {"Argentina",            54}, {"Bangladesh",      880},
    {"Brazil",               55}, {"China",            86},
    {"France",               33}, {"Germany",          49},
    {"India",                91}, {"Japan",             81},
    {"Mexico",               52}, {"Russia",             7},
    {"South Korea",          82}, {"United Kingdom",    44},
    {"United States",         1}, {"Vietnam",           84} };
```



</div>

<div style="flex:1;font-size:0.6em;">

初始化结构体数组的方式与初始化多维数组的方式大致相同.

每个结构体都有自己的大括号括起来的初始化式; 数组的初始化式将另一组大括号包裹在结构体初始化式的外围.

初始化结构体数组的一个原因是它包含在程序执行期间不会改变的信息.

示例: 存储拨打国际电话时使用的国家/地区代码的数组.

数组的元素将是存储国家名称及其代码的结构体:

每个结构体值两边的内层大括号是可选的.

</div>

</div>

<!-- slide data-notes="" -->

##### 初始化结构体数组 (续)

---

C99 的指定初始化式允许每一项有多个指示符.

声明 tasks 数组, 使用指定初始化式来包含一个任务:

```C
struct task tasks[100] =
 {[0].id = 1, [0].priority = 2,
  [0].title[0] = '\0'};
```

初始化式中的前两项使用两个指示符; 最后一项使用三个.

<!-- slide data-notes="" -->

##### 程序: 维护任务清单

---

<style>.io34 pre{font-size:15px;line-height:1.18;padding:8px 10px;margin:0;}.io34 pre code{max-height:none;padding:2px 4px;overflow:hidden!important;}</style>

<div style="display:flex;align-items:flex-start;gap:24px;">

<div class="io34" style="flex:1.15;font-size:0.58em;">

```
Enter operation code: a
Enter task id: 1
Enter task title: 复习指针
Enter priority: 2

Enter operation code: c
Enter task id: 1

Enter operation code: p
ID   Title                 Priority   Status
1    复习指针              2          done

Enter operation code: q
```

</div>

<div style="flex:1;font-size:0.6em;">

从 `tasklist.c` 的框架开始写: 程序演示==结构体数组与函数==的实战——任务存在 `struct task tasks[]` 中, 每个结构体含编号、标题、优先级和完成状态.

支持的操作: 添加 (a)、搜索 (s)、完成 (c)、打印 (p)、退出 (q).

`num_tasks` 跟踪当前任务数.

- 主循环: 读操作码 → `switch` 分发到 `add_task`/`search_task`/`complete_task`/`print_tasks`; `q` 退出.

- 代码结构: `struct task` 定义 → 各操作函数 → `main` 主循环.

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/tasklist.c" style="display:inline-block;margin-top:8px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 tasklist.c</a>

</div>
</div>

---


<!-- slide data-notes="" -->

##### 课堂编码: 任务清单（struct 版）

---

==现场演示==: 补全 `tasklist.c`。任务必须存放在 `struct task tasks[MAX_TASKS]` 中；不得用多个并行数组替代。

<div style="display:flex;align-items:flex-start;gap:28px;">

<div style="flex:1.15;font-size:0.62em;">

**必做**

1. `find_task`: 按编号查找, 返回数组下标; 找不到返回 -1.
2. `add_task`: 先判重、再判满, 然后读入 id、title、priority, 新任务 `done = 0`, `num_tasks++`.

**进阶**

3. `search_task`: 读编号, 找到则打印标题、优先级和状态, 否则输出 `Task not found.`
4. `complete_task`: 读编号, 找到则 `done = 1`, 否则输出 `Task not found.`

**挑战**

5. `print_tasks`: 打印表头, 再逐行打印每个任务的编号、标题、优先级、状态.

</div>

<div style="flex:1;font-size:0.6em;">

样例操作序列:

```C
a 1 复习指针 2
s 1
c 1
p
q
```

<span class="blue">:fa-lightbulb-o:</span> 先完成必做的两个函数; 进阶/挑战按时间选做。添加前先调用 `find_task` 判重, 再检查 `num_tasks == MAX_TASKS`.

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/tasklist.c" style="display:inline-block;margin-top:8px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 tasklist.c</a>

</div>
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


