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

## 结构体进阶：枚举、联合与内存布局

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)



<!-- slide data-notes="" -->

##### 提纲

---

<div style="font-size:0.95em;line-height:1.55;text-align:left;margin-left:1.4rem;">

- 枚举: 命名若干常数

- 枚举的声明、取值与整数本质

- const struct: 只读访问

- 结构体作为参数和返回值

- 嵌套结构体与结构体数组

- 维护运动员名单程序与课堂编码

- union（联合）与 int/char[4] 示例

- 课堂小测

</div>

<!-- slide data-notes="" -->

##### 枚举: 给“少量取值”起名字

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.7em;line-height:1.5;text-align:left;">

<div style="flex:1.05;">

<div class="col-label">直接写字符码</div>

```C
char s;
s = 'F';   /* 'F' 代表 football？ */
```

<div class="col-label" style="margin-top:8px;">用宏命名</div>

```C
#define TENNIS     'T'
#define FOOTBALL   'F'
#define SWIMMING   'S'
#define SKIING     'K'
#define BASKETBALL 'B'
```

</div>

<div style="flex:0.95;">

<div style="padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>问题:</b><br>
- 看不出 <code>s</code> 只有 5 种取值<br>
- <code>'F'</code> 的含义不明确<br>
- 宏没有类型，调试器里也看不到名字
</div>

<div style="margin-top:8px;padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>枚举:</b> 把可能的值列出来，并给每个值一个名字.
</div>

```C
enum sport {
  TENNIS='T', FOOTBALL='F', SWIMMING='S',
  SKIING='K', BASKETBALL='B'
};
enum sport s = FOOTBALL;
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
enum sport {
  TENNIS='T', FOOTBALL='F', SWIMMING='S',
  SKIING='K', BASKETBALL='B'
};
enum sport s1, s2;

typedef enum {
  TENNIS='T', FOOTBALL='F', SWIMMING='S',
  SKIING='K', BASKETBALL='B'
} Sport;
Sport s3, s4;
```

<div class="col-label" style="margin-top:8px;">默认值 / 显式值</div>

```C
enum EGA {BLACK, LT_GRAY=7, DK_GRAY, WHITE=15};
```

</div>

<div style="flex:0.9;">

- 枚举常量默认从 0 开始，依次加 1
- 可以显式指定任意整数，也可以重复
- 未指定时，比前一个常量值大 1
- <code>sport</code> 里的 <code>'T'/'F'/...</code> 是字符常量，本身就是整数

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
enum sport {TENNIS='T', FOOTBALL='F',
            SWIMMING='S'} s;

i = FOOTBALL;   /* i = 'F' = 70 */
s = 'T';        /* s = TENNIS */
i = s + 2;      /* i = 86 */
```

</div>

<div style="flex:0.95;">

- 枚举常量可以和普通整数混用
- <code>s</code> 在内存里仍是整型
- 枚举提供“名字”，**不提供额外的类型检查**
- 枚举值不连续时，不要用 <code>s++</code> 当“下一个”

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
枚举常量在内存里是整数；直接 <code>printf("%c", FOOTBALL)</code> 只会打印 F。要打印名字，需要显式映射。
</div>

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:10px;">

<div style="flex:1.15;">

```C
enum sport { TENNIS='T', FOOTBALL='F',
             SWIMMING='S', SKIING='K',
             BASKETBALL='B' };

const char *sport_name(enum sport s)
{
    switch (s) {
    case TENNIS:     return "TENNIS";
    case FOOTBALL:   return "FOOTBALL";
    case SWIMMING:   return "SWIMMING";
    case SKIING:     return "SKIING";
    case BASKETBALL: return "BASKETBALL";
    }
    return "UNKNOWN";
}
```

</div>

<div style="flex:0.85;">

<div class="col-label">运行结果</div>

```text
T -> TENNIS
F -> FOOTBALL
S -> SWIMMING
K -> SKIING
B -> BASKETBALL
```

```C
enum sport all[] = {TENNIS, FOOTBALL,
  SWIMMING, SKIING, BASKETBALL};
for (int i = 0; i < 5; i++)
  printf("%c -> %s\n", all[i],
         sport_name(all[i]));
```

</div>

</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/11-struct/code/struct-linked/enum-demo.c" style="display:inline-block;margin-top:6px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 enum-demo.c</a>

</div>

---

<!-- slide data-notes="" -->

##### const struct: 只读访问

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.68em;line-height:1.5;text-align:left;">

<div style="flex:1.1;">

```C
void print_player(const struct player *p)
{
  printf("%s %d %c %c %s %d\n",
         p->name, p->age, p->gender,
         p->sport, p->nation, p->score);
  /* p->score = 3;   编译错误: 不能通过 p 修改 */
}

const struct player fixed =
  {"C罗", 41, 'M', 'F', "葡萄牙", 900};
```

</div>

<div style="flex:0.9;">

- <code>const struct player *p</code>：不能通过 <code>p</code> 修改成员，也避免复制整个结构体
- <code>const struct player fixed</code>：初始化后成员只读
- 读 <code>p-&gt;name</code> 可以；写 <code>p-&gt;score</code> 编译错误
- <code>const</code> 是编译器检查，不是“编译期常量”

<div style="margin-top:8px;padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
结构体作为参数时，<code>const struct player *</code> 比按值传参更省复制，也表达“只读”.
</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 结构体作为参数和返回值

---

<div class="params-player" style="display:flex;align-items:flex-start;gap:24px;font-size:0.64em;line-height:1.45;text-align:left;">

<style>.params-player pre code{font-size:16px!important;line-height:1.3!important;max-height:none!important;overflow:visible!important;}</style>

<div style="flex:1.15;">

```C
void print_player(struct player a)
{
  printf("%s %d %d\n", a.name, a.age, a.score);
}

struct player build_player(const char *name, int age,
                             char gender, char sport,
                             const char *nation, int score)
{
  struct player a;
  strcpy(a.name, name);
  a.age = age;
  a.gender = gender;
  a.sport = sport;
  strcpy(a.nation, nation);
  a.score = score;
  return a;
}
```

</div>

<div style="flex:0.85;">

- 结构体可以按值传参，也可以按值返回
- 传参/返回时会复制整个结构体
- 结构体很大时，复制开销大
- 可以改用“指向结构体的指针”避免复制；成员访问改用 <code>-&gt;</code>

<div style="margin-top:8px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<code>p-&gt;name</code> 等价于 <code>(*p).name</code>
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

##### 结构体数组: 运动员名单

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.7em;line-height:1.5;text-align:left;">

<div style="flex:1.05;">

```C
struct player players[100];
```

- <code>players[i]</code> 是第 i 个运动员
- <code>players[i].name</code> 访问姓名
- <code>players[i].sport</code> 访问运动类型
- <code>players[i].name[0]</code> 访问姓名中的字符
- <code>print_player(players[i])</code> 把运动员传给函数

</div>

<div style="flex:0.95;">

<div style="padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
结构体数组把“多个对象”组织成一张表；用下标选中对象，再用 <code>.</code> 选中字段.
</div>

<div style="margin-top:8px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
这也是后面“运动员名单”程序的数据结构基础.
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
- C99 指定初始化：<code>{[0].name = "C罗", [0].score = 900}</code>

</div>

</div>

---
<!-- slide data-notes="" -->

##### 程序: 维护运动员名单

---

<div style="display:flex;align-items:flex-start;gap:24px;font-size:0.68em;line-height:1.45;text-align:left;">

<div style="flex:1.05;">

```text
Enter operation code: a
Enter player name: C罗
Enter age: 41
Enter gender (M/F): M
Enter sport (T/F/S/K/B): F
Enter nation: 葡萄牙
Enter score: 900

Enter operation code: p
Name   Age Gender Sport Nation   Score
C罗    41  M      F     葡萄牙   900
```

</div>

<div style="flex:0.95;">

- 运动员存放在 <code>struct player players[]</code> 中
- <code>num_players</code> 跟踪当前人数
- 支持添加、搜索、更新积分、打印
- 主循环读操作码，<code>switch</code> 分发到各函数

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/11-struct/code/struct-linked/playerlist.c" style="display:inline-block;margin-top:8px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 playerlist.c</a>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 课堂编码: 运动员名单（struct 版）

---

<div style="font-size:0.7em;line-height:1.45;text-align:left;">

==任务==: 补全 <code>playerlist.c</code>，运动员必须存放在 <code>struct player players[MAX_PLAYERS]</code> 中；不得用多个并行数组替代.

<div style="display:flex;align-items:flex-start;gap:24px;margin-top:10px;">

<div style="flex:1.05;">

<b>必做</b>

1. <code>find_player</code>: 按姓名查找，返回下标；找不到返回 <code>-1</code>.<br>
2. <code>add_player</code>: 先判重、再判满，读入姓名/年龄/性别/运动类型/国籍/积分，<code>num_players++</code>.

<div style="margin-top:8px;"><b>进阶 / 挑战</b></div>

3. <code>search_player</code>: 打印姓名、年龄、运动类型、国籍、积分；找不到输出 <code>Player not found.</code><br>
4. <code>update_score</code>: 找到后读入增量，更新积分.<br>
5. <code>print_players</code>: 打印表头，再逐行输出所有运动员.

</div>

<div style="flex:0.95;">

样例操作（操作码和字段按提示逐行输入）：

```text
a
C罗
41
M
F
葡萄牙
900
```

<div style="margin-top:8px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
先完成必做两个函数；添加前先 <code>find_player</code> 判重，再检查数组是否已满.
</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/11-struct/code/struct-linked/playerlist.c" style="display:inline-block;margin-top:8px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 playerlist.c</a>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 参考: 查找与搜索

---

<div id="player-ref-a" style="font-size:0.6em;line-height:1.35;text-align:left;">

<style>#player-ref-a pre code{font-size:15px!important;line-height:1.2!important;max-height:none!important;overflow:visible!important;}</style>

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
只展示函数体；结构体定义、全局数组和 <code>main</code> 已在 <code>playerlist.c</code> 中.
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:6px;">

<div style="flex:0.75;min-width:0;">

```C
int find_player(const char *name)
{
  for (int i = 0; i < num_players; i++)
    if (strcmp(players[i].name, name) == 0)
      return i;
  return -1;
}
```

</div>

<div style="flex:1.25;min-width:0;">

```C
void search_player(void)
{
  char name[NAME_LEN + 1];
  printf("Enter player name: ");
  scanf(" %25[^\n]", name);
  int i = find_player(name);
  if (i == -1) {
    printf("Player not found.\n");
    return;
  }
  printf("Name: %s\n", players[i].name);
  printf("Age: %d\n", players[i].age);
  printf("Gender: %c\n", players[i].gender);
  printf("Sport: %c\n", players[i].sport);
  printf("Nation: %s\n", players[i].nation);
  printf("Score: %d\n", players[i].score);
}
```

</div>

</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/11-struct/code/struct-linked/playerlist-impl.c" style="display:inline-block;margin-top:5px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 playerlist-impl.c</a>

</div>

---

<!-- slide data-notes="" -->

##### 参考: 添加运动员

---

<div id="player-ref-b" style="font-size:0.6em;line-height:1.35;text-align:left;">

<style>#player-ref-b pre code{font-size:14px!important;line-height:1.08!important;max-height:none!important;overflow:visible!important;}</style>

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
只展示 <code>add_player</code> 的函数体；结构体定义、全局数组和 <code>main</code> 已在 <code>playerlist.c</code> 中.
</div>

```C
void add_player(void)
{
  char name[NAME_LEN + 1];
  char nation[NATION_LEN + 1];
  int age, score;
  char gender, sport;
  printf("Enter player name: ");
  scanf(" %25[^\n]", name);
  if (find_player(name) != -1) {
    printf("Player already exists.\n");
    return;
  }
  if (num_players == MAX_PLAYERS) {
    printf("Player list is full.\n");
    return;
  }
  printf("Enter age: "); scanf("%d", &age);
  printf("Enter gender (M/F): "); scanf(" %c", &gender);
  printf("Enter sport (T/F/S/K/B): "); scanf(" %c", &sport);
  printf("Enter nation: "); scanf(" %15[^\n]", nation);
  printf("Enter score: "); scanf("%d", &score);
  strcpy(players[num_players].name, name);
  players[num_players].age = age;
  players[num_players].gender = gender;
  players[num_players].sport = sport;
  strcpy(players[num_players].nation, nation);
  players[num_players].score = score;
  num_players++;
}
```

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/11-struct/code/struct-linked/playerlist-impl.c" style="display:inline-block;margin-top:5px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 playerlist-impl.c</a>

</div>

---

<!-- slide data-notes="" -->

##### 参考: 更新积分与打印

---

<div id="player-ref-c" style="font-size:0.6em;line-height:1.35;text-align:left;">

<style>#player-ref-c pre code{font-size:15px!important;line-height:1.2!important;max-height:none!important;overflow:visible!important;}</style>

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
剩下两个函数；更新积分支持正负增量，打印按表格输出.
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:6px;">

<div style="flex:1;min-width:0;">

```C
void update_score(void)
{
  char name[NAME_LEN + 1];
  int delta;
  printf("Enter player name: ");
  scanf(" %25[^\n]", name);
  int i = find_player(name);
  if (i == -1) {
    printf("Player not found.\n");
    return;
  }
  printf("Enter score delta: ");
  scanf("%d", &delta);
  players[i].score += delta;
}
```

</div>

<div style="flex:1;min-width:0;">

```C
void print_players(void)
{
  printf("Name       Age Gender Sport Nation   Score\n");
  for (int i = 0; i < num_players; i++) {
    printf("%-10s %-3d %-6c %-5c %-8s %d\n",
           players[i].name, players[i].age,
           players[i].gender, players[i].sport,
           players[i].nation, players[i].score);
  }
}
```

</div>

</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/11-struct/code/struct-linked/playerlist-impl.c" style="display:inline-block;margin-top:5px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 playerlist-impl.c</a>

</div>

---

<!-- slide data-notes="" -->

##### union（联合）: 成员共用一块内存

---

<div class="union-concept" style="font-size:0.68em;line-height:1.45;text-align:left;">

<style>.union-concept pre code{font-size:15px!important;line-height:1.25!important;max-height:none!important;overflow:visible!important;}</style>

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>union（联合）</b>：所有成员共用同一块内存；同一时刻只有一个成员有效。写一个成员会覆盖其他成员.
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:10px;">

<div style="flex:1;min-width:0;">

<div class="col-label">一个 union</div>

```C
union value {
  int i;
  double d;
  char bytes[8];
};
```

<div style="margin-top:6px;padding:5px 8px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<code>sizeof(union value)</code> = 最大成员的大小（含对齐），不是成员大小之和；三个成员从同一地址开始.
</div>

</div>

<div style="flex:1;min-width:0;">

<table style="width:100%;border-collapse:collapse;font-size:0.92em;">
<tr><th style="padding:3px 5px;border-bottom:1px solid #d6d6c8;"></th><th style="padding:3px 5px;border-bottom:1px solid #d6d6c8;">struct</th><th style="padding:3px 5px;border-bottom:1px solid #d6d6c8;">union</th></tr>
<tr><td style="padding:3px 5px;">内存</td><td style="padding:3px 5px;">成员各占一块</td><td style="padding:3px 5px;">共用一块</td></tr>
<tr><td style="padding:3px 5px;">大小</td><td style="padding:3px 5px;">成员之和 + 对齐</td><td style="padding:3px 5px;">最大成员 + 对齐</td></tr>
<tr><td style="padding:3px 5px;">同时有效</td><td style="padding:3px 5px;">所有成员</td><td style="padding:3px 5px;">同一时刻一个</td></tr>
</table>

<div style="margin-top:8px;padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>用途:</b> 一个字段可能是 <code>int</code> 或 <code>double</code>（带标签的联合）；或按字节查看另一个成员.
</div>

</div>

</div>

<div style="margin-top:8px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
需要知道 union 的存在和“共用内存”这一点；下一页看 <code>int</code> 和 <code>char[4]</code> 的具体例子.
</div>

</div>

---

<!-- slide data-notes="" -->

##### union 例子: int 与 char[4]

---

<div class="union-example" style="font-size:0.62em;line-height:1.4;text-align:left;">

<style>.union-example pre code{font-size:15px!important;line-height:1.2!important;max-height:none!important;overflow:visible!important;}</style>

<div style="display:flex;align-items:flex-start;gap:18px;">

<div style="flex:1.05;min-width:0;">

<div class="col-label">int 和 char[4] 共用 4 字节</div>

```C
union {
    int i;
    char c[4];
} u;

u.i = 0x44434241;      /* 一个 int */
printf("%c%c%c%c\n",
       u.c[0], u.c[1], u.c[2], u.c[3]);
/* x86-64 (小端) 输出: ABCD */

u.c[0] = 'W';          /* 改一个字节 */
printf("%#x\n", u.i);  /* 0x44434257 */
```

<div style="margin-top:5px;padding:5px 8px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<code>sizeof(union ...)</code> = 最大成员的大小（含对齐）；写一个成员就覆盖其他.
</div>

</div>

<div style="flex:1.05;min-width:0;">

<div class="col-label">内存里发生了什么（x86-64，小端）</div>

<table style="width:100%;border-collapse:collapse;font-size:0.92em;">
<tr><th style="padding:2px 5px;border-bottom:1px solid #d6d6c8;">地址</th><th style="padding:2px 5px;border-bottom:1px solid #d6d6c8;">字节</th><th style="padding:2px 5px;border-bottom:1px solid #d6d6c8;">字符</th></tr>
<tr><td style="padding:2px 5px;">0x1000</td><td style="padding:2px 5px;"><code>0x41</code></td><td style="padding:2px 5px;">'A' = <code>c[0]</code></td></tr>
<tr><td style="padding:2px 5px;">0x1001</td><td style="padding:2px 5px;"><code>0x42</code></td><td style="padding:2px 5px;">'B' = <code>c[1]</code></td></tr>
<tr><td style="padding:2px 5px;">0x1002</td><td style="padding:2px 5px;"><code>0x43</code></td><td style="padding:2px 5px;">'C' = <code>c[2]</code></td></tr>
<tr><td style="padding:2px 5px;">0x1003</td><td style="padding:2px 5px;"><code>0x44</code></td><td style="padding:2px 5px;">'D' = <code>c[3]</code></td></tr>
</table>

<div style="margin-top:5px;padding:5px 8px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>怎么从字节算回 int：</b><br>
<code>i = c[3]&lt;&lt;24 | c[2]&lt;&lt;16 | c[1]&lt;&lt;8 | c[0]</code><br>
<code>= 0x44&lt;&lt;24 | 0x43&lt;&lt;16 | 0x42&lt;&lt;8 | 0x41</code><br>
<code>= 0x44434241 = 1145258561</code>
</div>

<div style="margin-top:5px;padding:4px 8px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
小端：低地址存低字节；换到大端平台，<code>c[0..3]</code> 的顺序会反过来。读“最后写入之外”的成员要小心.
</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/11-struct/code/struct-linked/union-demo.c" style="display:inline-block;margin-top:6px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 union-demo.c</a>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 课堂小测

---

1. 用结构体标记 `point` 声明含 `int x, y;` 的类型，并定义变量 `pt`；再用 typedef 定义类型名 `Point` 怎么写？

2. 已知 `struct point { int x, y; } p;`，`p.x` 中的 `.` 运算符优先级如何？`scanf("%d", &p.x)` 为什么不能写成 `scanf("%d", p.x)`？

3. 代码阅读: `struct { int x; } a, b; a.x = 1; b = a; b.x = 2;` 执行后 `a.x` 是多少？这说明结构体赋值是"复制"还是"共享"？

4. 纠错: `struct player a, b; if (a == b) ...` 错在哪里？应怎么改？

5. 概念: union 的成员在内存中如何存放？它的大小由谁决定？

---

<!-- slide data-notes="" -->

#####

---

<div class="bottom20"></div>

<hr class="width50 center">

## 未完待续

---


