---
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

##### 本讲路线图

---

<div style="font-size:0.7em;line-height:1.5;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
主线：先看全貌 → 再建结点 → 串成链表 → 查找/删除 → 有序插入。中间安排两次课堂编码。
</div>

<div style="display:flex;align-items:stretch;gap:14px;margin-top:14px;">

<div style="flex:1;padding:10px 12px;background:#f7f9fc;border:2px solid #268bd2;border-radius:8px;">
<div class="col-label">① 表示</div>
结点类型<br>
头指针 <code>head</code><br>
空链表 = <code>NULL</code>
</div>

<div style="flex:1;padding:10px 12px;background:#fdf6e3;border:2px solid #b58900;border-radius:8px;">
<div class="col-label">② 建表</div>
创建结点<br>
头插 / 尾插<br>
<b>课堂编码 1</b>
</div>

<div style="flex:1;padding:10px 12px;background:#eef4e6;border:2px solid #859900;border-radius:8px;">
<div class="col-label">③ 操作</div>
搜索 / 遍历<br>
删除 / 有序插入<br>
<b>课堂编码 2</b>
</div>

</div>

<div style="margin-top:12px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
每个编码节点都是“讲完一段、马上动手”；卡住了就回到对应的小节。
</div>

</div>

<!-- slide data-notes="" -->

##### 为什么链表

---

数组有两个局限: 大小==定死== (要么浪费、要么不够); 中间插入/删除要==搬移==整段元素

链表: 一串==结点==用指针串起来, 每个结点 = ==数据区== + ==next 指针区==:

<div style="text-align:center;margin-top:4px;">
<svg viewBox="0 0 900 120" style="display:block;width:88%;max-width:900px;height:auto;margin:0 auto;" role="img" aria-label="链表结点：数据区与 next 地址区">
  <defs>
    <marker id="ll-why-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#1a6fb5"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">

    <text x="22" y="18" font-size="16" font-weight="700" fill="#586e75">结点 @0x1000</text>
    <text x="322" y="18" font-size="17" font-weight="700" fill="#1a6fb5">结点 @0x2000</text>
    <text x="622" y="18" font-size="17" font-weight="700" fill="#1a6fb5">结点 @0x3000</text>

    <rect x="20" y="30" width="250" height="68" rx="6" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.6"/>
    <rect x="180" y="30" width="90" height="68" fill="#eaf3fa"/>
    <line x1="180" y1="30" x2="180" y2="98" stroke="#93a1a1" stroke-width="1.2"/>
    <text x="100" y="74" font-size="22" font-weight="700" fill="#073642" text-anchor="middle">10</text>
    <text x="225" y="73" font-size="17" font-weight="700" fill="#1a6fb5" text-anchor="middle">0x2000</text>

    <line x1="270" y1="64" x2="312" y2="64" stroke="#1a6fb5" stroke-width="2" marker-end="url(#ll-why-arrow)"/>

    <rect x="320" y="30" width="250" height="68" rx="6" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.6"/>
    <rect x="480" y="30" width="90" height="68" fill="#eaf3fa"/>
    <line x1="480" y1="30" x2="480" y2="98" stroke="#93a1a1" stroke-width="1.2"/>
    <text x="400" y="74" font-size="22" font-weight="700" fill="#073642" text-anchor="middle">20</text>
    <text x="525" y="73" font-size="17" font-weight="700" fill="#1a6fb5" text-anchor="middle">0x3000</text>

    <line x1="570" y1="64" x2="612" y2="64" stroke="#1a6fb5" stroke-width="2" marker-end="url(#ll-why-arrow)"/>

    <rect x="620" y="30" width="250" height="68" rx="6" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.6"/>
    <rect x="780" y="30" width="90" height="68" fill="#eaf3fa"/>
    <line x1="780" y1="30" x2="780" y2="98" stroke="#93a1a1" stroke-width="1.2"/>
    <text x="700" y="74" font-size="22" font-weight="700" fill="#073642" text-anchor="middle">30</text>
    <text x="825" y="73" font-size="17" font-weight="700" fill="#586e75" text-anchor="middle">NULL</text>
  </g>
</svg>
</div>

<div style="margin-top:5px;padding:5px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;font-size:0.82em;text-align:left;">
<b style="color:#b58900;">左宽格 = 数据区：</b>任意类型 / 大小（图中以 <code>int</code> 示意，也可以是数组、结构体……）。<br>
<b style="color:#1a6fb5;">右窄格 = next：</b>存下一个结点的地址；真实链表里数据区常是结构体（如运动员名单的 <code>name/age/sport</code>），<code>next</code> 只负责串链。
</div>

- 优点: 按需==逐个创建==, 插入、删除只需改指针

- 代价: 没有随机访问——找第 k 个元素必须==从头走 k 步==

<!-- slide data-notes="" -->

##### 声明结点类型

---

<div style="font-size:0.72em;line-height:1.5;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
链表是一串结点。先定义结点类型，再声明一个头指针来记住第一个结点。
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:10px;">

<div style="flex:1.1;min-width:0;">

<div class="col-label">结点类型</div>

```C
struct node {
    int value;            /* 数据区: 4B */
    struct node *next;    /* 指针区: 8B (64 位) */
};
```

<div style="margin-top:6px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>为什么必须写 <code>struct node *next</code>？</b><br>
<code>node</code> 是结构标记，不是 <code>typedef</code> 名；结构体还没定义完时，只能用 <code>struct node *</code> 声明自引用指针。
</div>

<div style="margin-top:6px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>64 位下:</b> <code>value</code> 4B，<code>next</code> 8B；中间通常有 4B 对齐填充，<code>sizeof(struct node) = 16B</code>（32 位下指针 4B，通常 8B）.
</div>

</div>

<div style="flex:0.9;min-width:0;">

<div class="col-label">头指针</div>

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<code>struct node *head = NULL;</code><br>
<code>head</code> 指向第一个结点；<code>NULL</code> 表示空链表。
</div>

<div style="margin-top:8px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>注意:</b> <code>struct node</code> 只是一个结点的类型；链表还需要头指针 <code>head</code> 才能找到整串结点。
</div>

<div style="margin-top:8px;font-size:0.92em;color:#586e75;">下一页：先看整条链表在 main 中怎么表示。</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/sizeof-node.c" style="display:inline-block;margin-top:8px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 sizeof-node.c</a>

</div>

</div>

</div>

<!-- slide data-notes="" -->

##### 链表在 main 中怎么表示

---

<div style="font-size:0.72em;line-height:1.45;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
链表没有专门的“链表类型”：在 main 中它就是<b>一个头指针</b>，指向第一个结点；空链表用 <code>NULL</code> 表示。
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:8px;">

<div style="flex:1;min-width:0;">

<div class="col-label">表示</div>

<div style="padding:8px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;font-family:Menlo,monospace;">
<code>struct node *head = NULL;</code>
</div>

<div style="margin-top:8px;padding:5px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>空链表:</b> <code>head == NULL</code><br>
<b>非空链表:</b> <code>head</code> 指向第一个结点，顺着 <code>next</code> 找到整串结点。
</div>

<div style="margin-top:6px;padding:5px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>唯一入口:</b> 所有操作都从 <code>head</code> 出发；丢了 <code>head</code>，整条链表就找不到了。
</div>

</div>

<div style="flex:1;min-width:0;text-align:center;">

<svg viewBox="0 0 380 200" style="display:block;width:100%;max-width:560px;height:auto;margin:0 auto;" role="img" aria-label="空链表与非空链表">
  <defs>
    <marker id="ll-main-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="6" markerHeight="6" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="6" y="24" font-size="16" font-weight="700" fill="#586e75">空链表</text>
    <text x="6" y="58" font-size="15" fill="#859900">head</text>
    <text x="72" y="58" font-size="16" fill="#93a1a1">= NULL</text>

    <text x="6" y="112" font-size="16" font-weight="700" fill="#586e75">非空链表</text>
    <text x="6" y="154" font-size="15" fill="#859900">head</text>
    <line x1="58" y1="148" x2="90" y2="148" stroke="#268bd2" stroke-width="2" marker-end="url(#ll-main-arrow)"/>
    <rect x="96" y="126" width="86" height="44" rx="6" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.6"/>
    <line x1="142" y1="126" x2="142" y2="170" stroke="#93a1a1" stroke-width="1.2"/>
    <text x="119" y="157" font-size="20" font-weight="700" fill="#073642" text-anchor="middle">10</text>
    <line x1="156" y1="148" x2="196" y2="148" stroke="#268bd2" stroke-width="2" marker-end="url(#ll-main-arrow)"/>
    <rect x="202" y="126" width="86" height="44" rx="6" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.6"/>
    <line x1="248" y1="126" x2="248" y2="170" stroke="#93a1a1" stroke-width="1.2"/>
    <text x="225" y="157" font-size="20" font-weight="700" fill="#073642" text-anchor="middle">20</text>
    <line x1="262" y1="148" x2="302" y2="148" stroke="#93a1a1" stroke-width="1.8" marker-end="url(#ll-main-arrow)"/>
    <text x="310" y="154" font-size="15" fill="#93a1a1">NULL</text>
  </g>
</svg>
<div style="margin-top:4px;font-size:0.85em;color:#586e75;">结点分两格：左 <code>value</code>，右 <code>next</code>；箭头从 next 格出发.</div>

</div>

</div>

<div style="margin-top:8px;padding:5px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
具体怎么建出这些结点、怎么插到 <code>head</code> 前面，后面几页拆开讲；下一页用内存地址看清楚 <code>head</code> 里存的是什么.
</div>

<div style="margin-top:6px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>现场编码:</b> main 中先 <code>struct node *head = NULL;</code>，再建第一个结点并让 <code>head</code> 指向它——观察头指针和第一个结点的关系.
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/create-demo.c" style="display:inline-block;margin-left:6px;padding:3px 9px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.85em;text-decoration:none;">⚡ 打开 create-demo.c</a>
</div>

</div>

---

<!-- slide data-notes="" -->

##### head 里存的是第一个结点的地址

---

<div style="font-size:0.72em;line-height:1.45;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<code>head</code> 是头指针变量：里面存的是<b>第一个结点的地址</b>（图中 <code>0x1000</code>），它指向第一个结点，也代表整条链表.
</div>

<div style="text-align:center;margin-top:6px;">
<svg viewBox="0 0 960 150" style="display:block;width:94%;max-width:940px;height:auto;margin:0 auto;" role="img" aria-label="head 存第一个结点的地址，结点带内存地址的链表">
  <defs>
    <marker id="ll-addr-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="6" markerHeight="6" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#1a6fb5"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="12" y="40" font-size="18" font-weight="700" fill="#859900">head</text>
    <rect x="10" y="56" width="110" height="68" rx="8" fill="#eaf3fa" stroke="#268bd2" stroke-width="1.8"/>
    <text x="65" y="100" font-size="20" font-weight="700" fill="#073642" text-anchor="middle">0x1000</text>
    <line x1="124" y1="90" x2="152" y2="90" stroke="#1a6fb5" stroke-width="2" marker-end="url(#ll-addr-arrow)"/>

    <text x="275" y="40" font-size="18" font-weight="700" fill="#1a6fb5" text-anchor="middle">结点 @0x1000</text>
    <rect x="160" y="56" width="230" height="68" rx="8" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.8"/>
    <rect x="280" y="56" width="110" height="68" fill="#eaf3fa"/>
    <line x1="280" y1="56" x2="280" y2="124" stroke="#93a1a1" stroke-width="1.2"/>
    <text x="220" y="101" font-size="24" font-weight="700" fill="#073642" text-anchor="middle">10</text>
    <text x="335" y="99" font-size="19" font-weight="700" fill="#1a6fb5" text-anchor="middle">0x2000</text>
    <circle cx="377" cy="90" r="3" fill="#1a6fb5"/>
    <line x1="379" y1="90" x2="418" y2="90" stroke="#1a6fb5" stroke-width="2" marker-end="url(#ll-addr-arrow)"/>

    <text x="545" y="40" font-size="18" font-weight="700" fill="#1a6fb5" text-anchor="middle">结点 @0x2000</text>
    <rect x="430" y="56" width="230" height="68" rx="8" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.8"/>
    <rect x="550" y="56" width="110" height="68" fill="#eaf3fa"/>
    <line x1="550" y1="56" x2="550" y2="124" stroke="#93a1a1" stroke-width="1.2"/>
    <text x="490" y="101" font-size="24" font-weight="700" fill="#073642" text-anchor="middle">20</text>
    <text x="605" y="99" font-size="19" font-weight="700" fill="#1a6fb5" text-anchor="middle">0x3000</text>
    <circle cx="647" cy="90" r="3" fill="#1a6fb5"/>
    <line x1="649" y1="90" x2="688" y2="90" stroke="#1a6fb5" stroke-width="2" marker-end="url(#ll-addr-arrow)"/>

    <text x="815" y="40" font-size="18" font-weight="700" fill="#1a6fb5" text-anchor="middle">结点 @0x3000</text>
    <rect x="700" y="56" width="230" height="68" rx="8" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.8"/>
    <rect x="820" y="56" width="110" height="68" fill="#eaf3fa"/>
    <line x1="820" y1="56" x2="820" y2="124" stroke="#93a1a1" stroke-width="1.2"/>
    <text x="760" y="101" font-size="24" font-weight="700" fill="#073642" text-anchor="middle">30</text>
    <text x="875" y="99" font-size="19" font-weight="700" fill="#586e75" text-anchor="middle">NULL</text>
  </g>
</svg>
</div>

<div style="display:flex;gap:12px;margin-top:6px;">
  <div style="flex:1;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
    <b>head 存地址，不是存值:</b> <code>head</code> 里是 <code>0x1000</code>（第一个结点的地址），不是数据 <code>10</code>.
  </div>
  <div style="flex:1;padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
    <b>next 也存地址:</b> 每个 <code>next</code> 格存下一个结点的地址；最后一个结点的 <code>next</code> 是 <code>NULL</code>.
  </div>
</div>

<div style="margin-top:6px;padding:5px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>遍历:</b> <code>head</code>(0x1000) → 10 → <code>next</code>(0x2000) → 20 → <code>next</code>(0x3000) → 30 → <code>NULL</code>.
</div>

</div>

---

<!-- slide data-notes="" -->

##### 现场编码: create_node 函数与 main 调用

---

<div class="create-node-page" style="font-size:0.74em;line-height:1.42;text-align:left;">

<style>.create-node-page pre code{font-size:16px!important;line-height:1.14!important;max-height:none!important;overflow:visible!important;}</style>

<div style="padding:4px 8px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<code>create_node(value)</code>：分配、初始化并<b>返回结点地址</b>；<code>main</code> 用头指针 <code>head</code> 接住它.
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:3px;">

<div style="flex:1.05;min-width:0;">

<div class="col-label">create_node: 返回 struct node *</div>

```C
struct node *create_node(int value)
{
    struct node *p_node = malloc(sizeof(struct node));
    if (p_node == NULL)
        return NULL;
    p_node->value = value;
    p_node->next = NULL;
    return p_node;
}
```

</div>

<div style="flex:0.95;min-width:0;">

<div class="col-label">main: 用 head 接住</div>

```C
int main(void)
{
    struct node *head = NULL;       /* 空链表 */

    head = create_node(10);         /* head 指向第一个结点 */

    struct node *second = create_node(20);
    second->next = head;            /* 20 接在 10 前面 */
    head = second;                  /* 更新头指针 */

    /* 现在: head -> 20 -> 10 -> NULL */
    return 0;
}
```

</div>

</div>

<div style="margin-top:2px;padding:2px 8px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;font-size:0.88em;">
- <b>create_node 返回 <code>struct node *</code></b>：malloc 出来的是结点地址；返回前把 value/next 初始化好.<br>
- <b>main 里 <code>head</code> 是头指针</b>：第一次调用后 <code>head</code> 指向第一个结点；空链表用 <code>NULL</code> 表示.<br>
- 新结点要成为新的第一个结点时，先 <code>second-&gt;next = head</code>，再 <code>head = second</code>.<br>
- 工程上要检查 <code>malloc</code> 是否返回 <code>NULL</code>.
</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/create-node-demo.c" style="display:inline-block;margin-top:2px;padding:2px 9px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 create-node-demo.c</a>

</div>

---

<!-- slide data-notes="" -->

##### `->` 运算符

---

<div style="font-size:0.7em;line-height:1.5;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<code>-&gt;</code> 用来通过<b>指针</b>访问结构体成员：<code>p-&gt;member</code> 等价于 <code>(*p).member</code>。
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:10px;">

<div style="flex:1.1;min-width:0;">

<div class="col-label">两种写法</div>

```C
(*new_node).value = 10;   /* 先解引用，再取成员 */
new_node->value = 10;     /* 等价，更常用 */

(*new_node).next = NULL;
new_node->next = NULL;
```

<div style="margin-top:6px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>括号不能省:</b> <code>.</code> 的优先级高于 <code>*</code>；<code>*new_node.value</code> 会被解析成 <code>*(new_node.value)</code>，通常编译不过或含义错误。
</div>

</div>

<div style="flex:0.9;min-width:0;">

<div class="col-label">要点</div>

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<div><code>p-&gt;member</code> 的左边必须是指针。</div>
<div>结果是左值：可赋值、可被 <code>&amp;</code> 取地址。</div>
<div><code>scanf("%d", &amp;new_node-&gt;value);</code> 里的 <code>&amp;</code> 仍需要。</div>
</div>

<div style="margin-top:8px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>读法:</b> <code>new_node-&gt;value</code> 读作“<code>new_node</code> 所指结构体的 <code>value</code> 成员”。
</div>

</div>

</div>

</div>

<!-- slide data-notes="" -->

##### 创建结点：分配、检查、存数据、置空

---

<div style="font-size:0.61em;line-height:1.45;text-align:left;">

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

new_node->value = 10;                     /* ③ 存数据 */
new_node->next = NULL;                    /* ④ 先置空 */
```

<div style="margin-top:6px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b><code>new_node-&gt;value</code> 等价于 <code>(*new_node).value</code>：</b>上一页的 <code>-&gt;</code> 让写法更短、更常用。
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
<b>注意:</b> 现在这个结点还是“孤立”的，不属于任何链表；下一页把它挂到链表上。
</div>







<div style="margin-top:4px;font-size:0.85em;">
<b>现场编码:</b> <a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/create-demo.c" style="display:inline-block;margin-left:6px;padding:3px 9px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.85em;text-decoration:none;">⚡ 打开 create-demo.c</a> — main 中 <code>head = NULL</code> → 创建结点 → <code>head = new_node;</code>.
</div>

</div>

<!-- slide data-notes="" -->

##### 链表的开头插入一个结点

---

<div style="font-size:0.59em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
链表可以在任何位置插入；从<b>开头</b>插入最容易，只要改两个指针。
</div>

<div style="display:flex;align-items:flex-start;gap:14px;margin-top:8px;">

<div style="flex:0.95;min-width:0;">

<div class="col-label">头插两步（顺序不能交换）</div>

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;font-family:Menlo,monospace;">
① <code>new_node-&gt;next = head;</code><br>
② <code>head = new_node;</code>
</div>

<div style="margin-top:7px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>先做 ② 会怎样？</b> <code>head</code> 先指向新结点，旧的头结点就找不到了；①里的 <code>head</code> 已经不是原来的链表头。
</div>

<div style="margin-top:7px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>封装成函数：</b><code>head = insert_front(head, 30);</code><br>
函数返回新的头指针；main 必须重新赋值，否则 <code>head</code> 仍指向旧的头结点。
</div>

</div>

<div style="flex:1.05;min-width:0;text-align:center;">

<svg viewBox="0 0 440 232" style="display:block;width:100%;max-width:600px;height:auto;margin:0 auto;" role="img" aria-label="头插法：插入前后">
  <defs>
    <marker id="ll-insert-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
    <marker id="ll-insert-red" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#dc322f"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">

    <text x="6" y="18" font-size="12" font-weight="700" fill="#586e75">插入前</text>

    <text x="6" y="43" font-size="11" fill="#859900">head</text>
    <line x1="36" y1="40" x2="64" y2="40" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-insert-arrow)"/>

    <rect x="68" y="26" width="58" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="104.0" y1="26" x2="104.0" y2="54" stroke="#93a1a1" stroke-width="1"/>
    <text x="86.0" y="45" font-size="14" fill="#073642" text-anchor="middle">10</text>
    <line x1="115.0" y1="40.0" x2="162" y2="40" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-insert-arrow)"/>
    <circle cx="115.0" cy="40.0" r="2.2" fill="#268bd2"/>
    <rect x="166" y="26" width="58" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="202.0" y1="26" x2="202.0" y2="54" stroke="#93a1a1" stroke-width="1"/>
    <text x="184.0" y="45" font-size="14" fill="#073642" text-anchor="middle">20</text>
    <line x1="213.0" y1="40.0" x2="246" y2="40" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-insert-arrow)"/>
    <circle cx="213.0" cy="40.0" r="2.2" fill="#93a1a1"/>
    <text x="250" y="44" font-size="11" fill="#93a1a1">NULL</text>

    <text x="195" y="148" font-size="11" fill="#dc322f" text-anchor="middle">new_node</text>
    <rect x="166" y="104" width="58" height="28" rx="4" fill="#dceaf5" stroke="#268bd2" stroke-width="2"/>
    <line x1="202.0" y1="104" x2="202.0" y2="132" stroke="#93a1a1" stroke-width="1"/>
    <text x="184.0" y="123" font-size="14" fill="#073642" text-anchor="middle">30</text>
    <line x1="213.0" y1="118.0" x2="86" y2="54" stroke="#dc322f" stroke-width="1.4" stroke-dasharray="4 3" marker-end="url(#ll-insert-red)"/>
    <circle cx="213.0" cy="118.0" r="2.2" fill="#dc322f"/>
    <text x="20" y="80" font-size="10.5" fill="#dc322f">① new_node-&gt;next = head</text>

    <text x="6" y="176" font-size="12" font-weight="700" fill="#586e75">插入后</text>

    <text x="6" y="201" font-size="11" fill="#859900">head</text>
    <line x1="36" y1="198" x2="64" y2="198" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-insert-arrow)"/>

    <rect x="68" y="184" width="58" height="28" rx="4" fill="#dceaf5" stroke="#268bd2" stroke-width="2"/>
    <line x1="104.0" y1="184" x2="104.0" y2="212" stroke="#93a1a1" stroke-width="1"/>
    <text x="86.0" y="203" font-size="14" fill="#073642" text-anchor="middle">30</text>
    <line x1="115.0" y1="198.0" x2="162" y2="198" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-insert-arrow)"/>
    <circle cx="115.0" cy="198.0" r="2.2" fill="#268bd2"/>
    <rect x="166" y="184" width="58" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="202.0" y1="184" x2="202.0" y2="212" stroke="#93a1a1" stroke-width="1"/>
    <text x="184.0" y="203" font-size="14" fill="#073642" text-anchor="middle">10</text>
    <line x1="213.0" y1="198.0" x2="260" y2="198" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-insert-arrow)"/>
    <circle cx="213.0" cy="198.0" r="2.2" fill="#268bd2"/>
    <rect x="264" y="184" width="58" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="300.0" y1="184" x2="300.0" y2="212" stroke="#93a1a1" stroke-width="1"/>
    <text x="282.0" y="203" font-size="14" fill="#073642" text-anchor="middle">20</text>
    <line x1="311.0" y1="198.0" x2="344" y2="198" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-insert-arrow)"/>
    <circle cx="311.0" cy="198.0" r="2.2" fill="#93a1a1"/>
    <text x="348" y="202" font-size="11" fill="#93a1a1">NULL</text>

    <text x="238" y="166" font-size="10.5" fill="#268bd2">② head = new_node</text>
  </g>
</svg>
<div style="margin-top:4px;font-size:0.85em;color:#586e75;">结点分两格：左 <code>value</code>，右 <code>next</code>；箭头从 next 格出发.</div>

</div>

</div>

<div style="margin-top:8px;padding:5px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>重点:</b> 即使链表为空，这两条语句也有效——<code>head</code> 为 <code>NULL</code> 时，新结点的 <code>next</code> 变成 <code>NULL</code>，它自然成为唯一的结点。
</div>







<div style="margin-top:4px;font-size:0.85em;">
<b>现场编码:</b> <a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/head-insert-demo.c" style="display:inline-block;margin-left:6px;padding:3px 9px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.85em;text-decoration:none;">⚡ 打开 head-insert-demo.c</a> — main 中头插 10、20，观察 <code>head</code> 每次都指向新的第一个结点.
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
struct node *append(struct node *head, int n)
{
    struct node *new_node = malloc(sizeof(struct node));
    if (new_node == NULL) return head;   /* 分配失败 */

    new_node->value = n;
    new_node->next = NULL;               /* 新结点是尾 */

    if (head == NULL) return new_node;   /* 空链表: 新结点就是头 */

    struct node *p = head;
    while (p->next != NULL)              /* 找最后一个结点 */
        p = p->next;
    p->next = new_node;                  /* 接在旧尾后面 */
    return head;                         /* 头指针不变 */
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
    <text x="6" y="43" font-size="9" fill="#859900">head</text>
    <line x1="36" y1="40" x2="64" y2="40" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-tail-arrow)"/>

    <rect x="68" y="26" width="54" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="101.5" y1="26" x2="101.5" y2="54" stroke="#93a1a1" stroke-width="1"/>
    <text x="84.7" y="45" font-size="12" fill="#073642" text-anchor="middle">10</text>
    <line x1="111.7" y1="40.0" x2="158" y2="40" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-tail-arrow)"/>
    <circle cx="111.7" cy="40.0" r="2.2" fill="#268bd2"/>
    <rect x="162" y="26" width="54" height="28" rx="4" fill="#fdf6e3" stroke="#dc322f" stroke-width="2"/>
    <line x1="195.5" y1="26" x2="195.5" y2="54" stroke="#93a1a1" stroke-width="1"/>
    <text x="178.7" y="45" font-size="12" fill="#073642" text-anchor="middle">20</text>
    <line x1="205.7" y1="40.0" x2="238" y2="40" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-tail-arrow)"/>
    <circle cx="205.7" cy="40.0" r="2.2" fill="#93a1a1"/>
    <text x="242" y="44" font-size="9" fill="#93a1a1">NULL</text>
    <text x="189" y="68" font-size="8.5" fill="#dc322f" text-anchor="middle">p (尾结点)</text>

    <text x="162" y="105" font-size="9" fill="#dc322f">new_node</text>
    <rect x="162" y="113" width="54" height="28" rx="4" fill="#dceaf5" stroke="#268bd2" stroke-width="2"/>
    <line x1="195.5" y1="113" x2="195.5" y2="141" stroke="#93a1a1" stroke-width="1"/>
    <text x="178.7" y="132" font-size="12" fill="#073642" text-anchor="middle">30</text>
    <line x1="205.7" y1="127.0" x2="250" y2="127" stroke="#dc322f" stroke-width="1.4" stroke-dasharray="4 3" marker-end="url(#ll-tail-red)"/>
    <circle cx="205.7" cy="127.0" r="2.2" fill="#dc322f"/>
    <text x="254" y="131" font-size="9" fill="#dc322f">NULL</text>

    <text x="6" y="172" font-size="11" font-weight="700" fill="#586e75">插入后</text>
    <text x="6" y="197" font-size="9" fill="#859900">head</text>
    <line x1="36" y1="194" x2="64" y2="194" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-tail-arrow)"/>

    <rect x="68" y="180" width="54" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="101.5" y1="180" x2="101.5" y2="208" stroke="#93a1a1" stroke-width="1"/>
    <text x="84.7" y="199" font-size="12" fill="#073642" text-anchor="middle">10</text>
    <line x1="111.7" y1="194.0" x2="158" y2="194" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-tail-arrow)"/>
    <circle cx="111.7" cy="194.0" r="2.2" fill="#268bd2"/>
    <rect x="162" y="180" width="54" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="195.5" y1="180" x2="195.5" y2="208" stroke="#93a1a1" stroke-width="1"/>
    <text x="178.7" y="199" font-size="12" fill="#073642" text-anchor="middle">20</text>
    <line x1="205.7" y1="194.0" x2="252" y2="194" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-tail-arrow)"/>
    <circle cx="205.7" cy="194.0" r="2.2" fill="#268bd2"/>
    <rect x="256" y="180" width="54" height="28" rx="4" fill="#dceaf5" stroke="#268bd2" stroke-width="2"/>
    <line x1="289.5" y1="180" x2="289.5" y2="208" stroke="#93a1a1" stroke-width="1"/>
    <text x="272.7" y="199" font-size="12" fill="#073642" text-anchor="middle">30</text>
    <line x1="299.7" y1="194.0" x2="332" y2="194" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-tail-arrow)"/>
    <circle cx="299.7" cy="194.0" r="2.2" fill="#93a1a1"/>
    <text x="336" y="198" font-size="9" fill="#93a1a1">NULL</text>
    <text x="212" y="166" font-size="8.5" fill="#268bd2">p-&gt;next = new_node</text>
  </g>
</svg>
<div style="margin-top:4px;font-size:0.85em;color:#586e75;">结点分两格：左 <code>value</code>，右 <code>next</code>；箭头从 next 格出发.</div>

</div>

</div>

<div style="margin-top:7px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>要点:</b> 空链表要单独处理（新结点直接成为头）；尾插要遍历找尾，O(n)；头插 O(1)；除空链表外，头指针不变。
</div>



<div style="margin-top:6px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>现场编码:</b> main 中尾插 10、20、30，观察 <code>head</code> 始终不变、新结点接在末尾.
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/tail-insert-demo.c" style="display:inline-block;margin-left:6px;padding:3px 9px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.85em;text-decoration:none;">⚡ 打开 tail-insert-demo.c</a>
</div>

</div>

<!-- slide data-notes="" -->

##### 课堂编码: 建表

---

<div style="font-size:0.72em;line-height:1.5;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
目标：用 <code>insert_front</code> / <code>append</code> 建出 <code>20 → 10 → 30</code>，并打印验证。
</div>

<div style="margin-top:10px;">

1. 写 <code>struct node *insert_front(struct node *head, int n)</code>：新建结点，头插，返回新的头指针。

2. 写 <code>struct node *append(struct node *head, int n)</code>：新建结点，接到末尾；空链表时新结点就是头。

</div>

<div style="margin-top:8px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<span class="blue">:fa-lightbulb-o:</span> 提示: 头插只要两条语句；尾插要==先找尾==再改两个指针；两个函数都要检查 <code>malloc</code> 是否返回 <code>NULL</code>。
</div>

<div style="margin-top:8px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>验收:</b> 编译通过；依次头插 10、20，再尾插 30；输出 <code>20 10 30</code>；再测试空链表直接尾插。
</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/skeleton.c" style="display:inline-block;margin-top:10px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 skeleton.c</a>

</div>

<!-- slide data-notes="" -->

##### 搜索链表

---

<div style="font-size:0.72em;line-height:1.5;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
在链表中查找值为 <code>n</code> 的结点：找到返回它的指针，找不到返回 <code>NULL</code>。
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:10px;">

<div style="flex:1.15;min-width:0;">

<div class="col-label">search_list</div>

```C
struct node *search_list(struct node *head, int n)
{
    for (struct node *p = head; p != NULL; p = p->next)
        if (p->value == n)
            return p;
    return NULL;
}
```

</div>

<div style="flex:0.85;min-width:0;">

<div class="col-label">循环怎么走</div>

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<div><code>p</code> 从 <code>head</code> 开始，指向当前结点。</div>
<div>每轮 <code>p = p-&gt;next</code>，走到下一个结点。</div>
<div><code>p == NULL</code>：走到末尾，没找到。</div>
<div>找到就 <code>return p</code>；循环结束还没找到就 <code>return NULL</code>。</div>
</div>

</div>

</div>

<div style="margin-top:8px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
也可以直接用形参 <code>head</code> 走循环（它是原指针的副本，改它不影响调用者）；这里用 <code>p</code> 更直观。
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
for (cur = head, prev = NULL;
     cur != NULL && cur->value != n;
     prev = cur, cur = cur->next)
  ;
```

<div style="font-size:0.92em;color:#586e75;margin-top:2px;">循环结束时：找到 → <code>cur</code> 指向目标，<code>prev</code> 指向前一个；没找到 → <code>cur == NULL</code>。</div>

<div class="col-label" style="margin-top:6px;">② 绕过 + ③ free</div>

```C
if (cur == NULL) return head;          /* 没找到 */
if (prev == NULL) head = cur->next;    /* 删的是头结点 */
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
    <text x="6" y="43" font-size="9" fill="#859900">head</text>
    <line x1="36" y1="40" x2="64" y2="40" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-del-arrow)"/>

    <rect x="68" y="26" width="54" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="101.5" y1="26" x2="101.5" y2="54" stroke="#93a1a1" stroke-width="1"/>
    <text x="84.7" y="45" font-size="12" fill="#073642" text-anchor="middle">10</text>
    <line x1="111.7" y1="40.0" x2="158" y2="40" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-del-arrow)"/>
    <circle cx="111.7" cy="40.0" r="2.2" fill="#268bd2"/>
    <rect x="162" y="26" width="54" height="28" rx="4" fill="#fdf6e3" stroke="#dc322f" stroke-width="2"/>
    <line x1="195.5" y1="26" x2="195.5" y2="54" stroke="#93a1a1" stroke-width="1"/>
    <text x="178.7" y="45" font-size="12" fill="#073642" text-anchor="middle">20</text>
    <line x1="205.7" y1="40.0" x2="252" y2="40" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-del-arrow)"/>
    <circle cx="205.7" cy="40.0" r="2.2" fill="#268bd2"/>
    <rect x="256" y="26" width="54" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="289.5" y1="26" x2="289.5" y2="54" stroke="#93a1a1" stroke-width="1"/>
    <text x="272.7" y="45" font-size="12" fill="#073642" text-anchor="middle">30</text>
    <line x1="299.7" y1="40.0" x2="332" y2="40" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-del-arrow)"/>
    <circle cx="299.7" cy="40.0" r="2.2" fill="#93a1a1"/>
    <text x="336" y="44" font-size="9" fill="#93a1a1">NULL</text>

    <text x="95" y="68" font-size="8.5" fill="#859900" text-anchor="middle">prev</text>
    <text x="189" y="68" font-size="8.5" fill="#dc322f" text-anchor="middle">cur</text>

    <text x="6" y="118" font-size="11" font-weight="700" fill="#586e75">删除后</text>
    <text x="6" y="143" font-size="9" fill="#859900">head</text>
    <line x1="36" y1="140" x2="64" y2="140" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-del-arrow)"/>

    <rect x="68" y="126" width="54" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="101.5" y1="126" x2="101.5" y2="154" stroke="#93a1a1" stroke-width="1"/>
    <text x="84.7" y="145" font-size="12" fill="#073642" text-anchor="middle">10</text>
    <line x1="111.7" y1="140.0" x2="158" y2="140" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-del-arrow)"/>
    <circle cx="111.7" cy="140.0" r="2.2" fill="#268bd2"/>
    <rect x="162" y="126" width="54" height="28" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="195.5" y1="126" x2="195.5" y2="154" stroke="#93a1a1" stroke-width="1"/>
    <text x="178.7" y="145" font-size="12" fill="#073642" text-anchor="middle">30</text>
    <line x1="205.7" y1="140.0" x2="238" y2="140" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-del-arrow)"/>
    <circle cx="205.7" cy="140.0" r="2.2" fill="#93a1a1"/>
    <text x="242" y="144" font-size="9" fill="#93a1a1">NULL</text>

    <text x="212" y="118" font-size="8.5" fill="#268bd2">prev-&gt;next = cur-&gt;next</text>

    <rect x="162" y="166" width="54" height="26" rx="4" fill="#f2f4f0" stroke="#dc322f" stroke-width="1.2" stroke-dasharray="4 3"/>
    <line x1="195.5" y1="166" x2="195.5" y2="192" stroke="#93a1a1" stroke-width="1"/>
    <text x="178.7" y="184" font-size="10" fill="#dc322f" text-anchor="middle">20</text>
    <text x="230" y="184" font-size="8.5" fill="#dc322f">free(cur)</text>
  </g>
</svg>
<div style="margin-top:4px;font-size:0.85em;color:#586e75;">结点分两格：左 <code>value</code>，右 <code>next</code>；箭头从 next 格出发.</div>

</div>

</div>

<div style="margin-top:7px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>两个易错点:</b> 删除头结点时 <code>prev == NULL</code>，必须更新头指针；<code>free(cur)</code> 之后不能再访问 <code>cur-&gt;next</code>。
</div>



<div style="margin-top:6px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>现场编码:</b> main 中删除中间结点和头结点，观察 <code>prev/cur</code> 与 <code>head</code> 的变化.
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/delete-demo.c" style="display:inline-block;margin-left:6px;padding:3px 9px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.85em;text-decoration:none;">⚡ 打开 delete-demo.c</a>
</div>

</div>

<!-- slide data-notes="" -->

##### 从链表中删除结点 (续)

---

<div style="font-size:0.7em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
把三步合起来：查找 <code>cur/prev</code> → 绕过 <code>cur</code> → <code>free(cur)</code>，最后返回新的头指针。
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:10px;">

<div style="flex:1.2;min-width:0;">

<div class="col-label">完整函数</div>

```C
struct node *delete_node(struct node *head, int n)
{
    struct node *cur, *prev;
    for (cur = head, prev = NULL;
         cur != NULL && cur->value != n;
         prev = cur, cur = cur->next)
        ;
    if (cur == NULL) return head;          /* 没找到 */
    if (prev == NULL) head = cur->next;    /* 删头结点 */
    else prev->next = cur->next;           /* 绕过 cur */
    free(cur);                             /* 回收 */
    return head;
}
```

</div>

<div style="flex:0.8;min-width:0;">

<div class="col-label">要点</div>

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<div>删除头结点时 <code>prev == NULL</code>，必须更新头指针；函数返回新的 <code>head</code>。</div>
<div><code>free(cur)</code> 后不能再访问 <code>cur-&gt;next</code>。</div>
<div>只改指针，不移动结点；查找 O(n)，删除 O(1)。</div>
</div>

<div style="margin-top:8px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
这是删除<b>一个</b>结点。删除所有值为 <code>n</code> 的结点，要在循环里重复这个过程（课堂编码的 <code>remove_all</code>）。
</div>

</div>

</div>

</div>

<!-- slide data-notes="" -->

##### 有序链表

---

<div class="ordered-insert" style="font-size:0.62em;line-height:1.4;text-align:left;">

<style>.ordered-insert pre code{font-size:14px!important;line-height:1.25!important;}</style>

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
结点按 <code>value</code> 排序的链表称为<b>有序链表</b>：插入要找到位置；搜索可以提前停止。
</div>

<div style="display:flex;align-items:flex-start;gap:16px;margin-top:8px;">

<div style="flex:0.95;min-width:0;">

<div class="col-label">有序插入（new_node 的 value = 25）</div>

```C
struct node *cur = head, *prev = NULL;
while (cur != NULL &&
       cur->value < new_node->value) {
    prev = cur;
    cur = cur->next;
}
new_node->next = cur;          /* ① 接后 */
if (prev == NULL) head = new_node;  /* 插头 */
else prev->next = new_node;    /* ② 断前 */
```

<div style="margin-top:6px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>先接后断:</b> 先让 <code>new_node-&gt;next = cur</code> 接住后半段，再改 <code>prev-&gt;next</code>；反过来写容易在改指针时丢掉后半段。
</div>

</div>

<div style="flex:1.05;min-width:0;text-align:center;">

<svg viewBox="0 0 400 175" style="display:block;width:100%;max-width:520px;height:auto;flex-shrink:0;margin:0 auto;" role="img" aria-label="有序链表插入 25">
  <defs>
    <marker id="ll-order-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="8" y="18" font-size="11" fill="#586e75">有序链表: 找到第一个比 25 大的结点</text>
    <text x="8" y="48" font-size="9" fill="#859900">head</text>
    <line x1="34" y1="44" x2="48" y2="44" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-order-arrow)"/>

    <rect x="50" y="42" width="64" height="32" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="89.7" y1="42" x2="89.7" y2="74" stroke="#93a1a1" stroke-width="1"/>
    <text x="69.8" y="63" font-size="13" fill="#073642" text-anchor="middle">10</text>
    <rect x="150" y="42" width="64" height="32" rx="4" fill="#fdf6e3" stroke="#268bd2" stroke-width="2"/>
    <line x1="189.7" y1="42" x2="189.7" y2="74" stroke="#93a1a1" stroke-width="1"/>
    <text x="169.8" y="63" font-size="13" fill="#073642" text-anchor="middle">20</text>
    <rect x="270" y="42" width="64" height="32" rx="4" fill="#fdf6e3" stroke="#dc322f" stroke-width="2"/>
    <line x1="309.7" y1="42" x2="309.7" y2="74" stroke="#93a1a1" stroke-width="1"/>
    <text x="289.8" y="63" font-size="13" fill="#073642" text-anchor="middle">30</text>

    <line x1="101.8" y1="58.0" x2="148" y2="58" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-order-arrow)"/>
    <circle cx="101.8" cy="58.0" r="2.2" fill="#268bd2"/>
    <line x1="201.8" y1="58.0" x2="268" y2="58" stroke="#93a1a1" stroke-width="1.3" stroke-dasharray="4 3"/>
    <text x="240" y="63" font-size="12" fill="#dc322f" text-anchor="middle">×</text>
    <line x1="321.8" y1="58.0" x2="350" y2="58" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-order-arrow)"/>
    <circle cx="321.8" cy="58.0" r="2.2" fill="#93a1a1"/>
    <text x="354" y="62" font-size="9" fill="#93a1a1">NULL</text>

    <text x="182" y="34" font-size="8.5" fill="#268bd2" text-anchor="middle">prev</text>
    <text x="302" y="34" font-size="8.5" fill="#dc322f" text-anchor="middle">cur</text>

    <rect x="190" y="108" width="64" height="32" rx="4" fill="#dceaf5" stroke="#268bd2" stroke-width="2"/>
    <line x1="229.7" y1="108" x2="229.7" y2="140" stroke="#93a1a1" stroke-width="1"/>
    <text x="209.8" y="129" font-size="13" fill="#073642" text-anchor="middle">25</text>
    <text x="222" y="154" font-size="8.5" fill="#268bd2" text-anchor="middle">new_node</text>

    <line x1="201.8" y1="58.0" x2="212" y2="106" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-order-arrow)"/>
    <circle cx="201.8" cy="58.0" r="2.2" fill="#268bd2"/>
    <line x1="241.8" y1="124.0" x2="282" y2="76" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-order-arrow)"/>
    <circle cx="241.8" cy="124.0" r="2.2" fill="#268bd2"/>

    <text x="8" y="170" font-size="9" fill="#586e75">new_node-&gt;next = cur; prev-&gt;next = new_node</text>
  </g>
</svg>
<div style="margin-top:4px;font-size:0.85em;color:#586e75;">结点分两格：左 <code>value</code>，右 <code>next</code>；箭头从 next 格出发.</div>

</div>

</div>

</div>

<!-- slide data-notes="" -->

##### 课堂编码: 遍历与删除

---

<div style="font-size:0.72em;line-height:1.5;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
目标：在已建好的链表上完成遍历与删除，验证指针操作。
</div>

<div style="margin-top:10px;">

1. 写 <code>void print_list(struct node *head)</code>：从头到尾打印每个结点的 <code>value</code>。

2. 写 <code>struct node *remove_all(struct node *head, int n)</code>：删除所有值为 <code>n</code> 的结点，返回新的头指针。

</div>

<div style="margin-top:8px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<span class="blue">:fa-lightbulb-o:</span> 提示: 先想清楚 <code>prev</code> 和 <code>cur</code> 怎么配合；删除头结点时直接返回新的头指针。
</div>

<div style="margin-top:8px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>验收:</b> 链表 <code>20 → 10 → 30</code>；删除 10 后输出 <code>20 30</code>；再测试删除头结点和链表为空。
</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/skeleton.c" style="display:inline-block;margin-top:10px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 skeleton.c</a>

</div>

<!-- slide data-notes="" -->

##### 课堂小测

---

1. 概念: 链表的一个 "结点" 至少包含哪两部分？`next` 里存的是什么？空链表用什么表示？

2. 概念: 删除一个结点分哪三步？删除头结点时要特别注意什么？

3. 阅读: `search_list` 在空链表上调用会返回什么？循环结束的条件是什么？

4. 纠错: `free(cur)` 之后又访问 `cur->next` 会怎样？正确做法是什么？

5. 应用: 在 main 中链表用什么表示？头插后为什么要执行 `head = new_node;`？

---

<!-- slide data-notes="" -->

#####

---

<div class="bottom20"></div>

<hr class="width50 center">

## 未完待续

---

