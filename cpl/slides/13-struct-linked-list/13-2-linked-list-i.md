---
password: "***REMOVED***"
---

<!-- slide data-notes="" -->

<div class="bottom20"></div>

# 智能程序设计（C语言）

<hr class="width50 center">

## 链表（一）· 结点、建表与基本操作

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)


<!-- slide data-notes="" -->

##### 提纲

---

- 为什么链表

- 结点类型与创建结点、`->` 运算符

- 在 main 中表示链表：一个头指针

- 头插/尾插、搜索、删除与有序链表

- 课堂编码与小测

---


<!-- slide data-notes="" -->

##### 为什么链表

---

数组有两个局限: 大小==定死== (要么浪费、要么不够); 中间插入/删除要==搬移==整段元素

链表: 一串==结点==用指针串起来, 每个结点存数据 + ==指向下一个结点的指针==:

<div style="text-align:center;">
  <img src="figs/16-5.png" width=470px>
</div>

- 优点: 按需==逐个创建==, 插入、删除只需改指针; 最后结点的 next 是 `NULL` (空指针)

- 代价: 没有随机访问——找第 k 个元素必须==从头走 k 步==

---


<!-- slide data-notes="" -->


##### 声明结点类型

---

<style>.node-decl pre{font-size:18px;line-height:1.2;padding:0.5em 1em;}.node-decl pre code{max-height:none;padding:2px 4px;}</style>

<div class="node-decl">

建链表, 先要有表示单个结点的结构体。

结点结构体: 数据 (本例是整数) + 指向下一个结点的指针: 
```C{.line-numbers}
struct node {
  int value;          /* data stored in the node  */
  struct node *next;  /* pointer to the next node */
};
```

`node` 必须是结构标记, 而不是 `typedef` 名称, 否则将无法声明 `next` 的类型。


还需要一个始终指向==第一个结点==的变量: 

`struct node *first = NULL;`

将 `first` 设置为 `NULL` 表示链表最初为空。

</div>

---


<!-- slide data-notes="" -->

##### 创建结点：分配、检查、存数据、置空

---

<div style="font-size:0.64em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
构建链表 = 逐个创建结点，再逐个挂上去。先完成单个结点的创建：分配内存 → 检查 → 存数据 → <code>next</code> 置空。
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:8px;">

<div style="flex:1.08;min-width:0;">

<div class="col-label">在 main 中创建结点</div>

```C
struct node *new_node;

new_node = malloc(sizeof(struct node));   /* ① 分配 */
if (new_node == NULL) {                   /* ② 检查 */
    printf("内存不足\n");
    return 1;
}

(*new_node).value = 10;                   /* ③ 存数据 */
(*new_node).next = NULL;                  /* ④ 先置空 */
```

<div style="margin-top:6px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b><code>(*new_node).value</code> 的括号不能省：</b><code>.</code> 的优先级高于 <code>*</code>；下一页用 <code>-&gt;</code> 简化写法。
</div>

</div>

<div style="flex:0.92;min-width:0;text-align:center;">

<div class="col-label" style="text-align:left;">① 分配后</div>
<img src="figs/16-6.png" style="width:82%;max-width:353px;">

<div class="col-label" style="text-align:left;margin-top:4px;">③ 存数据后</div>
<img src="figs/16-7.png" style="width:82%;max-width:353px;">

<div style="margin-top:6px;padding:4px 8px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;text-align:left;">
<code>malloc</code> 只给空间，里面是随机值；不检查 <code>NULL</code>，失败时解引用会崩溃；<code>next = NULL</code> 表示“后面还没有结点”。
</div>

</div>

</div>

<div style="margin-top:7px;padding:5px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>注意:</b> 现在这个结点还是“孤立”的，不属于任何链表；下一页学习 <code>-&gt;</code>，再下一页把它挂到链表上。
</div>

</div>

<!-- slide data-notes="" -->


##### `->` 运算符

---

<div style="font-size:0.85em;line-height:1.5;">

为了便于使用指针访问结构体的成员, C 提供了名为==右箭头选择 (`->`)== 的运算符: `new_node->value = 10;` 来代替 `(*new_node).value = 10;`

`->` 运算符产生一个左值, 可以在任何允许普通变量的地方使用它。scanf 调用中的示例: `scanf("%d", &new_node->value);`——`&` 运算符仍然是必需的, 即使 new_node 是一个指针。

</div>

---


<!-- slide data-notes="" -->

##### 链表在 main 中怎么表示、怎么用

---

<div style="font-size:0.64em;line-height:1.45;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
链表没有专门的“链表类型”：在 main 中它就是<b>一个头指针</b>，指向第一个结点；空链表用 <code>NULL</code> 表示。
<div style="margin-top:5px;font-family:Menlo,monospace;"><code>struct node *first = NULL;   /* 空链表 */</code></div>
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:9px;">

<div style="flex:1.05;min-width:0;">

<div class="col-label">从空链表到第一个结点</div>

```C
struct node *first = NULL;        /* ① 空链表 */

struct node *new_node = malloc(sizeof(struct node));
new_node->value = 10;             /* ② 建结点、存数据 */
new_node->next = first;           /* ③ 接到链表头 */
first = new_node;                 /* ④ 更新头指针 */
```

<div style="margin-top:6px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>链表的唯一入口是 <code>first</code>：</b>所有操作都从它出发；丢了 <code>first</code>，整条链表就找不到了。
</div>

</div>

<div style="flex:0.95;min-width:0;text-align:center;">

<svg viewBox="0 0 360 200" style="display:block;width:100%;max-width:520px;height:auto;margin:0 auto;" role="img" aria-label="从空链表插入结点">
  <defs>
    <marker id="ll-use-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="6" y="20" font-size="10" font-weight="700" fill="#586e75">空链表</text>
    <text x="6" y="45" font-size="9" fill="#859900">first</text>
    <text x="52" y="45" font-size="10" fill="#93a1a1">= NULL</text>

    <text x="6" y="92" font-size="10" font-weight="700" fill="#586e75">插入 10</text>
    <text x="6" y="117" font-size="9" fill="#859900">first</text>
    <line x1="38" y1="113" x2="66" y2="113" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-use-arrow)"/>
    <rect x="70" y="99" width="52" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="96" y="118" font-size="12" fill="#073642" text-anchor="middle">10</text>
    <line x1="122" y1="113" x2="146" y2="113" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-use-arrow)"/>
    <text x="150" y="117" font-size="9" fill="#93a1a1">NULL</text>

    <text x="6" y="164" font-size="10" font-weight="700" fill="#586e75">再头插 20</text>
    <text x="6" y="189" font-size="9" fill="#859900">first</text>
    <line x1="38" y1="185" x2="66" y2="185" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-use-arrow)"/>
    <rect x="70" y="171" width="52" height="28" rx="4" fill="#dceaf5" stroke="#268bd2" stroke-width="2"/>
    <text x="96" y="190" font-size="12" fill="#073642" text-anchor="middle">20</text>
    <line x1="122" y1="185" x2="146" y2="185" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-use-arrow)"/>
    <rect x="150" y="171" width="52" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="176" y="190" font-size="12" fill="#073642" text-anchor="middle">10</text>
    <line x1="202" y1="185" x2="226" y2="185" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-use-arrow)"/>
    <text x="230" y="189" font-size="9" fill="#93a1a1">NULL</text>
  </g>
</svg>

</div>

</div>

<div style="margin-top:8px;padding:5px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>注意:</b> 链表不是“一个 <code>struct node</code> 变量”；<code>struct node</code> 只是其中一个结点。整条链表靠头指针 <code>first</code> 串起来。
</div>

</div>

<!-- slide data-notes="" -->

##### 链表的开头插入一个结点

---

<div style="font-size:0.62em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
链表可以在任何位置插入；从<b>开头</b>插入最容易，只要改两个指针。
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:8px;">

<div style="flex:1.05;min-width:0;">

<div class="col-label">头插两步（顺序不能交换）</div>

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;font-family:Menlo,monospace;">
① <code>new_node-&gt;next = first;</code><br>
② <code>first = new_node;</code>
</div>

<div style="margin-top:7px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>先做 ② 会怎样？</b> <code>first</code> 先指向新结点，旧的头结点就找不到了；①里的 <code>first</code> 已经不是原来的链表头。
</div>

<div style="margin-top:7px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>封装成函数：</b><code>first = insert_front(first, 30);</code><br>
函数返回新的头指针；main 必须重新赋值，否则 <code>first</code> 仍指向旧的头结点。
</div>

</div>

<div style="flex:0.95;min-width:0;text-align:center;">

<svg viewBox="0 0 440 232" style="display:block;width:100%;max-width:560px;height:auto;margin:0 auto;" role="img" aria-label="头插法：插入前后">
  <defs>
    <marker id="ll-insert-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
    <marker id="ll-insert-red" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#dc322f"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">

    <text x="6" y="18" font-size="11" font-weight="700" fill="#586e75">插入前</text>

    <text x="6" y="43" font-size="9" fill="#859900">first</text>
    <line x1="36" y1="40" x2="64" y2="40" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-insert-arrow)"/>

    <rect x="68" y="26" width="58" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="97" y="45" font-size="12" fill="#073642" text-anchor="middle">10</text>
    <line x1="126" y1="40" x2="162" y2="40" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-insert-arrow)"/>
    <rect x="166" y="26" width="58" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="195" y="45" font-size="12" fill="#073642" text-anchor="middle">20</text>
    <line x1="224" y1="40" x2="246" y2="40" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-insert-arrow)"/>
    <text x="250" y="44" font-size="9" fill="#93a1a1">NULL</text>

    <text x="166" y="96" font-size="9" fill="#dc322f">new_node</text>
    <rect x="166" y="104" width="58" height="28" rx="4" fill="#dceaf5" stroke="#268bd2" stroke-width="2"/>
    <text x="195" y="123" font-size="12" fill="#073642" text-anchor="middle">30</text>
    <line x1="166" y1="118" x2="120" y2="48" stroke="#dc322f" stroke-width="1.4" stroke-dasharray="4 3" marker-end="url(#ll-insert-red)"/>
    <text x="34" y="84" font-size="8.5" fill="#dc322f">① new_node-&gt;next = first</text>

    <text x="6" y="176" font-size="11" font-weight="700" fill="#586e75">插入后</text>

    <text x="6" y="201" font-size="9" fill="#859900">first</text>
    <line x1="36" y1="198" x2="64" y2="198" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-insert-arrow)"/>

    <rect x="68" y="184" width="58" height="28" rx="4" fill="#dceaf5" stroke="#268bd2" stroke-width="2"/>
    <text x="97" y="203" font-size="12" fill="#073642" text-anchor="middle">30</text>
    <line x1="126" y1="198" x2="162" y2="198" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-insert-arrow)"/>
    <rect x="166" y="184" width="58" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="195" y="203" font-size="12" fill="#073642" text-anchor="middle">10</text>
    <line x1="224" y1="198" x2="260" y2="198" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-insert-arrow)"/>
    <rect x="264" y="184" width="58" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="293" y="203" font-size="12" fill="#073642" text-anchor="middle">20</text>
    <line x1="322" y1="198" x2="344" y2="198" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-insert-arrow)"/>
    <text x="348" y="202" font-size="9" fill="#93a1a1">NULL</text>

    <text x="238" y="166" font-size="8.5" fill="#268bd2">② first = new_node</text>
  </g>
</svg>

</div>

</div>

<div style="margin-top:8px;padding:5px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>重点:</b> 即使链表为空，这两条语句也有效——<code>first</code> 为 <code>NULL</code> 时，新结点的 <code>next</code> 变成 <code>NULL</code>，它自然成为唯一的结点。
</div>

</div>

<!-- slide data-notes="" -->

##### 在链表末尾插入结点（尾插）

---

<div class="tail-insert" style="font-size:0.6em;line-height:1.4;text-align:left;">

<style>.tail-insert pre code{font-size:14px!important;line-height:1.25!important;}</style>

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
头插只改两个指针；<b>尾插</b>要先走到最后一个结点，再把新结点接上。
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:8px;">

<div style="flex:1.12;min-width:0;">

<div class="col-label">append: 尾插函数</div>

```C
struct node *append(struct node *list, int n)
{
    struct node *new_node = malloc(sizeof(struct node));
    if (new_node == NULL) return list;   /* 分配失败 */

    new_node->value = n;
    new_node->next = NULL;               /* 新结点是尾 */

    if (list == NULL) return new_node;   /* 空链表: 新结点就是头 */

    struct node *p = list;
    while (p->next != NULL)              /* 找最后一个结点 */
        p = p->next;
    p->next = new_node;                  /* 接在旧尾后面 */
    return list;                         /* 头指针不变 */
}
```

</div>

<div style="flex:0.88;min-width:0;text-align:center;">

<svg viewBox="0 0 400 210" style="display:block;width:100%;max-width:430px;height:auto;margin:0 auto;" role="img" aria-label="尾插：找到最后一个结点再接上">
  <defs>
    <marker id="ll-tail-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
    <marker id="ll-tail-red" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#dc322f"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">

    <text x="6" y="18" font-size="11" font-weight="700" fill="#586e75">插入前</text>
    <text x="6" y="43" font-size="9" fill="#859900">list</text>
    <line x1="36" y1="40" x2="64" y2="40" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-tail-arrow)"/>

    <rect x="68" y="26" width="54" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="95" y="45" font-size="12" fill="#073642" text-anchor="middle">10</text>
    <line x1="122" y1="40" x2="158" y2="40" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-tail-arrow)"/>
    <rect x="162" y="26" width="54" height="28" rx="4" fill="#fdf6e3" stroke="#dc322f" stroke-width="2"/>
    <text x="189" y="45" font-size="12" fill="#073642" text-anchor="middle">20</text>
    <line x1="216" y1="40" x2="238" y2="40" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-tail-arrow)"/>
    <text x="242" y="44" font-size="9" fill="#93a1a1">NULL</text>
    <text x="189" y="68" font-size="8.5" fill="#dc322f" text-anchor="middle">p (尾结点)</text>

    <text x="162" y="105" font-size="9" fill="#dc322f">new_node</text>
    <rect x="162" y="113" width="54" height="28" rx="4" fill="#dceaf5" stroke="#268bd2" stroke-width="2"/>
    <text x="189" y="132" font-size="12" fill="#073642" text-anchor="middle">30</text>
    <line x1="216" y1="127" x2="250" y2="127" stroke="#dc322f" stroke-width="1.4" stroke-dasharray="4 3" marker-end="url(#ll-tail-red)"/>
    <text x="254" y="131" font-size="9" fill="#dc322f">NULL</text>

    <text x="6" y="172" font-size="11" font-weight="700" fill="#586e75">插入后</text>
    <text x="6" y="197" font-size="9" fill="#859900">list</text>
    <line x1="36" y1="194" x2="64" y2="194" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-tail-arrow)"/>

    <rect x="68" y="180" width="54" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="95" y="199" font-size="12" fill="#073642" text-anchor="middle">10</text>
    <line x1="122" y1="194" x2="158" y2="194" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-tail-arrow)"/>
    <rect x="162" y="180" width="54" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="189" y="199" font-size="12" fill="#073642" text-anchor="middle">20</text>
    <line x1="216" y1="194" x2="252" y2="194" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-tail-arrow)"/>
    <rect x="256" y="180" width="54" height="28" rx="4" fill="#dceaf5" stroke="#268bd2" stroke-width="2"/>
    <text x="283" y="199" font-size="12" fill="#073642" text-anchor="middle">30</text>
    <line x1="310" y1="194" x2="332" y2="194" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-tail-arrow)"/>
    <text x="336" y="198" font-size="9" fill="#93a1a1">NULL</text>
    <text x="212" y="166" font-size="8.5" fill="#268bd2">p-&gt;next = new_node</text>
  </g>
</svg>

</div>

</div>

<div style="margin-top:7px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>要点:</b> 空链表要单独处理（新结点直接成为头）；尾插要遍历找尾，O(n)；头插 O(1)；除空链表外，头指针不变。
</div>

</div>

<!-- slide data-notes="" -->

##### 课堂编码: 建表

---

==现场演示==

1. 建两个结点 (value = 10 和 20), 用==头插法==连成链表, 打印每个结点的 value

2. 变体: 再建一个结点 (value = 30), 接到链表==末尾== (先找到最后结点)

<span class="blue">:fa-lightbulb-o:</span> 提示: 头插只要两条语句 (`new_node->next = first; first = new_node;`); 尾插要==先找尾==再改两个指针

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/skeleton.c" style="display:inline-block;margin-top:8px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 skeleton.c</a>

---


<!-- slide data-notes="" -->


##### 搜索链表

---

问题: 在链表中搜索整数 n——找到则返回指向该结点的指针, 否则返回空指针.

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.3;font-size:0.6em;">

```C
struct node *search_list(struct node *list, int n)
{
 for (struct node *p = list; p != NULL; p = p->next)
   if (p->value == n)
     return p;
 return NULL;
}
```

```C
struct node *search_list(struct node *list, int n)
{
 for (; list != NULL; list = list->next)
   if (list->value == n)
     return list;
 return NULL; 
}
```

</div>

<div style="flex:1;font-size:0.6em;">

虽然while循环也可以搜索链表, 但for语句通常是首选. 

访问链表中结点的循环, 使用指针变量p来跟踪"当前"结点:

该函数的初始版本:

还有很多其他的方法来编写search_list. 

一种替代方法是消除变量p, 用list本身来跟踪当前结点:

由于list是原始链表指针的副本, 因此在函数中更改它没有损害.

</div>

</div>

<!-- slide data-notes="" -->

##### 从链表中删除结点：三步

---

<div class="del-steps" style="font-size:0.62em;line-height:1.4;text-align:left;">

<style>.del-steps pre code{font-size:14px!important;line-height:1.25!important;}</style>

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
删除 = 找到 <code>cur</code> 和 <code>prev</code> → 绕过 <code>cur</code> → <code>free(cur)</code>。难点是第 1 步：还要记住前一个结点。
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:8px;">

<div style="flex:1.12;min-width:0;">

<div class="col-label">① 找 cur / prev</div>

```C
for (cur = list, prev = NULL;
     cur != NULL && cur->value != n;
     prev = cur, cur = cur->next)
  ;
```

<div style="font-size:0.92em;color:#586e75;margin-top:2px;">循环结束时：找到 → <code>cur</code> 指向目标，<code>prev</code> 指向前一个；没找到 → <code>cur == NULL</code>。</div>

<div class="col-label" style="margin-top:6px;">② 绕过 + ③ free</div>

```C
if (cur == NULL) return list;          /* 没找到 */
if (prev == NULL) list = cur->next;    /* 删的是头结点 */
else prev->next = cur->next;           /* 先让 prev 绕过 cur */
free(cur);                             /* 再回收 */
```

</div>

<div style="flex:0.88;min-width:0;text-align:center;">

<svg viewBox="0 0 400 200" style="display:block;width:100%;max-width:430px;height:auto;margin:0 auto;" role="img" aria-label="删除结点：prev 绕过 cur">
  <defs>
    <marker id="ll-del-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">

    <text x="6" y="18" font-size="11" font-weight="700" fill="#586e75">删除前</text>
    <text x="6" y="43" font-size="9" fill="#859900">list</text>
    <line x1="36" y1="40" x2="64" y2="40" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-del-arrow)"/>

    <rect x="68" y="26" width="54" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="95" y="45" font-size="12" fill="#073642" text-anchor="middle">10</text>
    <line x1="122" y1="40" x2="158" y2="40" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-del-arrow)"/>
    <rect x="162" y="26" width="54" height="28" rx="4" fill="#fdf6e3" stroke="#dc322f" stroke-width="2"/>
    <text x="189" y="45" font-size="12" fill="#073642" text-anchor="middle">20</text>
    <line x1="216" y1="40" x2="252" y2="40" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-del-arrow)"/>
    <rect x="256" y="26" width="54" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="283" y="45" font-size="12" fill="#073642" text-anchor="middle">30</text>
    <line x1="310" y1="40" x2="332" y2="40" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-del-arrow)"/>
    <text x="336" y="44" font-size="9" fill="#93a1a1">NULL</text>

    <text x="95" y="68" font-size="8.5" fill="#859900" text-anchor="middle">prev</text>
    <text x="189" y="68" font-size="8.5" fill="#dc322f" text-anchor="middle">cur</text>

    <text x="6" y="118" font-size="11" font-weight="700" fill="#586e75">删除后</text>
    <text x="6" y="143" font-size="9" fill="#859900">list</text>
    <line x1="36" y1="140" x2="64" y2="140" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-del-arrow)"/>

    <rect x="68" y="126" width="54" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="95" y="145" font-size="12" fill="#073642" text-anchor="middle">10</text>
    <line x1="122" y1="140" x2="158" y2="140" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-del-arrow)"/>
    <rect x="162" y="126" width="54" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="189" y="145" font-size="12" fill="#073642" text-anchor="middle">30</text>
    <line x1="216" y1="140" x2="238" y2="140" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-del-arrow)"/>
    <text x="242" y="144" font-size="9" fill="#93a1a1">NULL</text>

    <text x="212" y="118" font-size="8.5" fill="#268bd2">prev-&gt;next = cur-&gt;next</text>

    <rect x="162" y="166" width="54" height="26" rx="4" fill="#f2f4f0" stroke="#dc322f" stroke-width="1.2" stroke-dasharray="4 3"/>
    <text x="189" y="184" font-size="10" fill="#dc322f" text-anchor="middle">20</text>
    <text x="230" y="184" font-size="8.5" fill="#dc322f">free(cur)</text>
  </g>
</svg>

</div>

</div>

<div style="margin-top:7px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>两个易错点:</b> 删除头结点时 <code>prev == NULL</code>，必须更新头指针；<code>free(cur)</code> 之后不能再访问 <code>cur-&gt;next</code>。
</div>

</div>

<!-- slide data-notes="" -->

##### 从链表中删除结点 (续)

---

<div style="display:flex;align-items:flex-start;gap:20px;" class="split-rule">

<div style="flex:1.25;font-size:0.64em;">

<div class="col-label">代码</div>


把前面的循环与第 2、3 步合起来, 得到完整的删除函数:

```C
struct node *delete_node(struct node *list, int n)
{
  struct node *cur, *prev;
  for (cur = list, prev = NULL;
      cur != NULL && cur->value != n;
      prev = cur, cur = cur->next)
    ;
  if (cur == NULL) return list;              /* n 不在链表中 */
  if (prev == NULL) list = cur->next;        /* 删的是头结点 */
  else prev->next = cur->next;               /* 绕过 cur */
  free(cur);                                 /* 回收内存 */
  return list;
}
```

</div>

<div style="flex:1;font-size:0.6em;">

<div class="col-label">要点</div>


- 删除头结点要==更新头指针==; free 之后 cur 不能再解引用

- 删除操作只改变==指针==, 不移动结点; 查找是 O(n), 删除本身 O(1)

<div class="top-2" style="text-align:center;">假设链表如下并且 n 为 20; 执行完 `cur = list, prev = NULL` 后:</div>

<div style="text-align:center;">
  <img src="figs/16-11-1.png" width=380px>
  <img src="figs/16-11-2.png" width=380px>
</div>

</div>

</div>

<!-- slide data-notes="" -->


##### 有序链表

---

<div style="font-size:0.8em;">

- 结点按数据排序的链表称为==有序链表==.

- 插入更难: 新结点并不总是放在链表的开头.

- 搜索更快: 到达期望结点应该出现的位置后即可停止查找.

</div>

<svg viewBox="0 0 400 175" style="display:block;width:660px;max-width:100%;height:auto;flex-shrink:0;margin:0 auto;" role="img" aria-label="有序链表插入 25">
  <defs>
    <marker id="ll-order-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="8" y="18" font-size="11" fill="#586e75">有序链表: 找到第一个比 25 大的结点</text>
    <text x="8" y="48" font-size="9" fill="#859900">list</text>
    <line x1="34" y1="44" x2="48" y2="44" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-order-arrow)"/>

    <rect x="50" y="42" width="64" height="32" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="82" y="63" font-size="13" fill="#073642" text-anchor="middle">10</text>
    <rect x="150" y="42" width="64" height="32" rx="4" fill="#fdf6e3" stroke="#268bd2" stroke-width="2"/>
    <text x="182" y="63" font-size="13" fill="#073642" text-anchor="middle">20</text>
    <rect x="270" y="42" width="64" height="32" rx="4" fill="#fdf6e3" stroke="#dc322f" stroke-width="2"/>
    <text x="302" y="63" font-size="13" fill="#073642" text-anchor="middle">30</text>

    <line x1="114" y1="58" x2="148" y2="58" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-order-arrow)"/>
    <line x1="214" y1="58" x2="268" y2="58" stroke="#93a1a1" stroke-width="1.3" stroke-dasharray="4 3"/>
    <text x="240" y="63" font-size="12" fill="#dc322f" text-anchor="middle">×</text>
    <line x1="334" y1="58" x2="350" y2="58" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-order-arrow)"/>
    <text x="354" y="62" font-size="9" fill="#93a1a1">NULL</text>

    <text x="182" y="34" font-size="8.5" fill="#268bd2" text-anchor="middle">prev</text>
    <text x="302" y="34" font-size="8.5" fill="#dc322f" text-anchor="middle">cur</text>

    <rect x="190" y="108" width="64" height="32" rx="4" fill="#dceaf5" stroke="#268bd2" stroke-width="2"/>
    <text x="222" y="129" font-size="13" fill="#073642" text-anchor="middle">25</text>
    <text x="222" y="154" font-size="8.5" fill="#268bd2" text-anchor="middle">new_node</text>

    <line x1="200" y1="74" x2="212" y2="106" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-order-arrow)"/>
    <line x1="254" y1="124" x2="282" y2="76" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-order-arrow)"/>

    <text x="8" y="170" font-size="9" fill="#586e75">new_node-&gt;next = cur; prev-&gt;next = new_node</text>
  </g>
</svg>

插入时==先接后断==: 先让 `new_node->next = cur`, 再让 `prev->next = new_node`; 顺序反过来会先丢掉 cur 之后的链表.

---


<!-- slide data-notes="" -->

##### 课堂编码: 遍历与删除

---

==现场演示==

本讲任务继续使用同一份 `skeleton.c`, 按注释分组, 只写函数体.

1. 写 `void print_list(struct node *list)`: 从头到尾打印每个结点的 value

2. 写 `struct node *remove_all(struct node *list, int n)`: 删除链表中==所有==值为 n 的结点 (删除头结点要更新头指针!)

<span class="blue">:fa-lightbulb-o:</span> 提示: 先想清楚 ==prev 和 cur 两个指针==怎么配合; 删除头结点时直接返回新的头指针

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/skeleton.c" style="display:inline-block;margin-top:8px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 skeleton.c</a>

---


<!-- slide data-notes="" -->

##### 课堂小测

---

1. 概念: 链表的一个 "结点" 至少包含哪两部分？空链表的头指针是什么值？

2. 概念: 删除一个结点分哪三步？删除头结点时要特别注意什么？

3. 阅读: `search_list` 在空链表上调用会返回什么？循环结束的条件是什么？

4. 纠错: `free(cur)` 之后又访问 `cur->next` 会怎样？正确做法是什么？

---


<!-- slide data-notes="" -->

#####

---

<div class="bottom20"></div>

<hr class="width50 center">

## 未完待续

---

