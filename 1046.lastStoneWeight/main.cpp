#include <iostream>
#include <string>
#include <vector>
#include <queue>     // priority_queue
#include <set>       // 有序容器（也可用来解本题）
#include <iterator>  // prev / next
#include <algorithm> // sort（自检用）
#include <random>    // 生成用例
#include <stdexcept> // 占位实现抛异常用（写完就删）

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX // ★ 阻止 <windows.h> 定义 min/max 宏
#endif
#include <windows.h> // SetConsoleOutputCP：让控制台按 UTF-8 输出，避免中文乱码
#endif

using namespace std;

// ===================== 答题区域 =====================
// 1046. 最后一块石头的重量（Last Stone Weight）· 堆 · Easy
//
// 有一堆石头，每回合取**最重的两块** x ≤ y 相撞：
//     · x == y  -> 两块都碎掉
//     · x != y  -> x 碎掉，y 变成 y - x
// 一直重复到最多剩一块，返回它的重量；全碎完了返回 0。
//
//   ★ 这题要的是"**每次取最大的两个**" -> 用**最大堆**（默认的 priority_queue）
//
//       初始：所有石头 push 进最大堆
//       while (堆里 >= 2 块) {
//           y = 堆顶; pop;          // ★ 第一块出队的是当前最大
//           x = 堆顶; pop;          //    第二块是次大
//           if (x != y) push(y - x);   // 相等就都不放回
//       }
//       return 堆空 ? 0 : 堆顶;
//
//   ★ 和 703 的对比（同一个堆，两种用法，值得对照记）：
//       703：**最小**堆 + 容量限制 k  -> 堆里只留"最大的 k 个"，堆顶 = 第 k 大
//       1046：**最大**堆 + 装全部     -> 每次直接取最大两个
//     判断用哪种：问自己"我下一步要哪个元素？"
//       要"最小的"（用来淘汰） -> 最小堆
//       要"最大的"（用来取用） -> 最大堆
//
//   三个坑（骨架都有对应用例）：
//     1. ★ **用了最小堆**：会取到最小的两块，结果完全不同。
//     2. ★ **循环条件写成 `while (!heap.empty())`**：只剩 1 块时再弹第二次会越界，
//        必须是 `while (heap.size() > 1)`。
//     3. **x == y 时仍然 push 0**：会把重量 0 的"石头"也塞回去，虽然最后返回 0 不受影响，
//        但多了一步无意义的操作（正确写法是 `if (x != y)` 才 push）。
//
//   复杂度：建堆 O(n)；每回合两次 pop + 最多一次 push，共 O(log n)；最多 n 回合
//           -> 总 O(n log n)；空间 O(n)。
//
//   ★ 另一种写法（面试可对比）：**排序 + 反复取最后两个**
//       每次 sort 一遍是 O(n² log n)，n ≤ 30 时完全能过，但不体现"每次取最大"的结构。
//       本题数据很小（n ≤ 30、值 ≤ 1000），甚至可以用数组暴力模拟。
//
//   面试追问：
//     · 为什么用堆而不是每次排序？-> 堆的"取最大"是 O(log n)，排序是 O(n log n)
//     · 如果石头数量很大（10^5）怎么办？-> 堆仍然是 O(n log n)，比排序每轮都重排好得多
//     · 和 23 合并 k 个升序链表、215 第 K 大有什么区别？-> 都是"每次取极值"的堆应用
//
//   同族题：703 数据流中的第 K 大（最小堆 + 容量 k）、215 数组中的第 K 个最大元素、
//           973 最接近原点的 K 个点、23 合并 K 个升序链表、295 数据流的中位数
class Solution
{
public:
    int lastStoneWeight(vector<int> &stones)
    {
        // TODO: 在这里写你的解法

        priority_queue<int> heap(stones.begin(), stones.end());

        while (heap.size() > 1)
        {
            int y, x;
            y = heap.top();
            heap.pop();
            x = heap.top();
            heap.pop();

            if (x != y)
                heap.push(y - x);
        }

        return heap.empty() ? 0 : heap.top();
    }
};
// ===================== 答题区域结束 =====================

// ----------------- 以下为辅助函数与测试骨架，无需修改 -----------------

static string vecToStr(const vector<int> &v, size_t limit = 20)
{
    string s = "[";
    for (size_t i = 0; i < v.size() && i < limit; ++i)
    {
        if (i)
            s += ",";
        s += to_string(v[i]);
    }
    if (v.size() > limit)
        s += ",…（共 " + to_string(v.size()) + " 块）";
    return s + "]";
}

// 暴力参考：每回合排序，取最后两个（用于数据自检，也当作"另一种解法"的对照）
static int bruteLastStone(vector<int> stones)
{
    while (stones.size() > 1)
    {
        sort(stones.begin(), stones.end());
        int y = stones.back();
        stones.pop_back();
        int x = stones.back();
        stones.pop_back();
        if (x != y)
            stones.push_back(y - x);
    }
    return stones.empty() ? 0 : stones[0];
}

// 带过程记录的暴力：把每回合的碰撞打印出来（仅用于讲清规则时参考）
static void traceBrute(vector<int> stones)
{
    printf("       模拟过程：");
    bool first = true;
    while (stones.size() > 1)
    {
        sort(stones.begin(), stones.end());
        int y = stones.back();
        stones.pop_back();
        int x = stones.back();
        stones.pop_back();
        if (!first)
            printf(" ; ");
        first = false;
        if (x == y)
        {
            printf("%d=%d 全碎", x, y);
        }
        else
        {
            printf("%d vs %d -> %d", x, y, y - x);
            stones.push_back(y - x);
        }
    }
    printf("%s\n", stones.empty() ? " ; 无剩余" : (" ; 剩 " + to_string(stones[0])).c_str());
}

struct TestCase
{
    string name;
    vector<int> stones;
    int expected;
};

static bool checkInput(const TestCase &c, string &why)
{
    if (c.stones.empty() || (int)c.stones.size() > 30)
    {
        why = "石头数量必须在 1..30";
        return false;
    }
    for (int v : c.stones)
        if (v < 1 || v > 1000)
        {
            why = "重量必须在 1..1000";
            return false;
        }
    return true;
}

static bool runCase(const TestCase &c)
{
    string why;
    if (!checkInput(c, why))
    {
        cout << "[用例数据错误] " << c.name << "  " << why << endl;
        return false;
    }

    // 数据自检：用"排序 + 取最后两个"的暴力重算一遍
    {
        int brute = bruteLastStone(c.stones);
        if (brute != c.expected)
        {
            cout << "[用例数据错误] " << c.name << "\n"
                 << "       暴力模拟 = " << brute << "\n"
                 << "       用例写的 = " << c.expected << endl;
            return false;
        }
    }

    vector<int> stones = c.stones;
    int got = -1;
    bool threw = false;
    string err;
    try
    {
        Solution sol;
        got = sol.lastStoneWeight(stones);
    }
    catch (const exception &e)
    {
        threw = true;
        err = e.what();
    }

    bool pass = (!threw) && (got == c.expected);

    cout << (pass ? "[通过] " : "[失败] ") << c.name
         << "  " << c.stones.size() << " 块石头\n"
         << "       输入 = " << vecToStr(c.stones) << "\n";
    if (threw)
        cout << "       异常 = " << err << "\n";
    else
    {
        cout << "       期望 = " << c.expected << "   实际 = " << got << "\n";
        traceBrute(c.stones);
    }

    return pass;
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8); // 让控制台按 UTF-8 输出，避免中文乱码
#endif

    // 题目给出的示例
    const vector<TestCase> sampleCases = {
        {"示例 1", {2, 7, 4, 1, 8, 1}, 1},
    };

    vector<TestCase> extraCases = {
        // 单块 / 两块
        {"单块石头", {1}, 1},
        {"两块相同（全碎）", {2, 2}, 0},
        {"两块不同", {1, 2}, 1},
        {"两块差 999", {1, 1000}, 999},

        // 三块
        {"三块全相同", {3, 3, 3}, 3},
        {"三块 1,1,1", {1, 1, 1}, 1},

        // 恰好全部消完
        {"四块能全消", {2, 2, 4, 4}, 0},
        {"六块能全消", {1, 1, 3, 3, 5, 5}, 0},
        {"十块能全消", {5, 5, 5, 5, 5, 5, 5, 5, 5, 5}, 0},

        // 极端值
        {"全部最大重量", {1000, 1000, 1000}, 1000},
        {"一块最大一块最小", {1000, 1}, 999},

        // 递增 / 递减
        {"递增 1..10", {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 1},
        {"递减 10..1", {10, 9, 8, 7, 6, 5, 4, 3, 2, 1}, 1},

        // 只有一块会剩下（其余都能配对）
        {"一堆 1 和一个大块", {1, 1, 1, 1, 100}, 96}, // 100 被 4 个 1 逐个削减
    };

    // 生成用例：上限 30 块随机石头（多组），期望值由暴力算出
    {
        mt19937_64 rng(20251130);
        for (int t = 0; t < 3; ++t)
        {
            TestCase c;
            c.name = "随机 30 块（第 " + to_string(t + 1) + " 组）";
            for (int i = 0; i < 30; ++i)
                c.stones.push_back(1 + (int)(rng() % 1000));
            c.expected = bruteLastStone(c.stones);
            extraCases.push_back(c);
        }
        // 30 块全部相同 -> 偶数块时可全消
        {
            TestCase c;
            c.name = "30 块全部相同（可全消）";
            c.stones.assign(30, 500);
            c.expected = bruteLastStone(c.stones);
            extraCases.push_back(c);
        }
    }

    size_t passed = 0;
    size_t total = 0;

    cout << "================ 题目示例 ================" << endl;
    for (const auto &c : sampleCases)
    {
        ++total;
        if (runCase(c))
            ++passed;
    }

    cout << endl
         << "================ 补充用例 ================" << endl;
    for (const auto &c : extraCases)
    {
        ++total;
        if (runCase(c))
            ++passed;
    }

    cout << endl
         << "================ 结果统计 ================" << endl;
    cout << "共 " << total << " 个用例，通过 " << passed
         << " 个，失败 " << (total - passed) << " 个。" << endl;
    cout << (passed == total ? "全部通过 ✔" : "存在失败用例 ✘") << endl;

    return 0;
}
