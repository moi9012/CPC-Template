# Python 竞赛使用技巧（Python for Competitive Programming）

## 1. Python 的特点与适用场景

Python 是一种高级解释型编程语言，具有语法简洁、开发效率高、内置功能丰富等特点。

**优点：**
- **编程速度快：** 语法简洁，代码量少，适合快速实现简单算法。
- **自动 BigInteger：** `int` 原生支持任意精度整数，无须手动实现高精度运算。
- **内置数据结构丰富：** 提供 `list`、`tuple`、`set`、`dict` 等常用容器。
- **字符串处理方便：** 提供丰富的字符串操作方法。
- **无需显式声明类型：** 变量类型由赋值内容决定。

**缺点：**
- 运行速度通常慢于 C++。
- 内存占用通常更大。
- 递归深度存在限制。
- 部分底层数据结构和性能优化不如 C++ 灵活。

**适用场景：**

当题目代码较短、变量名数量较少、算法实现简单时，可以考虑使用 Python，以提高编程效率。

尤其适合数学计算、简单模拟、字符串处理、排序、贪心以及大整数运算等问题。

对于数据规模较大、循环次数较多或时间限制严格的题目，通常优先考虑 C++。

---

## 2. 输入与数据类型转换（Input & Type Conversion）

Python 使用 `input()` 读取一行字符串，配合 `split()` 和 `map()` 可以快速处理竞赛输入。

```python
n = int(input())                       # 读取一个整数
a, b = map(int, input().split())       # 读取两个整数
a = list(map(int, input().split()))    # 读取整数数组
s = input()                            # 读取字符串
```

**常用函数：**

| 函数 | 作用 |
|---|---|
| `input()` | 读取一行字符串 |
| `split()` | 按空白字符分割字符串 |
| `map(int, x)` | 将可迭代对象中的元素转换为整数 |
| `int(x)` | 转换为整数 |
| `float(x)` | 转换为浮点数 |
| `str(x)` | 转换为字符串 |
| `list(x)` | 转换为列表 |
| `tuple(x)` | 转换为元组 |
| `set(x)` | 转换为集合 |

当输入数据量较大时，可以使用：

```python
import sys
a = list(map(int, sys.stdin.buffer.read().split()))
```

一次性读取全部输入，减少输入操作的开销。

### Python 的大整数

Python 的 `int` 支持任意精度整数，不受固定 32 位或 64 位整数范围的限制。

```python
a = 10 ** 100
b = 10 ** 200
print(a * b)
```

不需要额外使用高精度整数模板，但运算时间和内存仍然受到实际资源限制。

---

## 3. 循环与条件判断（Loops & Conditions）

### (1) for 循环

使用 `range()` 生成整数序列，注意右端点不包含在范围内。

```python
for i in range(n):          # 0 ~ n-1
    pass

for i in range(1, n + 1):   # 1 ~ n
    pass

for i in range(n, 0, -1):   # n ~ 1
    pass
```

也可以直接遍历列表或字符串：

```python
for x in a:
    pass
```

### (2) while 循环

当循环次数不确定时，可以使用 `while`。

```python
while condition:
    pass
```

`while True` 可以构造无限循环，需要配合 `break` 退出。

### (3) break 与 continue

- `break`：直接结束当前循环。
- `continue`：跳过当前循环，进入下一次循环。

### (4) if / elif / else

```python
if condition1:
    pass
elif condition2:
    pass
else:
    pass
```

**常用比较与逻辑运算符：**

| 运算符 | 含义 |
|---|---|
| `==`、`!=` | 等于、不等于 |
| `>`、`<` | 大于、小于 |
| `>=`、`<=` | 大于等于、小于等于 |
| `and` | 逻辑与 |
| `or` | 逻辑或 |
| `not` | 逻辑非 |

Python 支持连续比较，例如 `0 < x < n`。

---

## 4. 输出（Output）

Python 使用 `print()` 输出数据。

### (1) 基本输出

```python
print(x)
print(a, b)                  # 默认使用空格分隔
print(a, b, sep=",")         # 自定义分隔符
```

### (2) 换行原理与用法

`print()` 默认使用 `end="\n"`，即每次输出结束后自动添加换行符。

`\n` 是换行转义字符，表示将输出位置移动到下一行。

```python
print("Hello")               # 默认自动换行
print("A\nB")                # 字符串内部换行
print("A", end="")           # 取消自动换行
print("B")
```

**常用输出技巧：**

```python
print(*a)                    # 输出列表，元素之间默认空格分隔
print(*a, sep="\n")          # 每个元素单独一行
print(f"ans = {ans}")        # f-string 格式化输出
print(f"{x:.2f}")            # 保留两位小数
```

注意：`print("\n")` 会产生两个换行效果，因为字符串自身包含一个换行符，`print()` 默认还会再添加一个换行符。

---

## 5. 常用竞赛技巧（Common Tricks）

```python
a.sort()                     # 原地升序排序
a.sort(reverse=True)         # 原地降序排序
b = sorted(a)                # 返回新的排序列表

mx = max(a)                  # 最大值
mn = min(a)                  # 最小值
s = sum(a)                   # 求和

a, b = b, a                  # 交换变量
```

**列表推导式：**

```python
a = [i for i in range(n)]
```

等价于使用 `for` 循环逐个添加元素，适合简化简单的列表构造。

**enumerate：**

```python
for i, x in enumerate(a):
    pass
```

同时获取列表元素的下标和值。

**常用数据结构：**

| 类型 | 特点 |
|---|---|
| `list` | 动态数组 |
| `tuple` | 不可变序列 |
| `set` | 集合，元素唯一 |
| `dict` | 键值映射 |

---

## 6. Python 对拍（Stress Testing）

在算法竞赛中，通常使用 Python 编写随机数据生成器和对拍脚本，自动调用多个 C++ 程序进行正确性比较。

常见目录结构：

```text
test/
├── A.cpp       # 待测程序 A
├── B.cpp       # 待测程序 B（可选）
├── bf.cpp      # 暴力正确性程序
├── gen.py      # 随机数据生成器
└── check.py    # 自动对拍脚本
```

### (1) 随机数据生成器（gen.py）

```python
import random

n = random.randint(1, 100)
a = [random.randint(1, 1000) for _ in range(n)]

print(n)
print(*a)
```

使用 `random` 模块生成随机测试数据。

### (2) 自动对拍脚本（check.py）

```python
import os

T = 1000
programs = ["A", "B"]

for t in range(1, T + 1):
    # 生成随机数据
    os.system("python3 gen.py > data.in")

    # 运行暴力程序
    os.system("./bf < data.in > bf.out")

    ok = True

    # 依次运行待测程序
    for p in programs:
        os.system(f"./{p} < data.in > {p}.out")

        # 比较输出
        if os.system(f"diff -q {p}.out bf.out > /dev/null") != 0:
            print(f"{p}.cpp Wrong Answer on test {t}!")
            print("Input:")
            os.system("cat data.in")
            ok = False

    if not ok:
        break
else:
    print(f"All {T} tests passed!")
```

**工作流程：**

1. 调用 `gen.py` 生成随机输入。
2. 调用 `bf` 运行暴力程序，得到标准答案。
3. 依次调用 `A`、`B` 等待测程序。
4. 使用 `diff` 比较待测程序与暴力程序的输出。
5. 如果答案不一致，输出错误测试数据并停止。

### (3) 编译与运行

先编译所有 C++ 程序：

```bash
g++ -std=c++17 -O2 A.cpp -o A
g++ -std=c++17 -O2 B.cpp -o B
g++ -std=c++17 -O2 bf.cpp -o bf
```

然后运行：

```bash
python3 check.py
```

### (4) 常用随机数函数

| 函数 | 作用 |
|---|---|
| `random.randint(a, b)` | 生成 `[a, b]` 内的随机整数 |
| `random.random()` | 生成 `[0, 1)` 内的随机浮点数 |
| `random.choice(a)` | 从序列中随机选取一个元素 |
| `random.shuffle(a)` | 原地随机打乱列表 |
| `random.sample(a, k)` | 随机选取 k 个不重复元素 |

**对拍注意事项：**

- `bf.cpp` 必须保证正确，通常使用简单、容易验证的暴力算法。
- 随机数据应覆盖边界情况，例如最小值、最大值、重复元素和特殊输入。
- 发现错误后应保留 `data.in`，方便复现和调试。
- `diff` 会比较空格和换行等字符，格式不同也会判定不一致。
- 建议增加程序超时控制，避免错误程序死循环。
- 可以使用 `random.seed()` 固定随机种子，方便复现测试。
- 对拍只能验证有限的测试样例，不能代替数学证明和复杂度分析。

这里使用 `os.system()` 是为了简化本地对拍流程。更复杂的对拍任务可以使用 `subprocess.run()`，以便检查返回码、捕获错误信息和设置超时时间。

---

## 7. Python 小技巧（Python Tricks）

Python 提供了一些简洁的语法，可以减少代码量，提高竞赛编程效率。

### (1) 连续比较（Chained Comparisons）

Python 支持连续比较，不需要使用 `&&`。

```python
if 0 < x < n:
    pass

if a <= x <= b:
    pass
```

等价于：

```python
if 0 < x and x < n:
    pass
```

### (2) 多变量赋值（Multiple Assignment）

可以同时给多个变量赋值，也可以直接交换变量。

```python
a, b = 1, 2
a, b = b, a                  # 交换变量

x = y = z = 0                # 多个变量赋相同的值
```

注意：`a = b = []` 会让两个变量引用同一个列表，修改其中一个也会影响另一个。

### (3) 列表推导式（List Comprehension）

快速创建列表，代替简单的循环。

```python
a = [i for i in range(n)]
b = [i * i for i in range(n)]
c = [i for i in range(n) if i % 2 == 0]
```

也可以进行二维列表初始化：

```python
a = [[0] * m for _ in range(n)]
```

注意：不要使用 `[[0] * m] * n` 初始化二维数组，否则每一行会引用同一个列表。

### (4) 解包（Unpacking）

使用 `*` 解包列表，使用 `**` 解包字典。

```python
a = [1, 2, 3]
x, y, z = a

print(*a)                    # 输出：1 2 3
print(*a, sep="\n")          # 每个元素单独一行
```

也可以使用 `*` 接收剩余元素：

```python
a, *b, c = [1, 2, 3, 4, 5]
# a = 1, b = [2, 3, 4], c = 5
```

### (5) 三元表达式（Conditional Expression）

可以使用一行表达式完成简单的条件赋值。

```python
ans = a if a > b else b
```

等价于：

```python
if a > b:
    ans = a
else:
    ans = b
```

### (6) enumerate 遍历

同时获取元素下标和值。

```python
for i, x in enumerate(a):
    pass
```

也可以指定起始下标：

```python
for i, x in enumerate(a, 1):
    pass
```

### (7) zip 同时遍历多个序列

```python
for x, y in zip(a, b):
    pass
```

`zip()` 默认按照最短序列的长度停止。

### (8) 集合与字典的快速查找

```python
st = set(a)
if x in st:
    pass

mp = {}
mp[x] = mp.get(x, 0) + 1
```

- `set`：元素唯一，平均情况下查找复杂度为 \(O(1)\)。
- `dict`：键值映射，平均情况下查找复杂度为 \(O(1)\)。
- `get(key, default)`：获取键对应的值，不存在时返回默认值。

### (9) 交换与反转

```python
a.reverse()                  # 原地反转列表
b = a[::-1]                  # 返回反转后的新列表
s = s[::-1]                  # 反转字符串
```

### (10) all 与 any

```python
all(x > 0 for x in a)        # 所有元素都满足条件
any(x > 0 for x in a)        # 至少一个元素满足条件
```

- `all()`：所有条件均为真时返回 `True`。
- `any()`：至少一个条件为真时返回 `True`。

### (11) 常用内置函数

| 函数 | 作用 |
|---|---|
| `abs(x)` | 绝对值 |
| `pow(a, b)` | 计算 \(a^b\) |
| `pow(a, b, mod)` | 计算 \(a^b \bmod mod\) |
| `divmod(a, b)` | 同时获取商和余数 |
| `round(x)` | 四舍五入到指定精度（注意浮点数舍入规则） |
| `len(a)` | 获取长度 |
| `sorted(a)` | 返回排序后的新列表 |
| `reversed(a)` | 返回反向迭代器 |



## 8. 竞赛使用建议（Summary）

| 场景 | 推荐语言 | 原因 |
|---|---|---|
| 简单模拟 | Python | 代码简洁，编写速度快 |
| 字符串处理 | Python | 内置方法丰富 |
| 大整数计算 | Python | `int` 自动支持任意精度 |
| 简单数学问题 | Python | 实现方便 |
| 大规模复杂算法 | C++ | 运行效率更高 |
| 极限时间复杂度题目 | C++ | 更适合性能优化 |
| 随机数据生成与对拍 | Python | 调用程序和处理数据方便 |

**总结：**

Python 在算法竞赛中的核心优势是编程速度快、语法简洁、内置数据结构丰富以及自动 BigInteger。

当题目代码很短、变量名数量较少、实现逻辑简单时，可以考虑使用 Python；当题目数据规模较大、算法复杂或时间限制严格时，则更推荐 C++。

此外，Python 非常适合作为竞赛辅助工具，用于随机数据生成、自动对拍和测试脚本编写。

合理选择编程语言，可以在保证正确性的同时，提高竞赛解题效率。
