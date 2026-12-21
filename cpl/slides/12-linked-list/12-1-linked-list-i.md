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

<div style="font-size:0.82em;line-height:1.45;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
主线：先看全貌 → 再建结点 → 串成链表 → 查找/删除 → 有序插入。中间安排两次课堂编码。
</div>

<div style="display:flex;align-items:stretch;gap:14px;margin-top:14px;">

<div style="flex:1;padding:10px 12px;background:#f7f9fc;border:2px solid #268bd2;border-radius:8px;">
<div class="col-label">① 表示</div>
结点类型<br>
头指针 <code>head</code>（存首结点地址）<br>
空链表 = <code>NULL</code><br>
<code>-&gt;</code> 访问成员
</div>

<div style="flex:1;padding:10px 12px;background:#fdf6e3;border:2px solid #b58900;border-radius:8px;">
<div class="col-label">② 建表</div>
创建结点 / <code>create_node</code><br>
头插 / 尾插<br>
<b>课堂编码 1</b>
</div>

<div style="flex:1;padding:10px 12px;background:#eef4e6;border:2px solid #859900;border-radius:8px;">
<div class="col-label">③ 操作</div>
搜索 / 遍历<br>
删除 / 释放 <code>free_list</code> / 有序插入<br>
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
<b style="color:#1a6fb5;">右窄格 = next：</b>存下一个结点的地址（门牌号）；真实链表里数据区常是结构体（如运动员名单的 <code>name/age/sport</code>），<code>next</code> 只负责串链。<br><b style="color:#dc322f;">门牌号：</b>结点上方的 <code>@0x1000</code> 等是内存地址；<code>next</code> 里存的就是下一个结点的门牌号.
</div>

- 优点: 按需==逐个创建==, 插入、删除只需改指针

- 代价: 没有随机访问——找第 k 个元素必须==从头走 k 步==

<!-- slide data-notes="" -->

##### 声明结点类型

---

<div style="font-size:0.68em;line-height:1.38;text-align:left;">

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
自引用时别名还没生效，只能用 <code>struct node *</code>.<br>
<b>常见写法:</b> <code>typedef struct node { ... } Node;</code> 声明标记 + 定义别名，之后可写 <code>Node *head</code>.
</div>

<div style="margin-top:6px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>64 位下:</b> <code>value</code> 4B，<code>next</code> 8B；中间通常有 4B 对齐填充，<code>sizeof(struct node) = 16B</code>（32 位下指针 4B，通常 8B）.
</div>

</div>

<div style="flex:0.9;min-width:0;">

<div class="col-label">头指针</div>

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<code>struct node *head = NULL;</code><br>
<code>head</code> 存第一个结点的地址（门牌号）；<br>
<code>NULL</code> 表示空链表.
</div>

<div style="margin-top:8px;padding:6px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>注意:</b> <code>struct node</code> 只是结点类型；链表还需要头指针 <code>head</code> 才能找到整串结点。
</div>

<div style="margin-top:8px;font-size:0.92em;color:#586e75;">下一页：先看整条链表在 main 中怎么表示。</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-linked-list/code/struct-linked/sizeof-node.c" style="display:inline-block;margin-top:8px;padding:4px 10px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 sizeof-node.c</a>

</div>

</div>

</div>

<!-- slide data-notes="" -->

##### 链表在 main 中怎么表示

---

<div style="font-size:0.72em;line-height:1.45;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
链表没有专门的“链表类型”：main 中就是一个头指针 <code>head</code>，指向第一个结点；空链表用 <code>NULL</code> 表示。
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:8px;">

<div style="flex:1;min-width:0;">

<div class="col-label">表示</div>

<div style="padding:8px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;font-family:Menlo,monospace;">
<code>struct node *head = NULL;</code>
</div>

<div style="margin-top:8px;padding:5px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>空链表:</b> <code>head == NULL</code><br>
<b>非空链表:</b> <code>head</code> 存第一个结点的地址（门牌号），顺着 <code>next</code> 找整串结点。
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
<div style="margin-top:4px;font-size:0.85em;color:#586e75;"><code>head</code>、<code>next</code> 存的都是地址（门牌号）；箭头按地址找结点.</div>

</div>

</div>

<div style="margin-top:8px;padding:5px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
具体怎么建出这些结点、怎么插到 <code>head</code> 前面，后面几页拆开讲；下一页用内存地址看清楚 <code>head</code> 里存的是什么.
</div>

<div style="margin-top:6px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>现场编码:</b> main 中先 <code>struct node *head = NULL;</code>，再建第一个结点并让 <code>head</code> 指向它——观察头指针和第一个结点的关系.
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-linked-list/code/struct-linked/create-demo.c" style="display:inline-block;margin-left:6px;padding:3px 9px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.85em;text-decoration:none;">⚡ 打开 create-demo.c</a>
</div>

</div>

---

<!-- slide data-notes="" -->

##### head 里存的是第一个结点的地址

---

<div style="font-size:0.74em;line-height:1.42;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<code>head</code> 是头指针变量：里面存的是<b>第一个结点的地址（门牌号）</b>（图中 <code>0x1000</code>），它指向第一个结点，也代表整条链表.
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
    <b>head 存地址（门牌号），不是存值:</b> <code>head</code> 里是 <code>0x1000</code>（第一个结点的地址），不是数据 <code>10</code>.
  </div>
  <div style="flex:1;padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
    <b>next 也存地址（门牌号）:</b> 每个 <code>next</code> 格存下一个结点的地址（门牌号）；最后一个结点的 <code>next</code> 是 <code>NULL</code>.
  </div>
</div>

<div style="margin-top:6px;padding:5px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>遍历（顺着门牌号）:</b> <code>head</code>(0x1000) → 10 → <code>next</code>(0x2000) → 20 → <code>next</code>(0x3000) → 30 → <code>NULL</code>.
</div>

</div>

---

<!-- slide data-notes="" -->

##### `->` 运算符

---

<div style="font-size:0.78em;line-height:1.4;text-align:left;">

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<code>-&gt;</code> 用来通过<b>指针</b>访问结构体成员：<code>p-&gt;member</code> 等价于 <code>(*p).member</code>。
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:6px;">

<div style="flex:1.15;min-width:0;">

<div class="col-label">先看一个完整例子</div>

```C
struct node n = {10, NULL};   /* 一个结点变量 */
struct node *p = &n;          /* p 指向这个结点 */

(*p).value = 20;   /* 先解引用，再取成员 */
p->value = 20;     /* 等价，更常用 */

(*p).next = NULL;
p->next = NULL;
```

<div style="margin-top:6px;padding:6px 10px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>括号不能省:</b> <code>.</code> 的优先级高于 <code>*</code>；<code>*p.value</code> 会被解析成 <code>*(p.value)</code>，通常编译不过或含义错误。
</div>

</div>

<div style="flex:0.85;min-width:0;">

<div class="col-label">要点</div>

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<div><code>p-&gt;member</code> 的左边<b>必须是指针</b>。</div>
<div>结果是<b>左值</b>：可赋值、可被 <code>&amp;</code> 取地址。</div>
<div><code>scanf("%d", &amp;p-&gt;value);</code> 里的 <code>&amp;</code> 仍需要。</div>
</div>

<div style="margin-top:5px;padding:5px 10px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>变量用 <code>.</code>；指针（存门牌号）用 <code>-&gt;</code>:</b><br>
<code>n.value</code> &nbsp;← 结构体变量<br>
<code>p-&gt;value</code> &nbsp;← 结构体指针
</div>

<div style="margin-top:5px;padding:5px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>读法:</b> <code>p-&gt;value</code>：按 <code>p</code> 里存的地址（门牌号）找到结点，再取它的 <code>value</code> 成员。
</div>

</div>

</div>

</div>

---

<!-- slide data-notes="" -->

##### 创建结点：分配、检查、存数据、置空

---

<div class="create-steps" style="font-size:0.69em;line-height:1.38;text-align:left;">

<style>.create-steps pre code{font-size:14.5px!important;line-height:1.22!important;max-height:none!important;overflow:visible!important;}</style>

<div style="padding:6px 10px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
构建链表 = 逐个创建结点，再挂上去。先完成单个结点的创建：<b>① 分配 → ② 检查 → ③ 存数据 → ④ <code>next</code> 置空</b>。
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
<b><code>new_node-&gt;value</code> 等价于 <code>(*new_node).value</code>：</b>上一页的 <code>-&gt;</code> 写法更短、更常用。
</div>

</div>

<div style="flex:0.92;min-width:0;text-align:center;">

<svg viewBox="0 0 360 212" style="display:block;width:100%;max-width:430px;height:auto;margin:0 auto;" role="img" aria-label="创建结点：分配后与存数据置空后">
  <defs>
    <marker id="ll-create-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="6" markerHeight="6" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="6" y="20" font-size="14" font-weight="700" fill="#586e75">① 分配后</text>
    <text x="6" y="60" font-size="13" fill="#859900">new_node</text>
    <line x1="66" y1="55" x2="92" y2="55" stroke="#268bd2" stroke-width="1.8" marker-end="url(#ll-create-arrow)"/>
    <rect x="98" y="34" width="160" height="42" rx="6" fill="#f2f4f0" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="190" y1="34" x2="190" y2="76" stroke="#93a1a1" stroke-width="1.1"/>
    <text x="144" y="61" font-size="16" font-weight="700" fill="#586e75" text-anchor="middle">?</text>
    <text x="224" y="61" font-size="16" font-weight="700" fill="#586e75" text-anchor="middle">?</text>
    <text x="6" y="98" font-size="12" fill="#586e75">malloc 只给空间，里面是随机值</text>

    <text x="6" y="136" font-size="14" font-weight="700" fill="#586e75">③④ 存数据 + 置空后</text>
    <text x="6" y="176" font-size="13" fill="#859900">new_node</text>
    <line x1="66" y1="171" x2="92" y2="171" stroke="#268bd2" stroke-width="1.8" marker-end="url(#ll-create-arrow)"/>
    <rect x="98" y="150" width="160" height="42" rx="6" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <rect x="190" y="150" width="68" height="42" fill="#eaf3fa"/>
    <line x1="190" y1="150" x2="190" y2="192" stroke="#93a1a1" stroke-width="1.1"/>
    <text x="144" y="177" font-size="18" font-weight="700" fill="#073642" text-anchor="middle">10</text>
    <text x="224" y="176" font-size="12" font-weight="700" fill="#586e75" text-anchor="middle">NULL</text>
    <text x="6" y="209" font-size="11.5" fill="#586e75">new_node 存结点地址（门牌号）；next 存下一个结点地址（门牌号）</text>
  </g>
</svg>

<div style="margin-top:4px;padding:4px 8px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;text-align:left;">
<b>为什么要检查 <code>NULL</code>？</b> <code>malloc</code> 失败时返回 <code>NULL</code>，此时解引用会崩溃。
</div>

</div>

</div>

<div style="margin-top:7px;padding:5px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>注意:</b> 现在这个结点还是“孤立”的；下一页把它封装成 <code>create_node</code>，让 <code>head</code> 指向它。
</div>

<div style="margin-top:6px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>现场编码:</b> <code>create-demo.c</code>：观察 main 中 <code>head</code> 从 <code>NULL</code> 到指向第一个结点，以及插入/删除的变化.
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-linked-list/code/struct-linked/create-demo.c" style="display:inline-block;margin-left:6px;padding:3px 9px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.85em;text-decoration:none;">⚡ 打开 create-demo.c</a>
</div>

</div>

---

<!-- slide data-notes="" -->

##### 现场编码: create_node 函数与 main 调用

---

<div class="create-node-page" style="font-size:0.72em;line-height:1.40;text-align:left;">

<style>.create-node-page pre code{font-size:16px!important;line-height:1.12!important;max-height:none!important;overflow:visible!important;}</style>

<div style="padding:4px 8px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
把上一页<b>四步</b>封装成 <code>create_node(value)</code>：分配、检查、存数据、置空，<b>返回结点地址</b>；<code>main</code> 用 <code>head</code> 接住.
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
    struct node *head = NULL;      /* 空链表 */

    head = create_node(10);        /* head 接住结点地址 */
    if (head == NULL) return 1;

    printf("%d\n", head->value);   /* 输出 10 */

    free(head);                    /* 用完释放 */
    return 0;
}
```

</div>

</div>

<div style="margin-top:2px;padding:2px 8px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;font-size:0.84em;">
- <b>create_node 返回 <code>struct node *</code></b>：malloc 出来的是结点地址；返回前把 value/next 初始化好.<br>
- <b>main 里 <code>head</code> 存的是结点地址（门牌号）</b>：调用后指向第一个结点；空链表用 <code>NULL</code> 表示.<br>
- 工程上要检查 <code>malloc</code> 是否返回 <code>NULL</code>；失败时 create_node 返回 NULL，main 也要检查.<br>
- 现在链表只有一个结点 <code>10</code>；下一页：把新结点插到开头——头插.
</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-linked-list/code/struct-linked/create-node-demo.c" style="display:inline-block;margin-top:2px;padding:2px 9px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.9em;text-decoration:none;">⚡ 打开 create-node-demo.c</a>

</div>

---

<!-- slide data-notes="" -->

##### 链表的开头插入一个结点

---

<div style="font-size:0.69em;line-height:1.4;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
从<b>开头</b>插入最简单：只改两个地址（门牌号）.
</div>

<div style="display:flex;align-items:flex-start;gap:14px;margin-top:6px;">

<div style="flex:0.95;min-width:0;">

<div class="col-label">头插两步（顺序不能交换）</div>

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;font-family:Menlo,monospace;">
① <code>new_node-&gt;next = head;</code>　<span style="color:#1a6fb5;">next 存 0x1000</span><br>
② <code>head = new_node;</code>　<span style="color:#1a6fb5;">head 改存 0x2000</span>
</div>

<div style="margin-top:6px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>先做 ② 会怎样？</b> <code>head</code> 先改为 <code>0x2000</code>，旧头结点 <code>10</code>（0x1000）就丢了，再也找不到原来的链表.
</div>

<div style="margin-top:5px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>封装:</b> <code>head = insert_front(head, 20);</code><br>
函数返回新的头指针（新地址）；main 必须重新赋值.
</div>

</div>

<div style="flex:1.05;min-width:0;text-align:center;">

<svg viewBox="0 0 440 250" style="display:block;width:100%;max-width:600px;height:auto;margin:0 auto;" role="img" aria-label="头插法：插入前后">
  <defs>
    <marker id="ll-insert-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
    <marker id="ll-insert-red" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#dc322f"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="6" y="16" font-size="13" font-weight="700" fill="#586e75">插入前</text>
    <text x="6" y="42" font-size="12" fill="#859900">head</text>
    <rect x="4" y="48" width="66" height="28" rx="5" fill="#eaf3fa" stroke="#268bd2" stroke-width="1.5"/>
    <text x="37" y="67" font-size="12" font-weight="700" fill="#073642" text-anchor="middle">0x1000</text>
    <line x1="72" y1="62" x2="96" y2="62" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-insert-arrow)"/>

    <text x="170" y="34" font-size="12" font-weight="700" fill="#1a6fb5" text-anchor="middle">结点 @0x1000</text>
    <rect x="100" y="40" width="140" height="38" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <rect x="166" y="40" width="74" height="38" fill="#eaf3fa"/>
    <line x1="166" y1="40" x2="166" y2="78" stroke="#93a1a1" stroke-width="1.1"/>
    <text x="133" y="65" font-size="18" font-weight="700" fill="#073642" text-anchor="middle">10</text>
    <text x="203" y="64" font-size="12" font-weight="700" fill="#586e75" text-anchor="middle">NULL</text>

    <text x="6" y="98" font-size="12" fill="#dc322f">① new_node-&gt;next = head</text>
    <text x="170" y="112" font-size="12" font-weight="700" fill="#dc322f" text-anchor="middle">new_node @0x2000</text>
    <rect x="100" y="118" width="140" height="38" rx="5" fill="#dceaf5" stroke="#268bd2" stroke-width="2"/>
    <rect x="166" y="118" width="74" height="38" fill="#eaf3fa"/>
    <line x1="166" y1="118" x2="166" y2="156" stroke="#93a1a1" stroke-width="1.1"/>
    <text x="133" y="143" font-size="18" font-weight="700" fill="#073642" text-anchor="middle">20</text>
    <text x="203" y="142" font-size="12" font-weight="700" fill="#586e75" text-anchor="middle">?</text>
    <circle cx="232" cy="137" r="2.4" fill="#dc322f"/>
    <line x1="230" y1="134" x2="200" y2="80" stroke="#dc322f" stroke-width="1.4" stroke-dasharray="4 3" marker-end="url(#ll-insert-red)"/>

    <text x="6" y="178" font-size="13" font-weight="700" fill="#586e75">插入后</text>
    <text x="92" y="178" font-size="12" fill="#268bd2">② head = new_node</text>
    <text x="6" y="200" font-size="12" fill="#859900">head</text>
    <rect x="4" y="206" width="66" height="28" rx="5" fill="#eaf3fa" stroke="#268bd2" stroke-width="1.5"/>
    <text x="37" y="225" font-size="12" font-weight="700" fill="#073642" text-anchor="middle">0x2000</text>
    <line x1="72" y1="220" x2="96" y2="220" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-insert-arrow)"/>

    <text x="170" y="200" font-size="12" font-weight="700" fill="#1a6fb5" text-anchor="middle">结点 @0x2000</text>
    <rect x="100" y="206" width="140" height="36" rx="5" fill="#dceaf5" stroke="#268bd2" stroke-width="2"/>
    <rect x="166" y="206" width="74" height="36" fill="#eaf3fa"/>
    <line x1="166" y1="206" x2="166" y2="242" stroke="#93a1a1" stroke-width="1.1"/>
    <text x="133" y="230" font-size="18" font-weight="700" fill="#073642" text-anchor="middle">20</text>
    <text x="203" y="229" font-size="12" font-weight="700" fill="#1a6fb5" text-anchor="middle">0x1000</text>
    <circle cx="232" cy="224" r="2.4" fill="#268bd2"/>
    <line x1="234" y1="224" x2="264" y2="224" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-insert-arrow)"/>

    <text x="338" y="200" font-size="12" font-weight="700" fill="#1a6fb5" text-anchor="middle">结点 @0x1000</text>
    <rect x="268" y="206" width="140" height="36" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <rect x="334" y="206" width="74" height="36" fill="#eaf3fa"/>
    <line x1="334" y1="206" x2="334" y2="242" stroke="#93a1a1" stroke-width="1.1"/>
    <text x="301" y="230" font-size="18" font-weight="700" fill="#073642" text-anchor="middle">10</text>
    <text x="371" y="229" font-size="12" font-weight="700" fill="#586e75" text-anchor="middle">NULL</text>
  </g>
</svg>
<div style="margin-top:3px;font-size:0.85em;color:#586e75;">蓝色 next 格存下一个结点的地址（门牌号）；箭头从 next 格出发.</div>

</div>

</div>

<div style="margin-top:6px;padding:5px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>重点:</b> 空链表也适用——<code>head</code> 为 <code>NULL</code> 时，新结点的 <code>next</code> 为 <code>NULL</code>，它自然成为唯一结点.
</div>

<div style="margin-top:5px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>现场编码:</b> 依次头插 10～100，观察 <code>head</code> 每次改存新结点的地址（门牌号）
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-linked-list/code/struct-linked/head-insert-demo.c" style="display:inline-block;margin-left:6px;padding:3px 9px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.85em;text-decoration:none;">⚡ 打开 head-insert-demo.c</a>
</div>

</div>

---

<!-- slide data-notes="" -->

##### 在链表末尾插入结点（尾插）

---

<div class="tail-insert" style="font-size:0.68em;line-height:1.32;text-align:left;">

<style>.tail-insert pre code{font-size:14.5px!important;line-height:1.12!important;max-height:none!important;overflow:visible!important;}</style>

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
头插只改两个地址；<b>尾插</b>要先顺着 <code>next</code> 找到尾结点，再接上新结点.
</div>

<div style="display:flex;align-items:flex-start;gap:16px;margin-top:6px;">

<div style="flex:1.12;min-width:0;">

<div class="col-label">append: 尾插函数（返回头指针）</div>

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

<svg viewBox="0 0 440 230" style="display:block;width:100%;max-width:500px;height:auto;margin:0 auto;" role="img" aria-label="尾插：找到最后一个结点再接上">
  <defs>
    <marker id="ll-tail-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
    <marker id="ll-tail-red" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#dc322f"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="6" y="16" font-size="13" font-weight="700" fill="#586e75">插入前</text>
    <text x="4" y="38" font-size="11.5" fill="#859900">head</text>
    <rect x="2" y="44" width="46" height="28" rx="5" fill="#eaf3fa" stroke="#268bd2" stroke-width="1.4"/>
    <text x="25" y="62" font-size="11" font-weight="700" fill="#073642" text-anchor="middle">0x2000</text>
    <line x1="48" y1="58" x2="60" y2="58" stroke="#268bd2" stroke-width="1.5" marker-end="url(#ll-tail-arrow)"/>

    <text x="118" y="34" font-size="12.5" font-weight="700" fill="#1a6fb5" text-anchor="middle">结点 @0x2000</text>
    <rect x="62" y="40" width="112" height="38" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <rect x="112" y="40" width="62" height="38" fill="#eaf3fa"/>
    <line x1="112" y1="40" x2="112" y2="78" stroke="#93a1a1" stroke-width="1.1"/>
    <text x="87" y="64" font-size="18" font-weight="700" fill="#073642" text-anchor="middle">20</text>
    <text x="143" y="63" font-size="11.5" font-weight="700" fill="#1a6fb5" text-anchor="middle">0x1000</text>
    <circle cx="166" cy="59" r="2.2" fill="#268bd2"/>
    <line x1="168" y1="59" x2="188" y2="59" stroke="#268bd2" stroke-width="1.5" marker-end="url(#ll-tail-arrow)"/>

    <text x="246" y="34" font-size="12.5" font-weight="700" fill="#1a6fb5" text-anchor="middle">结点 @0x1000</text>
    <rect x="190" y="40" width="112" height="38" rx="5" fill="#fdf6e3" stroke="#dc322f" stroke-width="1.8"/>
    <rect x="240" y="40" width="62" height="38" fill="#eaf3fa"/>
    <line x1="240" y1="40" x2="240" y2="78" stroke="#93a1a1" stroke-width="1.1"/>
    <text x="215" y="64" font-size="18" font-weight="700" fill="#073642" text-anchor="middle">10</text>
    <text x="271" y="63" font-size="11.5" font-weight="700" fill="#586e75" text-anchor="middle">NULL</text>
    <text x="246" y="92" font-size="11" fill="#dc322f" text-anchor="middle">p（尾结点）</text>

    <text x="246" y="108" font-size="12.5" font-weight="700" fill="#dc322f" text-anchor="middle">new_node @0x3000</text>
    <rect x="190" y="114" width="112" height="36" rx="5" fill="#dceaf5" stroke="#268bd2" stroke-width="1.8"/>
    <rect x="240" y="114" width="62" height="36" fill="#eaf3fa"/>
    <line x1="240" y1="114" x2="240" y2="150" stroke="#93a1a1" stroke-width="1.1"/>
    <text x="215" y="138" font-size="18" font-weight="700" fill="#073642" text-anchor="middle">30</text>
    <text x="271" y="137" font-size="11.5" font-weight="700" fill="#586e75" text-anchor="middle">NULL</text>
    <circle cx="296" cy="132" r="2.2" fill="#dc322f"/>
    <line x1="294" y1="76" x2="294" y2="112" stroke="#dc322f" stroke-width="1.4" stroke-dasharray="4 3" marker-end="url(#ll-tail-red)"/>
    <text x="306" y="88" font-size="11.5" fill="#dc322f">p-&gt;next = new_node</text>

    <text x="6" y="170" font-size="13" font-weight="700" fill="#586e75">插入后</text>
    <text x="92" y="170" font-size="11.5" fill="#859900">head 不变：仍存 0x2000</text>
    <text x="2" y="186" font-size="11.5" fill="#859900">head</text>
    <rect x="2" y="192" width="46" height="28" rx="5" fill="#eaf3fa" stroke="#268bd2" stroke-width="1.4"/>
    <text x="25" y="210" font-size="11" font-weight="700" fill="#073642" text-anchor="middle">0x2000</text>
    <line x1="48" y1="206" x2="60" y2="206" stroke="#268bd2" stroke-width="1.5" marker-end="url(#ll-tail-arrow)"/>

    <text x="118" y="182" font-size="11.5" font-weight="700" fill="#1a6fb5" text-anchor="middle">结点 @0x2000</text>
    <rect x="62" y="188" width="112" height="34" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <rect x="112" y="188" width="62" height="34" fill="#eaf3fa"/>
    <line x1="112" y1="188" x2="112" y2="222" stroke="#93a1a1" stroke-width="1.1"/>
    <text x="87" y="210" font-size="18" font-weight="700" fill="#073642" text-anchor="middle">20</text>
    <text x="143" y="209" font-size="11.5" font-weight="700" fill="#1a6fb5" text-anchor="middle">0x1000</text>
    <circle cx="166" cy="205" r="2.2" fill="#268bd2"/>
    <line x1="168" y1="205" x2="188" y2="205" stroke="#268bd2" stroke-width="1.5" marker-end="url(#ll-tail-arrow)"/>

    <text x="246" y="182" font-size="11.5" font-weight="700" fill="#1a6fb5" text-anchor="middle">结点 @0x1000</text>
    <rect x="190" y="188" width="112" height="34" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <rect x="240" y="188" width="62" height="34" fill="#eaf3fa"/>
    <line x1="240" y1="188" x2="240" y2="222" stroke="#93a1a1" stroke-width="1.1"/>
    <text x="215" y="210" font-size="18" font-weight="700" fill="#073642" text-anchor="middle">10</text>
    <text x="271" y="209" font-size="11.5" font-weight="700" fill="#dc322f" text-anchor="middle">0x3000</text>
    <circle cx="294" cy="205" r="2.2" fill="#268bd2"/>
    <line x1="296" y1="205" x2="316" y2="205" stroke="#268bd2" stroke-width="1.5" marker-end="url(#ll-tail-arrow)"/>

    <text x="374" y="182" font-size="11.5" font-weight="700" fill="#1a6fb5" text-anchor="middle">结点 @0x3000</text>
    <rect x="318" y="188" width="112" height="34" rx="5" fill="#dceaf5" stroke="#268bd2" stroke-width="1.8"/>
    <rect x="368" y="188" width="62" height="34" fill="#eaf3fa"/>
    <line x1="368" y1="188" x2="368" y2="222" stroke="#93a1a1" stroke-width="1.1"/>
    <text x="343" y="210" font-size="18" font-weight="700" fill="#073642" text-anchor="middle">30</text>
    <text x="399" y="209" font-size="11.5" font-weight="700" fill="#586e75" text-anchor="middle">NULL</text>
  </g>
</svg>
<div style="margin-top:3px;font-size:0.85em;color:#586e75;">next 格存下一个结点的地址（门牌号）：循环让 <code>p</code> 走到尾结点 10，再改 <code>p-&gt;next</code> 为 0x3000.</div>

</div>

</div>

<div style="margin-top:6px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>调用：</b><code>head = append(head, 30);</code> 函数返回头指针；空链表时 <code>head</code> 会变成新结点地址，必须用 <code>head</code> 接住返回值.
</div>

<div style="margin-top:5px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>要点:</b> 空链表单独处理（新结点成头）；尾插找尾 O(n)；头插 O(1)；除空链表外 <code>head</code> 不变.
</div>

<div style="margin-top:5px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>现场编码:</b> main 中尾插 10、20、30，观察 <code>head</code> 始终不变、新结点接在末尾.
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-linked-list/code/struct-linked/tail-insert-demo.c" style="display:inline-block;margin-left:6px;padding:3px 9px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.85em;text-decoration:none;">⚡ 打开 tail-insert-demo.c</a>
</div>

</div>

---

<!-- slide data-notes="" -->

##### 课堂编码 1: 建表

---

<div style="font-size:0.78em;line-height:1.42;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
目标：用 <code>insert_front</code> / <code>append</code> 建出 <b>20 → 10 → 30</b>，并打印验证.
</div>

<div style="display:flex;gap:14px;margin-top:10px;">

<div style="flex:1;padding:8px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>任务 1 · <code>insert_front</code></b><br>
写 <code>struct node *insert_front(struct node *head, int n)</code>：新建结点，头插，返回新的头指针。<br>
<span style="color:#268bd2;">提示：头插只要两条语句；调用写 <code>head = insert_front(head, n);</code>.</span>
</div>

<div style="flex:1;padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>任务 2 · <code>append</code></b><br>
写 <code>struct node *append(struct node *head, int n)</code>：新建结点，接到末尾；空链表时新结点就是头。<br>
<span style="color:#b58900;">提示：先找尾再改 <code>p-&gt;next</code>；调用写 <code>head = append(head, 30);</code>，必须接住返回值.</span>
</div>

</div>

<div style="margin-top:8px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>提示:</b> 头插两步、尾插先找尾；两个函数都要检查 <code>malloc</code> 是否返回 <code>NULL</code>，并返回头指针.
</div>

<div style="margin-top:8px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>验收:</b> 编译通过；依次头插 10、20，再尾插 30；输出 <code>20 10 30</code>；再测试空链表直接尾插.
</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-linked-list/code/struct-linked/skeleton.c" style="display:inline-block;margin-top:10px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 skeleton.c</a>

</div>

---

<!-- slide data-notes="" -->

##### 搜索链表

---

<div style="font-size:0.73em;line-height:1.4;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
查找值为 <code>n</code> 的结点：找到返回它的<b>指针（结点地址/门牌号）</b>，找不到返回 <code>NULL</code>。
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:8px;">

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

<div style="margin-top:5px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>返回的是指针:</b> 指向找到的结点（里面有它的地址/门牌号）；不是位置，也不是值.
</div>

</div>

<div style="flex:0.85;min-width:0;">

<div class="col-label">循环怎么走</div>

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<div><code>p</code> 从 <code>head</code> 开始（<code>head</code> 里是第一个结点的地址）。</div>
<div>每轮 <code>p = p-&gt;next</code>：按 <code>next</code> 里的地址找下一个结点。</div>
<div><code>p == NULL</code>：走到末尾，没找到。</div>
<div>找到就 <code>return p</code>；循环结束还没找到就 <code>return NULL</code>。</div>
</div>

</div>

</div>

<div style="margin-top:6px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>例:</b> <code>20 → 10 → 30</code>：<code>search_list(head, 10)</code> → 指向 10 的指针；<code>search_list(head, 40)</code> → <code>NULL</code>。
</div>

<div style="margin-top:5px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>易错:</b> 循环条件写 <code>p != NULL</code>，不能写 <code>p-&gt;next != NULL</code>（会漏掉最后一个结点）；也可以直接用形参 <code>head</code> 走循环（它是原指针的副本）.
</div>

</div>

---

<!-- slide data-notes="" -->

##### 从链表中删除结点：三步

---

<div class="del-steps" style="font-size:0.70em;line-height:1.4;text-align:left;">

<style>.del-steps pre code{font-size:15px!important;line-height:1.17!important;max-height:none!important;overflow:visible!important;}</style>

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
删除 = 找 <code>cur</code>/<code>prev</code> → 绕过 <code>cur</code> → <code>free(cur)</code>。难点在第 1 步：记住前一个结点.
</div>

<div style="display:flex;align-items:flex-start;gap:16px;margin-top:6px;">

<div style="flex:1.12;min-width:0;">

<div class="col-label">① 找 cur / prev</div>

```C
for (cur = head, prev = NULL;
     cur != NULL && cur->value != n;
     prev = cur, cur = cur->next)
  ;
```

<div style="font-size:0.92em;color:#586e75;margin-top:2px;">循环结束时：找到 → <code>cur</code> 指向目标，<code>prev</code> 指向前一个；没找到 → <code>cur == NULL</code>。</div>

<div class="col-label" style="margin-top:5px;">② 绕过 + ③ free</div>

```C
if (cur == NULL) return head;          /* 没找到 */
if (prev == NULL) head = cur->next;    /* 删的是头结点 */
else prev->next = cur->next;           /* 先绕过 cur */
free(cur);                             /* 再回收 */
```

</div>

<div style="flex:0.88;min-width:0;text-align:center;">

<svg viewBox="0 0 400 242" style="display:block;width:100%;max-width:480px;height:auto;margin:0 auto;" role="img" aria-label="删除结点：prev 绕过 cur">
  <defs>
    <marker id="ll-del-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="6" y="16" font-size="13" font-weight="700" fill="#586e75">删除前</text>
    <text x="2" y="32" font-size="11.5" fill="#859900">head</text>
    <rect x="2" y="38" width="40" height="26" rx="5" fill="#eaf3fa" stroke="#268bd2" stroke-width="1.4"/>
    <text x="22" y="55" font-size="10.5" font-weight="700" fill="#073642" text-anchor="middle">0x1000</text>
    <line x1="42" y1="51" x2="50" y2="51" stroke="#268bd2" stroke-width="1.4" marker-end="url(#ll-del-arrow)"/>

    <text x="104" y="30" font-size="11.5" font-weight="700" fill="#1a6fb5" text-anchor="middle">@0x1000</text>
    <rect x="52" y="38" width="104" height="34" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <rect x="98" y="38" width="58" height="34" fill="#eaf3fa"/>
    <line x1="98" y1="38" x2="98" y2="72" stroke="#93a1a1" stroke-width="1.1"/>
    <text x="75" y="60" font-size="18" font-weight="700" fill="#073642" text-anchor="middle">10</text>
    <text x="127" y="59" font-size="11" font-weight="700" fill="#1a6fb5" text-anchor="middle">0x2000</text>
    <circle cx="150" cy="55" r="2" fill="#268bd2"/>
    <line x1="152" y1="55" x2="168" y2="55" stroke="#268bd2" stroke-width="1.4" marker-end="url(#ll-del-arrow)"/>

    <text x="222" y="30" font-size="11.5" font-weight="700" fill="#1a6fb5" text-anchor="middle">@0x2000</text>
    <rect x="170" y="38" width="104" height="34" rx="5" fill="#fdf6e3" stroke="#dc322f" stroke-width="1.8"/>
    <rect x="216" y="38" width="58" height="34" fill="#eaf3fa"/>
    <line x1="216" y1="38" x2="216" y2="72" stroke="#93a1a1" stroke-width="1.1"/>
    <text x="193" y="60" font-size="18" font-weight="700" fill="#073642" text-anchor="middle">20</text>
    <text x="245" y="59" font-size="11" font-weight="700" fill="#1a6fb5" text-anchor="middle">0x3000</text>
    <circle cx="268" cy="55" r="2" fill="#268bd2"/>
    <line x1="270" y1="55" x2="286" y2="55" stroke="#268bd2" stroke-width="1.4" marker-end="url(#ll-del-arrow)"/>

    <text x="340" y="30" font-size="11.5" font-weight="700" fill="#1a6fb5" text-anchor="middle">@0x3000</text>
    <rect x="288" y="38" width="104" height="34" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <rect x="334" y="38" width="58" height="34" fill="#eaf3fa"/>
    <line x1="334" y1="38" x2="334" y2="72" stroke="#93a1a1" stroke-width="1.1"/>
    <text x="311" y="60" font-size="18" font-weight="700" fill="#073642" text-anchor="middle">30</text>
    <text x="363" y="59" font-size="11" font-weight="700" fill="#586e75" text-anchor="middle">NULL</text>

    <text x="104" y="88" font-size="12" fill="#859900" text-anchor="middle">prev</text>
    <text x="222" y="88" font-size="12" fill="#dc322f" text-anchor="middle">cur</text>

    <text x="6" y="122" font-size="13" font-weight="700" fill="#586e75">删除后</text>
    <text x="2" y="140" font-size="11.5" fill="#859900">head</text>
    <rect x="2" y="146" width="40" height="26" rx="5" fill="#eaf3fa" stroke="#268bd2" stroke-width="1.4"/>
    <text x="22" y="163" font-size="10.5" font-weight="700" fill="#073642" text-anchor="middle">0x1000</text>
    <line x1="42" y1="159" x2="50" y2="159" stroke="#268bd2" stroke-width="1.4" marker-end="url(#ll-del-arrow)"/>

    <text x="104" y="140" font-size="11.5" font-weight="700" fill="#1a6fb5" text-anchor="middle">@0x1000</text>
    <rect x="52" y="146" width="104" height="34" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <rect x="98" y="146" width="58" height="34" fill="#eaf3fa"/>
    <line x1="98" y1="146" x2="98" y2="180" stroke="#93a1a1" stroke-width="1.1"/>
    <text x="75" y="168" font-size="18" font-weight="700" fill="#073642" text-anchor="middle">10</text>
    <text x="127" y="167" font-size="11" font-weight="700" fill="#dc322f" text-anchor="middle">0x3000</text>
    <circle cx="150" cy="163" r="2" fill="#268bd2"/>
    <line x1="152" y1="163" x2="286" y2="163" stroke="#268bd2" stroke-width="1.5" marker-end="url(#ll-del-arrow)"/>

    <text x="340" y="140" font-size="11.5" font-weight="700" fill="#1a6fb5" text-anchor="middle">@0x3000</text>
    <rect x="288" y="146" width="104" height="34" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <rect x="334" y="146" width="58" height="34" fill="#eaf3fa"/>
    <line x1="334" y1="146" x2="334" y2="180" stroke="#93a1a1" stroke-width="1.1"/>
    <text x="311" y="168" font-size="18" font-weight="700" fill="#073642" text-anchor="middle">30</text>
    <text x="363" y="167" font-size="11" font-weight="700" fill="#586e75" text-anchor="middle">NULL</text>

    <rect x="170" y="198" width="104" height="28" rx="5" fill="#f2f4f0" stroke="#dc322f" stroke-width="1.2" stroke-dasharray="4 3"/>
    <line x1="216" y1="198" x2="216" y2="226" stroke="#93a1a1" stroke-width="1"/>
    <text x="193" y="217" font-size="15" font-weight="700" fill="#dc322f" text-anchor="middle">20</text>
    <text x="222" y="238" font-size="11.5" fill="#dc322f" text-anchor="middle">@0x2000 已 free</text>
    <text x="280" y="216" font-size="11.5" fill="#dc322f">free(0x2000)</text>
  </g>
</svg>
<div style="margin-top:3px;font-size:0.85em;color:#586e75;">10 的 next 从 0x2000 改为 0x3000（绕过 20）；再 free 回收 20 的地址 0x2000.</div>

</div>

</div>

<div style="margin-top:6px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>两个易错点:</b> 删头结点时 <code>prev == NULL</code>，要更新 <code>head</code>；<code>free(cur)</code> 后不能再访问 <code>cur-&gt;next</code>.
</div>

<div style="margin-top:5px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>现场编码:</b> 删除中间结点和头结点，观察 <code>prev/cur</code> 与 <code>head</code>（存的首结点地址）的变化.
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-linked-list/code/struct-linked/delete-demo.c" style="display:inline-block;margin-left:6px;padding:3px 9px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.85em;text-decoration:none;">⚡ 打开 delete-demo.c</a>
</div>

</div>

---

<!-- slide data-notes="" -->

##### 从链表中删除结点 (续)

---

<div style="font-size:0.78em;line-height:1.42;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
把三步合起来：查 <code>cur/prev</code> → 绕过 <code>cur</code> → <code>free(cur)</code>，返回新的 <code>head</code>。
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:8px;">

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
<div>删除头结点时 <code>prev == NULL</code>，必须更新头指针 <code>head</code>（存新的首结点地址）；函数返回新的 <code>head</code>。</div>
<div><code>free(cur)</code> 后不能再访问 <code>cur-&gt;next</code>。</div>
<div>只改指针，不移动结点；查找 O(n)，删除 O(1)。</div>
</div>


</div>

</div>

<div style="margin-top:6px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>删除所有值为 <code>n</code> 的结点:</b> 在循环里重复这个过程（课堂编码的 <code>remove_all</code>）。
</div>

<div style="margin-top:6px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>例:</b> <code>10→20→30</code> 删 <code>20</code> → <code>10→30</code>；删头结点 <code>10</code> → <code>20→30</code>；删不存在的 <code>40</code> → 链表不变.
</div>

</div>

---

<!-- slide data-notes="" -->

##### 释放整条链表：free_list

---

<div class="free-list" style="font-size:0.72em;line-height:1.4;text-align:left;">

<style>.free-list pre code{font-size:15px!important;line-height:1.2!important;max-height:none!important;overflow:visible!important;}</style>

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
结点都是 <code>malloc</code> 来的，用完要<b>逐个 free</b>；只 <code>free(head)</code> 会泄漏其余结点.
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:6px;">

<div style="flex:1.15;min-width:0;">

<div class="col-label">free_list: 释放所有结点</div>

```C
void free_list(struct node *head)
{
    while (head != NULL) {
        struct node *p = head;   /* 记住当前结点的地址 */
        head = head->next;       /* ① 先保存下一个地址 */
        free(p);                 /* ② 再释放当前结点 */
    }
}
```

<div style="margin-top:5px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>调用:</b> <code>free_list(head); head = NULL;</code> 释放后原来 <code>head</code> 里的地址已失效，必须置 <code>NULL</code> 防野指针.
</div>

</div>

<div style="flex:0.85;min-width:0;">

<div class="col-label">每一轮循环做什么</div>

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<div><b>① <code>p = head;</code></b> 用 p 记住当前结点（0x1000）.</div>
<div style="margin-top:4px;"><b>② <code>head = head-&gt;next;</code></b> head 先移到下一个（0x2000）.</div>
<div style="margin-top:4px;"><b>③ <code>free(p);</code></b> 释放 0x1000；重复到 <code>head == NULL</code>.</div>
</div>

<div style="margin-top:6px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>顺序不能反:</b> 不能先 <code>free(head)</code> 再读 <code>head-&gt;next</code>！
</div>

</div>

</div>

<div style="margin-top:5px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>要点:</b> 每个 <code>malloc</code> 对应一个 <code>free</code>；O(n)。参数 <code>head</code> 是副本，释放后调用者的 <code>head</code> 仍指向旧地址，必须手动置 <code>NULL</code>.
</div>

<div style="margin-top:5px;padding:4px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>现场编码:</b> 建 <code>10→20→30</code> 后调用 <code>free_list(head)</code>，观察逐个释放的过程.
<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-linked-list/code/struct-linked/free-list-demo.c" style="display:inline-block;margin-left:6px;padding:3px 9px;background:#268bd2;color:#fff;border-radius:5px;font-size:0.85em;text-decoration:none;">⚡ 打开 free-list-demo.c</a>
</div>

</div>

---

<!-- slide data-notes="" -->

##### 有序链表

---

<div class="ordered-insert" style="font-size:0.70em;line-height:1.42;text-align:left;">

<style>.ordered-insert pre code{font-size:15px!important;line-height:1.22!important;max-height:none!important;overflow:visible!important;}</style>

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
结点按 <code>value</code> 排序的链表叫<b>有序链表</b>：插入要定位；搜索可提前停.
</div>

<div style="display:flex;align-items:flex-start;gap:16px;margin-top:8px;">

<div style="flex:0.98;min-width:0;">

<div class="col-label">有序插入（已有 10→20→30，插入 new_node = 25）</div>

```C
struct node *new_node = create_node(25);  /* 待插入结点 */
struct node *cur = head, *prev = NULL;
while (cur != NULL &&
       cur->value < new_node->value) {
    prev = cur;
    cur = cur->next;
}
new_node->next = cur;               /* ① 接后 */
if (prev == NULL) head = new_node;  /* 插头: 更新 head */
else prev->next = new_node;         /* ② 断前 */
```


</div>

<div style="flex:1.02;min-width:0;text-align:center;">

<svg viewBox="0 0 400 160" style="display:block;width:100%;max-width:520px;height:auto;margin:0 auto;" role="img" aria-label="有序链表插入 25">
  <defs>
    <marker id="ll-order-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="2" y="14" font-size="12.5" fill="#586e75">有序链表: 找到第一个 value &gt;= 25 的结点 cur</text>

    <text x="2" y="34" font-size="11.5" fill="#859900">head</text>
    <rect x="2" y="40" width="38" height="26" rx="4" fill="#eaf3fa" stroke="#268bd2" stroke-width="1.3"/>
    <text x="21" y="57" font-size="10" font-weight="700" fill="#073642" text-anchor="middle">0x1000</text>
    <line x1="40" y1="53" x2="52" y2="53" stroke="#268bd2" stroke-width="1.4" marker-end="url(#ll-order-arrow)"/>

    <text x="106" y="30" font-size="11.5" font-weight="700" fill="#1a6fb5" text-anchor="middle">@0x1000</text>
    <rect x="54" y="36" width="104" height="34" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.4"/>
    <rect x="100" y="36" width="58" height="34" fill="#eaf3fa"/>
    <line x1="100" y1="36" x2="100" y2="70" stroke="#93a1a1" stroke-width="1"/>
    <text x="77" y="58" font-size="17" font-weight="700" fill="#073642" text-anchor="middle">10</text>
    <text x="129" y="57" font-size="11" font-weight="700" fill="#1a6fb5" text-anchor="middle">0x2000</text>
    <circle cx="152" cy="53" r="2" fill="#268bd2"/>
    <line x1="154" y1="53" x2="170" y2="53" stroke="#268bd2" stroke-width="1.4" marker-end="url(#ll-order-arrow)"/>

    <text x="224" y="30" font-size="11.5" font-weight="700" fill="#1a6fb5" text-anchor="middle">@0x2000</text>
    <rect x="172" y="36" width="104" height="34" rx="4" fill="#fdf6e3" stroke="#268bd2" stroke-width="1.8"/>
    <rect x="218" y="36" width="58" height="34" fill="#eaf3fa"/>
    <line x1="218" y1="36" x2="218" y2="70" stroke="#93a1a1" stroke-width="1"/>
    <text x="195" y="58" font-size="17" font-weight="700" fill="#073642" text-anchor="middle">20</text>
    <text x="247" y="57" font-size="11" font-weight="700" fill="#dc322f" text-anchor="middle">0x4000</text>
    <circle cx="270" cy="53" r="2" fill="#268bd2"/>
    <line x1="270" y1="56" x2="246" y2="112" stroke="#268bd2" stroke-width="1.5" marker-end="url(#ll-order-arrow)"/>

    <text x="342" y="30" font-size="11.5" font-weight="700" fill="#1a6fb5" text-anchor="middle">@0x3000</text>
    <rect x="290" y="36" width="104" height="34" rx="4" fill="#fdf6e3" stroke="#dc322f" stroke-width="1.8"/>
    <rect x="336" y="36" width="58" height="34" fill="#eaf3fa"/>
    <line x1="336" y1="36" x2="336" y2="70" stroke="#93a1a1" stroke-width="1"/>
    <text x="313" y="58" font-size="17" font-weight="700" fill="#073642" text-anchor="middle">30</text>
    <text x="365" y="57" font-size="11" font-weight="700" fill="#586e75" text-anchor="middle">NULL</text>

    <text x="224" y="86" font-size="11.5" fill="#268bd2" text-anchor="middle">prev</text>
    <text x="342" y="86" font-size="11.5" fill="#dc322f" text-anchor="middle">cur</text>

    <text x="224" y="108" font-size="11.5" font-weight="700" fill="#268bd2" text-anchor="middle">new_node @0x4000</text>
    <rect x="172" y="114" width="104" height="34" rx="4" fill="#dceaf5" stroke="#268bd2" stroke-width="1.8"/>
    <rect x="218" y="114" width="58" height="34" fill="#eaf3fa"/>
    <line x1="218" y1="114" x2="218" y2="148" stroke="#93a1a1" stroke-width="1"/>
    <text x="195" y="136" font-size="17" font-weight="700" fill="#073642" text-anchor="middle">25</text>
    <text x="247" y="135" font-size="11" font-weight="700" fill="#1a6fb5" text-anchor="middle">0x3000</text>
    <circle cx="270" cy="131" r="2" fill="#268bd2"/>
    <line x1="272" y1="131" x2="296" y2="74" stroke="#268bd2" stroke-width="1.5" marker-end="url(#ll-order-arrow)"/>
  </g>
</svg>
<div style="margin-top:3px;font-size:0.85em;color:#586e75;">next 格存下一个结点的地址（门牌号）：20 的 next 从 0x3000 改为 0x4000，25 的 next = 0x3000.</div>

</div>

</div>

<div style="margin-top:5px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>先接后断:</b> 先让 <code>new_node-&gt;next = cur</code> 接住后半段，再改 <code>prev-&gt;next</code>；反过来写容易丢后半段.
</div>

<div style="display:flex;gap:12px;margin-top:8px;">
  <div style="flex:1;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
    <b>找位置:</b> 循环停在第一个 <code>value &gt;= 25</code> 的结点 <code>cur</code>（这里是 30）；<code>prev</code> 是它前一个（20）.
  </div>
  <div style="flex:1;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
    <b>插在表头:</b> 如果新值比所有结点都小，<code>prev == NULL</code>，必须 <code>head = new_node;</code>（<code>head</code> 改存新结点地址 0x4000）.
  </div>
</div>

<div style="margin-top:6px;padding:5px 9px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:4px;">
<b>复杂度:</b> 找位置要遍历，O(n)；链表有序后，搜索时遇到 <code>cur-&gt;value &gt; n</code> 就可以提前停止.
</div>

</div>

---

<!-- slide data-notes="" -->

##### 课堂编码 2: 遍历与删除

---

<div style="font-size:0.72em;line-height:1.42;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
目标：在已建好的链表上完成遍历与删除.
</div>

<div style="display:flex;gap:14px;margin-top:10px;">

<div style="flex:1;padding:8px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>任务 1 · <code>print_list</code></b><br>
写 <code>void print_list(struct node *head)</code>：从头到尾打印每个结点的 <code>value</code>。<br>
<span style="color:#268bd2;">提示：<code>p</code> 从 <code>head</code> 出发；<code>p != NULL</code> 时打印 <code>p-&gt;value</code>，再 <code>p = p-&gt;next</code>.</span>
</div>

<div style="flex:1;padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>任务 2 · <code>remove_all</code></b><br>
写 <code>struct node *remove_all(struct node *head, int n)</code>：删除所有值为 <code>n</code> 的结点，返回新的头指针。<br>
<span style="color:#b58900;">提示：<code>prev/cur</code> 配合；删头结点要更新 <code>head</code>；调用写 <code>head = remove_all(head, n);</code>.</span>
</div>

</div>

<div style="margin-top:8px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>提示:</b> 先想清楚 <code>prev</code> 和 <code>cur</code> 怎么配合；删除头结点时直接返回新的头指针（<code>head</code> 存新的首结点地址）.
</div>

<div style="margin-top:8px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>验收:</b> 链表 <code>20 → 10 → 30</code>；删除 10 后输出 <code>20 30</code>；再测试删除头结点、重复值和链表为空.
</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-linked-list/code/struct-linked/skeleton.c" style="display:inline-block;margin-top:10px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 skeleton.c</a>

</div>

---

<!-- slide data-notes="" -->

##### 课堂小测

---

<div style="font-size:0.80em;line-height:1.45;text-align:left;">

<div style="display:flex;gap:14px;">

<div style="flex:1;display:flex;flex-direction:column;gap:12px;">

<div style="padding:8px 11px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:6px;">
<b>1 · 概念</b><br>
链表的一个“结点”至少包含哪两部分？<code>head</code> 和 <code>next</code> 里存的是什么（提示：门牌号）？空链表用什么表示？
</div>

<div style="padding:8px 11px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:6px;">
<b>2 · 概念</b><br>
删除一个结点分哪三步？删除头结点时要特别注意什么？
</div>

<div style="padding:8px 11px;background:#eef4e6;border-left:4px solid #859900;border-radius:6px;">
<b>3 · 阅读</b><br>
<code>search_list</code> 在空链表上调用会返回什么？循环结束的条件是什么？
</div>

</div>

<div style="flex:1;display:flex;flex-direction:column;gap:12px;">

<div style="padding:8px 11px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:6px;">
<b>4 · 纠错</b><br>
<code>free(cur)</code> 之后又访问 <code>cur-&gt;next</code> 会怎样？<code>free_list</code> 为什么要在 free 前先保存 next？
</div>

<div style="padding:8px 11px;background:#f2f4f0;border-left:4px solid #93a1a1;border-radius:6px;">
<b>5 · 应用</b><br>
在 main 中链表用什么表示？头插后为什么要执行 <code>head = new_node;</code>？<code>head = append(head, n);</code> 为什么必须接住返回值？
</div>

</div>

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

