# Devoir-1-12 · 集合（Ensemble）抽象数据类型

> 用 C 实现一个「集合」ADT：动态数组存储 + 有序 / 无序两套插入、查找、交并集操作。

## 简介

这是法国计算机课程的第一次作业（`Devoir 1`），用 C 手工实现一个集合结构体，
并同时给出「无序版」和「有序版」两套算法，方便对比时间复杂度。
代码注释是法语与中文混排，保留了当时的学习痕迹。

## 数据结构

```c
typedef struct {
    int NbEMax;  // 最大容量（分配的长度）
    int NbE;     // 当前元素个数
    int *tab;    // 元素数组
} Ensemble;
```

集合内部**始终有序且去重**：所有构造入口都会先 `qsort` 再压缩重复元素
（见 `arraytoEnsemble`），因此有序版的二分查找（`findOrder`）可以直接用。

## 实现的函数

| 函数 | 作用 |
| --- | --- |
| `dynamicMemoryAllocationArray` / `dynamicMemoryAllocationEnsemble` | 动态分配数组 / 初始化为全 0 的 `Ensemble` |
| `freeEnsemble` | 释放内部数组 |
| `printEnsemble` | 按 `[1, 2, 3 ]` 格式打印 |
| `arraytoEnsemble` | 从数组构造集合（排序 + 去重） |
| `insertDisorder` | 尾部插入 |
| `insertOrder` | 按序插入（找到位置后整体后移） |
| `findDisorder` | 线性查找，返回 1/0 |
| `findOrder` | 二分查找，返回 1/0 |
| `intersectionDisorder` / `intersectionOrder` | 交集 |
| `unionDisorder` / `unionOrder` | 并集（内部先排序去重再归并） |

`main()` 依次演示了上面几乎所有操作。注意 `intersectionOrder` **只有定义、没有在 `main()` 里调用**
（交集演示用的是无序版 `intersectionDisorder`），想验证二分版交集需要自己加一行调用。

## 如何编译运行

仓库自带 Replit 模板生成的 Makefile（默认用 `clang`）：

```bash
make            # 生成 ./main
./main

make main-debug # 生成带 -O0 的调试版（给 gdb 用）
make clean
```

如果本机没有 `clang`，用 gcc 编译即可：

```bash
make CC=gcc
# 或者完全不用 Makefile
gcc -g main.c -o main && ./main
gcc main.c -o main.exe   # Windows (MinGW)
```

> 注意 Makefile 里的 `-Wno-everything` 是 clang 专有参数，gcc 会提示「unrecognized command line option」，
> 只是警告，不影响生成程序。

预期输出（节选）：

```text
generate an "Ensemble" from an array
[1, 3, 4 ]
insert a number 7 in the "Ensemble"(disordered)
[1, 3, 4, 7 ]
generate the intersection of two "Ensemble"
[1, 5 ]
generate the union of two "Ensemble"
[1, 2, 3, 4, 5, 6, 7, 8, 9 ]
```

## 项目结构

```text
Devoir-1-12Alex/
├── main.c      # 全部实现 + 演示用的 main()
├── Makefile    # Replit 模板：all / main-debug / clean
├── .replit     # Replit 运行与调试（gdb / ccls）配置
└── replit.nix  # Replit 的 Nix 依赖声明（clang、gdb、ccls 等）
```

## 已知问题（保留原样，属于作业实现）

- `dynamicMemoryAllocationArray` 写的是 `calloc(n, sizeof(n))`，`sizeof(n)` 是 `sizeof(int)` 恰好等于元素大小，
  语义上应写 `sizeof(int)`（换类型就会出错）
- `freeEnsemble(Ensemble e)` 按值传参，`free(e.tab)` 后调用方手里的 `tab` 变成悬垂指针，应传 `Ensemble *`
- `insertDisorder` / `insertOrder` 的扩容策略是「每次只增加 1 个元素」（`realloc` 到 `NbE` 个元素），
  并且**没有检查 `realloc` 是否返回 `NULL`**；连续插入 n 次会退化成 O(n²)，建议改为倍增扩容
- `arraytoEnsemble` 中的 `int arrayTemp[n]` 是 VLA，MSVC 不支持；元素很多时有栈溢出风险
- 集合中「空集」用 `tab == NULL` 表示，`printEnsemble` 未做空集保护

## 相关链接

- GitHub 仓库：<https://github.com/MeltYouDown/Devoir-1-12>

## 许可证

本项目使用 [MIT 许可证](./LICENSE)。
