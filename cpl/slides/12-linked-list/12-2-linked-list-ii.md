---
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

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-linked-list/code/struct-linked/joseph.c" style="display:inline-block;margin-top:8px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 joseph.c</a>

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

<svg viewBox="0 0 760 195" style="display:block;width:780px;max-width:100%;height:auto;flex-shrink:0;margin:0 auto;" role="img" aria-label="约瑟夫问题循环链表">
  <defs>
    <marker id="joseph-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="160" y="50" font-size="12" fill="#268bd2" text-anchor="middle">prev</text>
    <text x="265" y="50" font-size="12" fill="#dc322f" text-anchor="middle">p (出列)</text>
    <rect x="20" y="64" width="70" height="34" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="63.4" y1="64" x2="63.4" y2="98" stroke="#93a1a1" stroke-width="1"/>
    <text x="41.7" y="87" font-size="15" fill="#073642" text-anchor="middle">1</text>
    <circle cx="76.7" cy="81" r="2.4" fill="#268bd2"/><line x1="76.7" y1="81" x2="121.0" y2="81" stroke="#268bd2" stroke-width="1.6" marker-end="url(#joseph-arrow)"/>
    <rect x="125" y="64" width="70" height="34" rx="5" fill="#fdf6e3" stroke="#268bd2" stroke-width="2.2"/>
    <line x1="168.4" y1="64" x2="168.4" y2="98" stroke="#93a1a1" stroke-width="1"/>
    <text x="146.7" y="87" font-size="15" fill="#268bd2" text-anchor="middle">2</text>
    <circle cx="181.7" cy="81" r="2.4" fill="#268bd2"/><line x1="181.7" y1="81" x2="226.0" y2="81" stroke="#268bd2" stroke-width="1.6" marker-end="url(#joseph-arrow)"/>
    <rect x="230" y="64" width="70" height="34" rx="5" fill="#fdf6e3" stroke="#dc322f" stroke-width="2.2"/>
    <line x1="273.4" y1="64" x2="273.4" y2="98" stroke="#93a1a1" stroke-width="1"/>
    <text x="251.7" y="87" font-size="15" fill="#dc322f" text-anchor="middle">3</text>
    <circle cx="286.7" cy="81" r="2.4" fill="#268bd2"/><line x1="286.7" y1="81" x2="331.0" y2="81" stroke="#268bd2" stroke-width="1.6" marker-end="url(#joseph-arrow)"/>
    <rect x="335" y="64" width="70" height="34" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="378.4" y1="64" x2="378.4" y2="98" stroke="#93a1a1" stroke-width="1"/>
    <text x="356.7" y="87" font-size="15" fill="#073642" text-anchor="middle">4</text>
    <circle cx="391.7" cy="81" r="2.4" fill="#268bd2"/><line x1="391.7" y1="81" x2="436.0" y2="81" stroke="#268bd2" stroke-width="1.6" marker-end="url(#joseph-arrow)"/>
    <rect x="440" y="64" width="70" height="34" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="483.4" y1="64" x2="483.4" y2="98" stroke="#93a1a1" stroke-width="1"/>
    <text x="461.7" y="87" font-size="15" fill="#073642" text-anchor="middle">5</text>
    <circle cx="496.7" cy="81" r="2.4" fill="#268bd2"/><line x1="496.7" y1="81" x2="541.0" y2="81" stroke="#268bd2" stroke-width="1.6" marker-end="url(#joseph-arrow)"/>
    <rect x="545" y="64" width="70" height="34" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="588.4" y1="64" x2="588.4" y2="98" stroke="#93a1a1" stroke-width="1"/>
    <text x="566.7" y="87" font-size="15" fill="#073642" text-anchor="middle">6</text>
    <circle cx="601.7" cy="81" r="2.4" fill="#268bd2"/><line x1="601.7" y1="81" x2="646.0" y2="81" stroke="#268bd2" stroke-width="1.6" marker-end="url(#joseph-arrow)"/>
    <rect x="650" y="64" width="70" height="34" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="693.4" y1="64" x2="693.4" y2="98" stroke="#93a1a1" stroke-width="1"/>
    <text x="671.7" y="87" font-size="15" fill="#073642" text-anchor="middle">7</text>
    <circle cx="706.7" cy="81" r="2.4" fill="#268bd2"/>
    <path d="M706.7,81 H735 V158 H45 V102" fill="none" stroke="#268bd2" stroke-width="1.6" marker-end="url(#joseph-arrow)"/>
    <text x="20" y="182" font-size="11" fill="#586e75">7 人、m=3: 出列 3 6 2 7 5 1 4, 幸存 4；尾结点 next 指回头结点</text>
  </g>
</svg>

<div style="margin-top:6px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;font-size:0.9em;">
<b>一轮操作 (m = 3):</b> prev 走 m-1=2 步 (7 → 1 → 2)；<code>p = prev-&gt;next</code> (3)；输出 3，绕过 p，<code>free(p)</code>，prev 不动；直到 <code>prev-&gt;next == prev</code>.
</div>
<div style="margin-top:4px;font-size:0.85em;color:#586e75;">结点分两格：左 <code>value</code>，右 <code>next</code>；箭头从 next 格出发.</div>

---

<!-- slide data-notes="" -->

##### 约瑟夫问题 · 参考代码

---

<style>.joseph-ref pre{font-size:14px;line-height:1.02;padding:3px 7px;}.joseph-ref pre code{max-height:none;padding:2px 4px;}.joseph-ref .p2 pre.line-numbers{counter-reset:linenumber 30;}</style>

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
  struct node *head = NULL, *p, *prev;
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
    p->next = head;
    head = p;
  }

```

</div>

<div class="p2" style="flex:1;">

```C{.line-numbers}
  prev = head;                       /* 找尾结点, 连成环 */
  while (prev->next != NULL) {
    prev = prev->next;
  }
  prev->next = head;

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
<b>关键:</b> 建环用<b>头插法</b> (倒着插, 正着报); 尾结点从 <code>head</code> 走到 <code>next == NULL</code>.<br>
出列后 <code>prev</code> <b>不要动</b>——它正好是下一个报数者的前一个.
</div>

---


<!-- slide data-notes="" -->

##### 程序: 维护运动员名单 (改进版)

---

<div style="font-size:0.70em;line-height:1.38;text-align:left;">

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>关键:</b> <code>struct player</code> 里加 <code>next</code> 指针；链表版不限数量，可按姓名/积分有序插入.
</div>

<div style="display:flex;align-items:flex-start;gap:20px;margin-top:8px;">

<div style="flex:1.08;min-width:0;">

<div class="col-label">结构体: 在 13-1 基础上加 next</div>

```C
#define NAME_LEN 25

struct player {
  char name[NAME_LEN+1];
  int age;
  char gender;
  char sport;
  int score;
  struct player *next;   /* 新增: 指向下一个结点 */
};
```

<div style="margin-top:5px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>头指针:</b> <code>struct player *head = NULL;</code><br>
<code>head</code> 存第一个运动员结点的地址（门牌号）；<code>NULL</code> = 空名单.
</div>

</div>

<div style="flex:0.92;min-width:0;">

<div class="col-label">程序怎么改</div>

<div style="padding:6px 10px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<div><b>① 结构体:</b> 加 <code>struct player *next</code>.</div>
<div style="margin-top:4px;"><b>② 头指针:</b> <code>head</code> 指向第一个运动员结点.</div>
<div style="margin-top:4px;"><b>③ 多数函数:</b> 与 13-1 相似，把“数组遍历”换成“顺着 <code>next</code> 走”.</div>
<div style="margin-top:4px;"><b>④ 查找 / 插入:</b> <code>find_player</code>、<code>add_player</code> 按链表重写（后续练习）.</div>
</div>

<div style="margin-top:6px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>点睛:</b> 数组连续存放；链表结点不连续，靠 <code>next</code> 存的地址（门牌号）串起来.
</div>

</div>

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

<a href="vscode://file/Users/yangyibiao/Documents/Seafile/GitRepo/yangyibiao.github.io/cpl/slides/12-linked-list/code/struct-linked/skeleton.c" style="display:inline-block;margin-top:8px;padding:5px 14px;background:#268bd2;color:#fff;border-radius:6px;font-size:0.85em;text-decoration:none;">⚡ 在 VS Code 中打开 skeleton.c</a>

<svg viewBox="0 0 440 195" style="display:block;width:680px;max-width:100%;height:auto;flex-shrink:0;margin:0 auto;" role="img" aria-label="链表反转前后指针变化">
  <defs>
    <marker id="ll-rev-arrow" viewBox="0 0 10 10" refX="9" refY="5" markerWidth="5" markerHeight="5" orient="auto">
      <path d="M0,0 L10,5 L0,10 Z" fill="#268bd2"/>
    </marker>
  </defs>
  <g font-family="LXGWWenKai, 'Noto Sans SC', sans-serif">
    <text x="8" y="22" font-size="12" font-weight="700" fill="#586e75">反转前</text>
    <text x="10" y="62" font-size="11" fill="#859900">head</text>
    <line x1="42" y1="58" x2="84" y2="58" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-rev-arrow)"/>
    
    <rect x="88" y="42" width="64" height="32" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="127.7" y1="42" x2="127.7" y2="74" stroke="#93a1a1" stroke-width="1"/>
    <text x="107.8" y="63" font-size="14" fill="#073642" text-anchor="middle">1</text>
    <circle cx="139.8" cy="58" r="2.4" fill="#268bd2"/><line x1="139.8" y1="58" x2="184" y2="58" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-rev-arrow)"/>
    <rect x="188" y="42" width="64" height="32" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="227.7" y1="42" x2="227.7" y2="74" stroke="#93a1a1" stroke-width="1"/>
    <text x="207.8" y="63" font-size="14" fill="#073642" text-anchor="middle">2</text>
    <circle cx="239.8" cy="58" r="2.4" fill="#268bd2"/><line x1="239.8" y1="58" x2="284" y2="58" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-rev-arrow)"/>
    <rect x="288" y="42" width="64" height="32" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="327.7" y1="42" x2="327.7" y2="74" stroke="#93a1a1" stroke-width="1"/>
    <text x="307.8" y="63" font-size="14" fill="#073642" text-anchor="middle">3</text>
    <circle cx="339.8" cy="58" r="2.4" fill="#268bd2"/><line x1="339.8" y1="58" x2="360" y2="58" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-rev-arrow)"/><text x="366" y="62" font-size="11" fill="#93a1a1">NULL</text>
    <text x="10" y="92" font-size="10" fill="#268bd2">prev = NULL</text>
    <text x="120" y="92" font-size="10" fill="#859900" text-anchor="middle">cur</text>
    <text x="220" y="92" font-size="10" fill="#b58900" text-anchor="middle">next</text>

    <text x="8" y="112" font-size="12" font-weight="700" fill="#586e75">反转后</text>
    <text x="10" y="152" font-size="11" fill="#859900">head</text>
    <line x1="42" y1="148" x2="84" y2="148" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-rev-arrow)"/>
    
    <rect x="88" y="132" width="64" height="32" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="127.7" y1="132" x2="127.7" y2="164" stroke="#93a1a1" stroke-width="1"/>
    <text x="107.8" y="153" font-size="14" fill="#073642" text-anchor="middle">3</text>
    <circle cx="139.8" cy="148" r="2.4" fill="#268bd2"/><line x1="139.8" y1="148" x2="184" y2="148" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-rev-arrow)"/>
    <rect x="188" y="132" width="64" height="32" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="227.7" y1="132" x2="227.7" y2="164" stroke="#93a1a1" stroke-width="1"/>
    <text x="207.8" y="153" font-size="14" fill="#073642" text-anchor="middle">2</text>
    <circle cx="239.8" cy="148" r="2.4" fill="#268bd2"/><line x1="239.8" y1="148" x2="284" y2="148" stroke="#268bd2" stroke-width="1.6" marker-end="url(#ll-rev-arrow)"/>
    <rect x="288" y="132" width="64" height="32" rx="5" fill="#fdf6e3" stroke="#93a1a1" stroke-width="1.5"/>
    <line x1="327.7" y1="132" x2="327.7" y2="164" stroke="#93a1a1" stroke-width="1"/>
    <text x="307.8" y="153" font-size="14" fill="#073642" text-anchor="middle">1</text>
    <circle cx="339.8" cy="148" r="2.4" fill="#268bd2"/><line x1="339.8" y1="148" x2="360" y2="148" stroke="#93a1a1" stroke-width="1.4" marker-end="url(#ll-rev-arrow)"/><text x="366" y="152" font-size="11" fill="#93a1a1">NULL</text>
    <text x="8" y="186" font-size="10.5" fill="#dc322f">先把 next 存下来, 再改箭头——顺序反了会丢结点</text>
  </g>
</svg>

<div style="margin-top:4px;font-size:0.85em;color:#586e75;">结点分两格：左 <code>value</code>，右 <code>next</code>；箭头从 next 格出发.</div>

---


<!-- slide data-notes="" -->

##### 参考实现: 链表反转与有序合并

---

<div class="rev-ref" style="font-size:0.70em;line-height:1.27;text-align:left;">

<style>.rev-ref pre code{font-size:14px!important;line-height:1.2!important;max-height:none!important;overflow:visible!important;}</style>

<div style="padding:5px 9px;background:#eef4e6;border-left:4px solid #859900;border-radius:4px;">
<b>先自己写，再对照参考实现；</b>卡住了就回上一页看要点.
</div>

<div style="display:flex;align-items:flex-start;gap:18px;margin-top:8px;">

<div style="flex:1;min-width:0;">

<div class="col-label">reverse: 反转链表</div>

```C
struct node *reverse(struct node *head)
{
    struct node *prev = NULL;
    struct node *cur = head;
    while (cur != NULL) {
        struct node *next = cur->next;  /* ① 先保存下一个地址 */
        cur->next = prev;               /* ② 反转方向 */
        prev = cur;                     /* ③ prev 前移 */
        cur = next;                     /* ④ cur 前移 */
    }
    return prev;                        /* 新的头指针 */
}
```

<div style="margin-top:5px;padding:5px 9px;background:#fdf6e3;border-left:4px solid #b58900;border-radius:4px;">
<b>每轮四步:</b> 存 <code>next</code> → 改方向 → <code>prev</code> 前移 → <code>cur</code> 前移；最后 <code>prev</code> 是新 <code>head</code>.
</div>

</div>

<div style="flex:1;min-width:0;">

<div class="col-label">merge_sorted: 合并两个有序链表</div>

```C
struct node *merge_sorted(struct node *a, struct node *b)
{
    struct node dummy = {0, NULL};   /* 哨兵结点, 简化插头 */
    struct node *tail = &dummy;

    while (a != NULL && b != NULL) {
        if (a->value <= b->value) {
            tail->next = a;
            a = a->next;
        } else {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
    }
    tail->next = (a != NULL) ? a : b;  /* 接上剩余部分 */
    return dummy.next;                  /* 新的头指针 */
}
```

<div style="margin-top:5px;padding:5px 9px;background:#f7f9fc;border-left:4px solid #268bd2;border-radius:4px;">
<b>只改指针:</b> 不新建结点；较小的接 <code>tail</code> 后，最后接剩余段，返回 <code>dummy.next</code>.
</div>

</div>

</div>

<div style="margin-top:6px;padding:5px 9px;background:#fff4f2;border-left:4px solid #dc322f;border-radius:4px;">
<b>对照 <code>skeleton.c</code>:</b> <code>reverse</code> 返回 <code>prev</code>（新 <code>head</code>）；<code>merge_sorted</code> 返回 <code>dummy.next</code>；调用者要 <code>head = ...</code> 接住.
</div>

</div>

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

