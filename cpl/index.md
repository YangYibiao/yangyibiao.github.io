@import "css/theme/solarized.css"
@import "css/index.css"

## 智能程序设计（C语言）<span style="font-weight:900">2026</span> 秋

---

#### 概况

授课：杨已彪 _yangyibiao@nju.edu.cn_

- **2026学年：60 学时理论，第 1 ~ 15 周，每周两次（周二、周三各 2 节，每节 50 分钟）**
- **放假调休：中秋 9/25 ~ 9/27；国庆 10/1 ~ 10/7；9/20（周日）、10/10（周六）为调休上课日，课程按节次顺序进行**
- **第一学期：2026/8/24 ~ 2027/1/10（上课至 12/27，考试周 12/28 ~ 1/10）**


<div class="top-2"></div>

#### 考核

- 平时成绩 20%：在线OJ系统闯关
- 期末项目 20%：跨学科智能应用开发（代码 + 答辩 + 技术文档）
- 课程考试 60%：闭卷机试（语法基础、算法设计和智能应用）

#### 课件

在线浏览，Space 翻页，Esc 导航，可能需{==科学上网==}才能打开

课件按教学周陆续发布

<div class="threelines outline head-highlight">

|        |              讲义                | 内容                           |
| :----: | :--                             | :--                            |
| 第1周 | [课程介绍](slides/1-intro/1-0-intro.html) | 课程介绍 |
|   ^   | [入门](slides/1-intro/1-1-programming-and-c.html) | 程序设计与C语言入门（课前阅读） |
|   ^   | [初识C程序](slides/1-intro/1-2-first-c-program.html) | 初识C程序：Hello World 与 C 程序结构 |
|   ^   | [C 语言历史与 AI](slides/1-intro/1-3-c-and-ai.html) | C 语言历史与人工智能（自学） |
|   ^   | [变量与基本数据类型](slides/1-intro/1-4-variable-and-assignment.html) | 变量与基本数据类型 |
|   ^   | [上手: 开发环境与 AI 工具](slides/1-intro/1-5-environment-ai.html) | 开发环境与 AI 工具（安装、编译运行、调试、AI 规范）—— ==上机课 / 课后自学== |
| 第2周 | [数据类型深化](slides/2-types-io/2-1-types-deep-dive.html) | 数据类型深化 |
|   ^   | [格式化输入输出](slides/2-types-io/2-2-formatted-io.html) | 格式化输入输出 |
|   ^   | [运算符和表达式](slides/2-types-io/2-3-operators-expressions.html) | 运算符和表达式 |
| 第3周 | [类型转换与未定义行为](slides/3-selection-arrays/3-1-conversion.html) | 类型转换与未定义行为 |
|   ^   | [for 语句基础](slides/3-selection-arrays/3-2-for-basics.html) | for 语句基础：形式、常见用法与 C99 for |
|   ^   | [一维数组初步](slides/3-selection-arrays/3-3-arrays-basics.html) | 一维数组初步：声明、下标、遍历、初始化与越界 |
|   ^   | [选择结构 (上)](slides/3-selection-arrays/3-4-selection-i.html) | 选择结构（上）：if/else、逻辑表达式 |
|   ^   | [选择结构 (下)](slides/3-selection-arrays/3-5-selection-ii.html) | 选择结构（下）：级联 if、switch、条件表达式 |
| 第4周 | [循环结构 (上)](slides/4-loops/4-1-loops-i.html) | 循环结构（上）：while/do、break/continue |
|   ^   | [循环结构 (下)](slides/4-loops/4-2-loops-ii.html) | 循环结构（下）：嵌套循环与综合案例 |
| 第5周 | [二维数组与矩阵运算](slides/5-arrays-applications/5-1-arrays-2d.html) | 二维数组与矩阵运算 |
|   ^   | [排序与查找](slides/5-arrays-applications/5-2-sorting-searching.html) | 排序、顺序查找、二分查找 |
|   ^   | [循环习题课](slides/5-arrays-applications/5-3-loops-practice.html) | 循环习题/课后练习 |
|   ^   | [一维数组应用](slides/5-arrays-applications/5-4-array-applications.html) | 一维数组应用：查重、进制、查表、回文等 |
| 第6周 | [函数 (上)](slides/6-functions/6-1-functions-i.html) | 函数（上） |
|   ^   | [函数 (下)](slides/6-functions/6-2-functions-ii.html) | 函数（下）：函数化改造 + 数组作参数 |
| 第7周 | [递归](slides/7-recursion-struct-basics/7-1-recursion.html) | 递归：函数调用栈、作用域、执行过程、Hanoi 与分治 |
|   ^   | [结构体基础](slides/7-recursion-struct-basics/7-2-struct-basics.html) | 结构体基础：定义、内存布局、初始化、访问与 typedef |
| 第8周 | [指针 (上)](slides/8-pointers/8-1-pointers-i.html) | 指针（上）：概念、& 与 *、赋值 |
|   ^   | [指针 (下)](slides/8-pointers/8-2-pointers-ii.html) | 指针（下）：传址调用、const 与返回值 |
|   ^   | [指针与数组 (上)](slides/8-pointers/8-3-pointer-arrays-i.html) | 指针与数组（上）：算术运算、* 与 ++ |
| 第9周 | [动态内存](slides/9-dynamic-memory-strings/9-1-dynamic-memory.html) | 动态内存：malloc/free、泄漏与悬空指针 |
|   ^   | [字符指针与字符串处理](slides/9-dynamic-memory-strings/9-2-strings.html) | 字符指针与字符串处理：字符数组、字符指针、string.h |
| 第10周 | [指针与数组 (下)](slides/10-pointer-arrays-funcs/10-1-pointer-arrays-ii.html) | 指针与数组（下）：数组名、数组实参、多维数组 |
|   ^   | [指针数组与函数指针](slides/10-pointer-arrays-funcs/10-2-pointer-arrays-funcs.html) | 指针数组与函数指针：qsort/bsearch、多级指针 |
| 第11周 | [结构体进阶](slides/11-struct/11-1-struct-enum-union.html) | 结构体进阶：枚举、联合、const、嵌套与内存布局 |
| 第12周 | [链表 (一)](slides/12-linked-list/12-1-linked-list-i.html) | 链表（一）：结点、建表与基本操作 |
|   ^   | [链表 (二)](slides/12-linked-list/12-2-linked-list-ii.html) | 链表（二）：综合应用（约瑟夫、反转/合并） |
| 第13周 | [文件操作](slides/13-files/13-1-files.html) | 文件操作：文件与流、打开/关闭、读写定位 |
| 第14周 | [多文件组织](slides/14-multi-file/14-1-multi-file.html) | 多文件组织：预处理、宏、头文件、编译链接与 Makefile |
| 第15周 | [总复习与答疑](slides/15-review/15-1-review.html)<br>[专项训练题（考试风格）](slides/15-review/15-2-practice.html)<br>[专项训练题（进阶）](slides/15-review/15-4-practice-advanced.html) | 总复习与答疑：知识地图、易错点、模拟题、考试风格训练 |

</div>

#### 课堂任务设计

每讲围绕 2–4 个短小的代码补全任务展开：先补全、再纠错、最后独立实现。任务页只给骨架、样例和验收标准，参考实现单独成页。

- 补全代码：条件、循环体、表达式、函数体
- 纠错与预测：找 bug、预测输出、画内存变化
- 独立实现：从空文件写一个小函数或小工具

#### 阶段检查点

- 第4周：能用数组 + 分支/循环完成统计、菜单等小程序
- 第5周：能用数组 + 循环完成排序、查找
- 第7周：能把程序拆成函数，理解调用栈与递归，掌握结构体基础
- 第10周：能用指针、动态内存与字符串完成文本处理
- 第12周：能用结构体与链表组织数据
- 第13周：能用文件完成数据读写，完成小型综合程序

#### 教材

《C语言程序设计教程》 姜恒远主编，高等教育出版社，2010（ISBN 9787040302769）

#### 参考教材

[_C语言程序设计现代方法 第二版 修订版_](book/C语言程序设计现代方法-第二版.pdf) <br>K.N. King 著，吕秀峰、黄倩 译

#### 在线评测系统

[http://172.28.223.3/](http://172.28.223.3/)（仅校园网内访问，请用学号注册，[使用说明](OJ平台使用说明.pdf)）


<!-- #### 答疑相关

1. [如何提问](slides/smartquestion.html)
2. [共性问题](slides/commonquestion.html) -->

<!-- #### 答疑安排

[https://docs.cpl.icu/#/qa](https://docs.cpl.icu/#/qa) -->


