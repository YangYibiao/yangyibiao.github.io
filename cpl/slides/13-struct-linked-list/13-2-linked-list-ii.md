---
password: "***REMOVED***"
---

<!-- slide data-notes="" -->

<div class="bottom20"></div>

# 智能程序设计（C语言）

<hr class="width50 center">

## 链表（二）· 综合应用

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)


<!-- slide data-notes="" -->

##### 提纲

---

- 案例: 约瑟夫问题 (问题 → 思路 → 代码)

- 程序: 维护运动员名单 (改进版)

- 课堂编码: 反转与合并有序链表

- 课堂小测

---


<!-- slide data-notes="" -->

##### 案例: 约瑟夫问题

---

<div style="padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> 围成一圈 → <b>循环链表</b>；出列 → <b>删除结点</b>.
</div>

n 个人围成一圈 (编号 1~n), 从 1 号开始报数, 报到 m 的人==出列==; 下一个人继续从 1 报起, 直到只剩一人

样例: 输入 `7 3` → 出列顺序 `3 6 2 7 5 1 4`, 幸存者 `4`

==现场演示==: 用链表把这个问题写出来

<span class="blue">:fa-lightbulb-o:</span> 提示: 围成一圈 = 尾结点的 next 指向头结点 (==循环链表==); 出列 = 删除结点

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/joseph.c" style="display:inline-block;margin-top:8px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 joseph.c</a>

---


<!-- slide data-notes="" -->

##### 约瑟夫问题 · 思路

---

1. ==建环==: 建 n 个结点 (编号 1~n), 首尾相接成循环链表

2. ==报数==: 用 prev 跟踪 "报到 m 的人的前一个"——每轮走 ==m-1 步==, prev->next 就是出列者

3. ==出列==: 输出编号 → `prev->next = prev->next->next` 绕过 → `free` 回收

4. ==循环==: prev 不动 (它就是下一个报数者的前一个), 直到 `prev->next == prev` (只剩一人)

<div style="margin-top:8px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> prev 走 <code>m-1</code> 步；<code>p = prev-&gt;next</code> 是出列者；出列后 prev 不动.
</div>

<svg viewBox="0 0 400 200" style="display:block;width:780px;max-width:100%;height:auto;flex-shrink:0;margin:0 auto;" role="img" aria-label="约瑟夫问题循环链表">
  <defs>
    <marker id="joseph-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="4.5" markerHeight="4.5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#93a1a1"/>
    </marker>
    <marker id="joseph-red" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="4.5" markerHeight="4.5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#dc322f"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <line x1="155" y1="43" x2="175" y2="53" stroke="#93a1a1" stroke-width="1.5" marker-end="url(#joseph-arrow)"/>
    <line x1="194" y1="77" x2="198" y2="97" stroke="#dc322f" stroke-width="2" marker-end="url(#joseph-red)"/>
    <line x1="192" y1="127" x2="178" y2="145" stroke="#93a1a1" stroke-width="1.5" marker-end="url(#joseph-arrow)"/>
    <line x1="151" y1="158" x2="129" y2="158" stroke="#93a1a1" stroke-width="1.5" marker-end="url(#joseph-arrow)"/>
    <line x1="102" y1="145" x2="88" y2="127" stroke="#93a1a1" stroke-width="1.5" marker-end="url(#joseph-arrow)"/>
    <line x1="82" y1="97" x2="86" y2="77" stroke="#93a1a1" stroke-width="1.5" marker-end="url(#joseph-arrow)"/>
    <line x1="105" y1="53" x2="125" y2="43" stroke="#93a1a1" stroke-width="1.5" marker-end="url(#joseph-arrow)"/>

    <circle cx="140" cy="36" r="15" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="140" y="41" font-size="12" fill="#073642" text-anchor="middle">1</text>
    <circle cx="190" cy="60" r="15" fill="#fdf6e3" stroke="#268bd2" stroke-width="2.5"/>
    <text x="190" y="65" font-size="12" fill="#268bd2" text-anchor="middle">2</text>
    <circle cx="202" cy="114" r="15" fill="#fdf6e3" stroke="#dc322f" stroke-width="2.5"/>
    <text x="202" y="119" font-size="12" fill="#dc322f" text-anchor="middle">3</text>
    <circle cx="168" cy="158" r="15" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="168" y="163" font-size="12" fill="#073642" text-anchor="middle">4</text>
    <circle cx="112" cy="158" r="15" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="112" y="163" font-size="12" fill="#073642" text-anchor="middle">5</text>
    <circle cx="78" cy="114" r="15" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="78" y="119" font-size="12" fill="#073642" text-anchor="middle">6</text>
    <circle cx="90" cy="60" r="15" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="90" y="65" font-size="12" fill="#073642" text-anchor="middle">7</text>

    <text x="232" y="38" font-size="11.5" font-weight="700" fill="#268bd2">一轮操作 (m = 3)</text>
    <text x="232" y="58" font-size="9.2" fill="#073642">① 报数从 1 (prev-&gt;next) 起，</text>
    <text x="232" y="70" font-size="9.2" fill="#073642">　 prev 走 m-1=2 步：7 → 1 → 2</text>
    <text x="232" y="88" font-size="9.2" fill="#073642">② p = prev-&gt;next (3)</text>
    <text x="232" y="106" font-size="9.2" fill="#073642">③ 输出 3, 绕过 p</text>
    <text x="232" y="124" font-size="9.2" fill="#073642">④ free(p), prev 不动</text>
    <text x="232" y="142" font-size="9.2" fill="#073642">⑤ 直到 prev-&gt;next == prev</text>

    <circle cx="236" cy="162" r="4" fill="#fdf6e3" stroke="#268bd2" stroke-width="2"/>
    <text x="246" y="165" font-size="8.5" fill="#268bd2">prev</text>
    <circle cx="296" cy="162" r="4" fill="#fdf6e3" stroke="#dc322f" stroke-width="2"/>
    <text x="306" y="165" font-size="8.5" fill="#dc322f">p (出列)</text>

    <text x="8" y="190" font-size="9.5" fill="#586e75">7 人、m=3: 出列 3 6 2 7 5 1 4, 幸存 4</text>
  </g>
</svg>

---

<!-- slide data-notes="" -->

##### 约瑟夫问题 · 参考代码

---

<style>.joseph-ref pre{font-size:13px;line-height:1.05;padding:3px 7px;}.joseph-ref pre code{max-height:none;padding:2px 4px;}.joseph-ref .p2 pre.line-numbers{counter-reset:linenumber 30;}</style>

<div class="joseph-ref" style="display:flex;align-items:flex-start;gap:16px;">

<div style="flex:1;">

```C{.line-numbers}
/* 约瑟夫问题: n 个人围圈, 报到 m 出列 */
#include <stdio.h>
#include <stdlib.h>

struct node {
  int no;              /* 编号 */
  struct node *next;
};

int main(void)
{
  int n, m;
  struct node *first = NULL, *p, *prev;

  if (scanf("%d %d", &n, &m) != 2 || n < 1) {
    printf("输入无效\n");
    return 1;
  }

  for (int i = n; i >= 1; i--) {      /* 头插法建 1..n */
    p = malloc(sizeof(struct node));
    if (p == NULL) {                  /* 分配失败 */
      printf("内存不足\n");
      return 1;
    }
    p->no = i;
    p->next = first;
    first = p;
  }

```

</div>

<div class="p2" style="flex:1;">

```C{.line-numbers}
  prev = first;                       /* 找尾结点, 连成环 */
  while (prev->next != NULL) {
    prev = prev->next;
  }
  prev->next = first;

  while (prev->next != prev) {        /* 只剩一人时停止 */
    for (int i = 1; i < m; i++) {     /* 报数 m-1 步 */
      prev = prev->next;
    }
    p = prev->next;                   /* 报到 m 的人 */
    printf("%d ", p->no);
    prev->next = p->next;             /* 绕过 p */
    free(p);                          /* 回收 */
  }
  printf("\n幸存者: %d\n", prev->no);
  return 0;
}
```

</div>

</div>

<div style="padding:6px 10px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> 建环用<b>头插法</b> (倒着插, 正着报); 尾结点从 <code>first</code> 走到 <code>next == NULL</code>.<br>
出列后 <code>prev</code> <b>不要动</b>——它正好是下一个报数者的前一个.
</div>

---


<!-- slide data-notes="" -->


##### 程序: 维护运动员名单 (改进版)

---

<div style="padding:3px 8px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;font-size:0.88em;">
<b>关键:</b> <code>struct player</code> + <code>next</code>；链表版优点：不限数量、可按姓名/积分有序插入.
</div>

<div style="display:flex;align-items:flex-start;gap:24px;">

<div style="flex:1.5;font-size:0.7em;">

```C{.line-numbers}
#define NAME_LEN 25

struct player {
  char name[NAME_LEN+1];
  int age;
  char gender;
  char sport;
  int score;
  struct player *next;
};
```

</div>

<div style="flex:1;font-size:0.6em;">

`playerlist2.c` 是对 13-1 运动员名单程序的改进, 这次运动员存储在一个链表中.

使用链表的优点:

- 无需限制运动员数量.
- 可以按姓名或积分有序插入.

在原始数组中, 运动员是连续存放的; 链表用 `next` 把结点串起来.

结构体多加一个成员: 指向下一个结点的指针:

`struct player *player_list = NULL;`

新程序中的大多数函数与数组版相似.

`find_player` 和 `add_player` 会更复杂, 因为要在链表中按姓名查找/插入; 这两个函数在课堂编码中完成.

</div>

</div>

---


<!-- slide data-notes="" -->

##### 课堂编码

---

==现场演示==

1. 链表反转: `1 → 2 → 3` 变成 `3 → 2 → 1` (三指针: prev、cur、next)

2. 挑战: 合并两个==有序==链表, 结果仍然有序 (只改指针, 不新建结点)

<div style="padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>关键:</b> 反转先存 <code>next</code> 再改方向；合并只改指针、不新建结点.
</div>

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/13-struct-linked-list/code/skeleton.c" style="display:inline-block;margin-top:8px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 skeleton.c</a>

<svg viewBox="0 0 400 180" style="display:block;width:750px;max-width:100%;height:auto;flex-shrink:0;margin:0 auto;" role="img" aria-label="链表反转前后指针变化">
  <defs>
    <marker id="ll-rev-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="8" y="20" font-size="11" font-weight="700" fill="#586e75">反转前</text>
    <text x="20" y="49" font-size="9" fill="#859900">first</text>
    <line x1="62" y1="45" x2="98" y2="45" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-rev-arrow)"/>

    <rect x="100" y="30" width="56" height="30" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="128" y="50" font-size="13" fill="#073642" text-anchor="middle">1</text>
    <rect x="180" y="30" width="56" height="30" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="208" y="50" font-size="13" fill="#073642" text-anchor="middle">2</text>
    <rect x="260" y="30" width="56" height="30" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="288" y="50" font-size="13" fill="#073642" text-anchor="middle">3</text>

    <line x1="156" y1="45" x2="178" y2="45" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-rev-arrow)"/>
    <line x1="236" y1="45" x2="258" y2="45" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-rev-arrow)"/>
    <line x1="316" y1="45" x2="334" y2="45" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-rev-arrow)"/>
    <text x="340" y="49" font-size="9" fill="#93a1a1">NULL</text>

    <text x="8" y="74" font-size="8.5" fill="#268bd2">prev = NULL</text>
    <text x="128" y="74" font-size="8.5" fill="#859900" text-anchor="middle">cur</text>
    <text x="208" y="74" font-size="8.5" fill="#b58900" text-anchor="middle">next</text>

    <text x="8" y="98" font-size="11" font-weight="700" fill="#586e75">反转后</text>
    <text x="352" y="127" font-size="9" fill="#859900">first</text>
    <line x1="345" y1="123" x2="318" y2="123" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-rev-arrow)"/>

    <rect x="100" y="108" width="56" height="30" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="128" y="128" font-size="13" fill="#073642" text-anchor="middle">1</text>
    <rect x="180" y="108" width="56" height="30" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="208" y="128" font-size="13" fill="#073642" text-anchor="middle">2</text>
    <rect x="260" y="108" width="56" height="30" rx="4" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <text x="288" y="128" font-size="13" fill="#073642" text-anchor="middle">3</text>

    <line x1="260" y1="123" x2="238" y2="123" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-rev-arrow)"/>
    <line x1="180" y1="123" x2="158" y2="123" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-rev-arrow)"/>
    <line x1="100" y1="123" x2="82" y2="123" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-rev-arrow)"/>
    <text x="46" y="127" font-size="9" fill="#93a1a1">NULL</text>

    <text x="8" y="166" font-size="9.5" fill="#dc322f">先把 next 存下来, 再改箭头——顺序反了会丢结点</text>
  </g>
</svg>

---


<!-- slide data-notes="" -->

##### 课堂小测

---

1. 概念: 约瑟夫问题为什么用==循环链表==？普通链表 (尾接 NULL) 行不行？

2. 概念: 报数循环里, prev 每一轮走几步？为什么是 m-1 而不是 m？

3. 阅读: 链表只剩一个结点时, `prev->next != prev` 是什么值？循环还会继续吗？

4. 纠错: 出列时只写了 `prev->next = p->next`, 忘了 `free(p)` 会怎样？

---


<!-- slide data-notes="" -->

#####

---

<div class="bottom20"></div>

<hr class="width50 center">

## 未完待续

---

