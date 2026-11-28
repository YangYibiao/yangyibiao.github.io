---
presentation:
  width: 1280
  height: 720
  margin: 0
  center: false
  transition: "convex"
  enableSpeakerNotes: true
  slideNumber: "c/t"
  navigationMode: "linear"
---

@import "../../css/font-awesome-4.7.0/css/font-awesome.css"
@import "../../css/theme/solarized.css"
@import "../../css/logo.css"
@import "../../css/font.css"
@import "../../css/color.css"
@import "../../css/margin.css"
@import "../../css/table.css"
@import "../../css/main.css"
@import "../css/cpp.css"
@import "../../plugin/zoom/zoom.js"
@import "../../plugin/customcontrols/plugin.js"
@import "../../plugin/customcontrols/style.css"
@import "../../plugin/chalkboard/plugin.js"
@import "../../plugin/chalkboard/style.css"
@import "../../plugin/menu/menu.js"


<!-- slide data-notes="" -->

<div class="bottom20"></div>

# 高级程序设计（C++）

<hr class="width50 center">

## 总复习与答疑

<div class="bottom8"></div>

### 计算机学院 &nbsp;&nbsp; 杨已彪

#### [yangyibiao@nju.edu.cn](mailto:yangyibiao@nju.edu.cn)


<!-- slide data-notes="" -->

##### 本讲提纲

---

<div class="cols">

<div class="col">

**知识地图与工具**

- 三条主线与三种能力
- 现代 C++ 工具速览
- 对象生命周期与资源管理
- 继承、多态与接口

</div>

<div class="col">

**考前查漏**

- STL 与泛型
- 并发与常见错误
- 易错点清单
- 模拟题与参考答案

</div>

</div>

<div class="keypoint">
<span class="label">目标</span>
把一学期学到的语言机制串成一张图，查漏补缺，带着问题来答疑。
</div>

---
<!-- slide data-notes="" -->

##### 课程知识地图

---

<div class="flow">
<div class="flow-step"><strong>抽象</strong>类与对象<br>封装 / 接口</div>
<div class="flow-arrow">→</div>
<div class="flow-step"><strong>生命周期</strong>构造 / 析构<br>拷贝 / 移动 / RAII</div>
<div class="flow-arrow">→</div>
<div class="flow-step"><strong>复用</strong>继承 / 组合<br>多态 / 接口</div>
<div class="flow-arrow">→</div>
<div class="flow-step"><strong>泛型</strong>模板 / STL<br>算法 / Lambda</div>
<div class="flow-arrow">→</div>
<div class="flow-step"><strong>工程</strong>异常 / 内存安全<br>并发 / 声明式</div>
</div>

<div class="cols mt1">

<div class="col">

**三条主线**

- 数据的所有权：谁创建、谁释放
- 类型的边界：接口、继承、多态
- 变化的隔离：封装、泛型、事件

</div>

<div class="col">

**三种能力**

- 写出正确、可编译的代码
- 解释程序为什么这样运行
- 在设计取舍中说明理由

</div>

</div>

<div class="small muted center">
期末考试围绕这三条主线：不只是“会不会写”，而是“是否理解为什么这样写”。
</div>

---


<!-- slide data-notes="" -->

##### 现代 C++ 工具速览

---

<div class="cols">

<div class="col code-sm">

**结构化绑定** <span class="std cxx17">C++17</span>

```cpp
std::map<int, Target> by_id;

for (const auto& [id, target] : by_id) {
    std::cout << id << ": " << target << "\n";
}

auto [it, inserted] =
    by_id.emplace(3, Target(3, "新目标", 2));
```

**`std::optional`** <span class="std cxx17">C++17</span>

```cpp
std::optional<Target> find_target(int id);

if (auto t = find_target(1)) {
    t->print();
} else {
    std::cout << "not found\n";
}
```

</div>

<div class="col code-sm">

**`std::filesystem`** <span class="std cxx17">C++17</span>

```cpp
namespace fs = std::filesystem;

if (!fs::exists("targets.txt")) {
    std::cout << "no data file\n";
}

for (const auto& entry :
     fs::directory_iterator(".")) {
    std::cout << entry.path() << "\n";
}
```

**`std::string_view`** <span class="std cxx17">C++17</span>

```cpp
void print_name(std::string_view name) {
    std::cout << name << "\n";
}

print_name("MiniBuild");
```

</div>

</div>

<div class="tip">
<span class="label">使用边界</span>
这些工具适合简化“可选值、文件路径、只读字符串、键值遍历”等常见场景；不要为了用新特性而改变清晰的接口。<code>string_view</code> 不拥有字符数据，不能返回指向局部字符串的 view。
</div>

---

<!-- slide data-notes="" -->

##### 复习一：对象生命周期

---

<div class="table-sm">

| 阶段 | 发生什么 | 你要保证 |
| :-- | :-- | :-- |
| 构造 | 分配空间、初始化成员、执行函数体 | 对象返回时满足不变量 |
| 使用 | 调用成员函数 | 不访问已销毁对象 |
| 拷贝 | 拷贝构造 / 赋值 | 深拷贝资源，处理自赋值 |
| 移动 | 移动构造 / 赋值 | 源对象置空、`noexcept` |
| 析构 | 释放资源 | 不抛异常、不重复释放 |

</div>

<div class="cols mt1">

<div class="col">

**三法则 / 五法则**

析构、拷贝构造、拷贝赋值（+ 移动构造、移动赋值）通常要一起考虑。

</div>

<div class="col">

**Rule of Zero**

优先让成员（容器、智能指针）管理资源，类本身不写析构/拷贝/移动。

</div>

</div>

---


<!-- slide data-notes="" -->

##### 复习二：继承与多态

---

<div class="cols">

<div class="col">

**继承**

- `public` 继承表达 is-a
- 构造：基类 → 成员 → 派生
- 析构：派生 → 成员 → 基类
- 名字隐藏、对象切片、菱形继承

</div>

<div class="col">

**多态**

- `virtual` + 指针/引用
- `override` 让编译器检查签名
- 虚析构保证正确释放
- 抽象类定义接口
- 少用 `dynamic_cast`，多用虚函数

</div>

</div>

<div class="pitfall">
<span class="label">高频错误</span>
① 基类析构非虚；② 派生类漏 <code>override</code> / 签名不一致；③ 按值传递导致切片；④ 在构造/析构中调用虚函数。
</div>

---


<!-- slide data-notes="" -->

##### 复习三：资源管理与 STL

---

<div class="cols">

<div class="col">

**资源管理**

- RAII：构造获取、析构释放
- `unique_ptr` 独占，`shared_ptr` 共享，`weak_ptr` 观察
- 不要用同一裸指针构造多个 `shared_ptr`
- 避免循环引用
- 容器/字符串/文件流都是 RAII

</div>

<div class="col">

**STL**

- `vector` 默认；`list` 频繁中间增删；`map` 有序查找
- 算法接迭代器区间 `[first, last)`
- 比较器必须严格弱序
- `erase` + `remove_if`；注意迭代器失效
- Lambda 捕获注意生命周期

</div>

</div>

<div class="keypoint">
<span class="label">共同点</span>
资源管理与 STL 都在回答同一个问题：<strong>谁拥有、谁释放、什么时候失效</strong>。
</div>

---


<!-- slide data-notes="" -->

##### 复习四：并发

---

<div class="cols">

<div class="col">

**线程**

- `std::thread` 创建即运行
- `join` 等待，`detach` 放养
- 参数默认按值复制
- 线程对象析构前必须 `join`/`detach`

</div>

<div class="col">

**同步**

- 数据竞争是未定义行为
- `mutex` + `lock_guard`
- 临界区尽量小
- 条件变量必须带谓词
- 死锁：统一加锁顺序 / `scoped_lock`
- 原子操作只适合单变量

</div>

</div>

<div class="motto mt1">
并发编程的第一原则：<strong>能不共享就不共享</strong>；必须共享时，用清晰的同步策略保护它。
</div>

---


<!-- slide data-notes="" -->

##### 易错点清单

---

<div class="cols">

<div class="col">

**语言机制**

- `const` 成员函数修改成员
- 拷贝构造参数不写引用
- 赋值忘记自赋值检查
- 移动后继续使用源对象
- 返回局部变量引用
- `new[]` 配 `delete`
- 基类析构非虚
- 按值传递导致切片
- `override` 签名不一致

</div>

<div class="col">

**工程实践**

- 头文件定义非 `inline` 函数
- 模板定义放 `.cpp`
- `map[]` 意外插入
- 迭代器失效
- 比较器不满足严格弱序
- 条件变量不用谓词
- 持锁执行耗时操作
- `detach` 后访问局部变量
- 异常路径资源泄漏

</div>

</div>

<div class="small muted center">
考前逐条自查：能说出“为什么错、怎么改、如何避免”，比背结论更有效。
</div>

---


<!-- slide data-notes="" -->

##### 模拟题 1：概念辨析

---

1. 为什么基类的析构函数通常要声明为 `virtual`？不声明时通过基类指针 `delete` 会发生什么？

2. 拷贝构造与拷贝赋值的区别是什么？三法则为什么要求它们一起出现？

3. `unique_ptr` 与 `shared_ptr` 的所有权模型有何不同？各自适合什么场景？

4. 什么是数据竞争？`mutex`、`atomic`、条件变量分别解决什么问题？

---


<!-- slide data-notes="" -->

##### 模拟题 2：代码阅读

---

<div class="cols">

<div class="col-55 code-sm">

```cpp
class Base {
public:
    Base() { f(); }
    virtual void f() { std::cout << "B"; }
    ~Base() { f(); }
};

class Derived : public Base {
public:
    void f() override { std::cout << "D"; }
};

int main() {
    Derived d;
}
```

</div>

<div class="col-45">

<div class="card">

<div class="card-title">问题</div>

1. 程序输出什么？
2. 为什么不是 `DD`？
3. 如果把 `~Base` 改为 `virtual`，输出会变吗？
4. 这段代码还有什么潜在问题？

</div>

<div class="tip">
<span class="label">提示</span>
构造/析构期间，对象的动态类型是当前正在构造/析构的层次；虚调用不会分派到尚未构造或已经销毁的派生类部分。
</div>

</div>

</div>

---


<!-- slide data-notes="" -->

##### 模拟题 3：设计题

---

<div class="cols">

<div class="col-55">

<div class="card">

<div class="card-title">题目</div>

设计一个 `Shape` 体系：

- 抽象基类 `Shape`，提供 `area()`、`draw()`、虚析构
- `Circle`、`Rectangle`、`Triangle` 派生
- 一个 `ShapeList` 拥有多个图形（使用 `unique_ptr`）
- 提供 `total_area()` 与 `draw_all()`
- 新增图形类型时，`ShapeList` 不需要修改

要求画出类图，说明：

1. 为什么用抽象类而不是 `switch`
2. 为什么用 `unique_ptr` 而不是裸指针
3. 如果图形需要复制，如何设计

</div>

</div>

<div class="col-45">

<div class="card">

<div class="card-title">评分点</div>

- 接口稳定、职责清晰
- 虚析构、`override` 正确
- 所有权明确
- 扩展新类型不改高层代码
- 能解释组合/继承的选择

</div>

<div class="tip">
<span class="label">提示</span>
<code>ShapeList</code> 是“拥有”图形，不是“是一种”图形；用组合 + <code>unique_ptr</code>，不要继承 <code>vector</code>。
</div>

</div>

</div>

---


<!-- slide data-notes="" -->

##### 参考答案要点

---

<div class="cols">

<div class="col">

**模拟题 1**

- 虚析构：通过基类指针删除派生对象时，保证派生类析构执行
- 拷贝构造：初始化新对象；拷贝赋值：覆盖已有对象
- 三法则：三者共同定义资源所有权
- `unique_ptr` 独占、零开销；`shared_ptr` 共享、引用计数
- 数据竞争：并发访问共享数据且至少一个写；`mutex` 保护临界区，`atomic` 保护单变量，条件变量等待状态

</div>

<div class="col">

**模拟题 2**

- 输出 `BB`（构造 `Base` 时调用 `Base::f`，析构 `Base` 时也调用 `Base::f`）
- 构造/析构期间不进行派生类分派
- 把析构改为 `virtual` 仍输出 `BB`；虚析构解决的是“删除时调用派生析构”，不改变基类构造/析构中的调用
- 潜在问题：在构造/析构中调用虚函数；基类析构非虚（若通过基类指针删除）

</div>

</div>

<div class="small muted center mt1">
模拟题 3 的答案不唯一，重点看接口、所有权、扩展性与解释是否自洽。
</div>

---


<!-- slide data-notes="" -->

##### 课程总结：从语法到设计

---

<div class="cols">

<div class="col">

<div class="card">

<div class="card-title">学会</div>

- 用类封装不变量
- 用继承表达 is-a，用组合表达 has-a
- 用虚函数实现稳定接口
- 用 RAII/智能指针管理资源
- 用 STL/模板复用算法
- 用同步机制安全并发

</div>

</div>

<div class="col">

<div class="card">

<div class="card-title">理解</div>

- 每种机制解决什么问题
- 代价是什么
- 什么时候不该用
- 对象何时生、何时死、谁拥有
- 错误如何表达与传播

</div>

</div>

<div class="col">

<div class="card">

<div class="card-title">继续</div>

- 读标准库源码与文档
- 学习 CMake、测试框架
- 了解 C++20/23 新特性
- 参与开源项目
- 保持“先正确、再优化”

</div>

</div>

</div>

<div class="motto mt1">
高级程序设计的高级，不在于用了多少语法，而在于<strong>能否用合适的抽象控制复杂度，并对自己的设计负责</strong>。
</div>

---


<!-- slide data-notes="" -->

#####

---

<div class="bottom20"></div>

<hr class="width50 center">

## 课程结束，谢谢大家

<div class="bottom8"></div>

### 保持好奇，持续构建
