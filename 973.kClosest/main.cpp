#include <iostream>
#include <string>
#include <vector>
#include <queue>     // priority_queue
#include <algorithm> // sort / nth_element（自检与对照）
#include <map>       // 生成用例时按距离去重
#include <random>    // 生成大规模用例
#include <stdexcept> // 占位实现抛异常用（写完就删）

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX // ★ 阻止 <windows.h> 定义 min/max 宏
#endif
#include <windows.h> // SetConsoleOutputCP：让控制台按 UTF-8 输出，避免中文乱码
#endif

using namespace std;

// ===================== 答题区域 =====================
// 973. 最接近原点的 K 个点（K Closest Points to Origin）· 堆 · Medium
//
// 给一堆平面上的点，返回离原点 (0,0) **最近的 k 个**（顺序无所谓）。
//
//   ★ 两个关键选择：
//     ① **比较距离用平方即可，不要开根**：
//          sqrt(x²+y²) 单调，所以比较 x²+y² 和比较距离等价，
//          既能省时间，又能**完全避开浮点误差**。
//     ② **用"大顶堆 + 容量 k"**（和 703 是同一个套路，只是比较键从"值"换成"距离"）：
//          堆里维护"目前最近的 k 个"，堆顶是这 k 个里**最远的**；
//          新点如果比堆顶更近，就把堆顶弹掉、换成新点。
//
//   骨架（存 (距离², 下标) 的 pair，按距离比较）：
//       using P = pair<long long, int>;                 // {距离², 点在输入里的下标}
//       priority_queue<P> heap;                          // ★ 默认是"大顶堆"：距离最大的在堆顶
//
//       for (int i = 0; i < (int)points.size(); ++i) {
//           long long d = 1LL * points[i][0] * points[i][0]
//                       + 1LL * points[i][1] * points[i][1];   // ★ long long，防溢出
//           heap.push({d, i});
//           if ((int)heap.size() > k) heap.pop();        // ★ 超了弹最远的
//       }
//
//       vector<vector<int>> res;
//       while (!heap.empty()) { res.push_back(points[heap.top().second]); heap.pop(); }
//       return res;
//
//   四个坑（骨架都有对应用例）：
//     1. ★★ **堆的方向搞反**：用小顶堆会弹掉"最近的"，留下的是最远的 k 个。
//        （703 里"选前 k 大"用最小堆，这里"选前 k 近"要用**大顶堆** —— 都一样是
//         "堆顶 = 该被淘汰的那个"）
//     2. ★ **距离用 int 计算可能溢出**：本题坐标 ≤ 10^4，x²+y² ≤ 2×10^8 还在 int 内，
//        但写成 `1LL * x * x` 更稳（万一坐标范围变大就安全了）。
//     3. **开了 sqrt**：浮点比较可能出现相等的假象，没必要。
//     4. **返回的点必须来自输入**（不能瞎造坐标），骨架会校验这一点。
//
//   复杂度：时间 O(n log k)（每个点 push 一次，堆大小不超过 k）；空间 O(k)。
//   对比：
//     · 全部排序：O(n log n)
//     · nth_element / 快速选择：平均 O(n)，但需要修改输入数组
//     · 大顶堆 + 容量 k：O(n log k)，不改输入，最适合"流式/内存受限"
//
//   面试追问：
//     · 如果 k 接近 n 呢？-> 堆的 O(n log k) 会退化成 O(n log n)，此时排序更简单
//     · 如果要返回**按距离排序**的结果？-> 把最后取出的 k 个再排一次，O(k log k)
//     · 如果点会不断加入（流式）？-> 正是这个写法的强项：每次进来 O(log k)
//     · 和 703 的关系？-> 同一个模板：大顶堆 + 容量 k，只是比较键不同
//
//   同族题：703 数据流中的第 K 大（最小堆 + 容量 k）、215 数组中的第 K 个最大元素、
//           347 前 K 个高频元素、692 前 K 个高频单词、1046 最大堆取两个最大
class Solution
{
public:
    vector<vector<int>> kClosest(vector<vector<int>> &points, int k)
    {
        // TODO: 在这里写你的解法

        priority_queue<pair<int, int>> heap;
        vector<vector<int>> res;

        for (int i = 0; i < (int)points.size(); i++)
        {
            int x = points[i].at(0);
            int y = points[i].at(1);

            heap.push({x * x + y * y, i});

            if ((int)heap.size() > k)
                heap.pop();
        }

        while (!heap.empty())
        {
            res.push_back(points.at(heap.top().second));
            heap.pop();
        }

        return res;
    }
};
// ===================== 答题区域结束 =====================

// ----------------- 以下为辅助函数与测试骨架，无需修改 -----------------

static string ptsToStr(const vector<vector<int>> &pts, size_t limit = 10)
{
    string s = "[";
    for (size_t i = 0; i < pts.size() && i < limit; ++i)
    {
        if (i)
            s += ",";
        s += "[" + to_string(pts[i][0]) + "," + to_string(pts[i][1]) + "]";
    }
    if (pts.size() > limit)
        s += ",…（共 " + to_string(pts.size()) + " 个点）";
    return s + "]";
}

// 把点集按 (x, y) 字典序排序，用于"顺序无所谓"的比较
static vector<vector<int>> norm(vector<vector<int>> pts)
{
    sort(pts.begin(), pts.end());
    return pts;
}

static long long dist2(const vector<int> &p)
{
    return 1LL * p[0] * p[0] + 1LL * p[1] * p[1];
}

// 暴力参考：按距离排序后取前 k 个（仅用于小规模数据自检）
static vector<vector<int>> bruteKClosest(const vector<vector<int>> &points, int k)
{
    vector<int> idx(points.size());
    for (size_t i = 0; i < idx.size(); ++i)
        idx[i] = (int)i;
    sort(idx.begin(), idx.end(), [&](int a, int b)
         {
        long long da = dist2(points[a]), db = dist2(points[b]);
        if (da != db) return da < db;
        return a < b; });
    vector<vector<int>> res;
    for (int i = 0; i < k; ++i)
        res.push_back(points[idx[i]]);
    return res;
}

struct TestCase
{
    string name;
    vector<vector<int>> points;
    int k;
    vector<vector<int>> expected; // 期望的点（顺序无所谓，比较时会排序）
};

static bool checkInput(const TestCase &c, string &why)
{
    if (c.points.empty() || (int)c.points.size() > 10000)
    {
        why = "点的数量必须在 1..10^4";
        return false;
    }
    for (const auto &p : c.points)
    {
        if (p.size() != 2)
        {
            why = "每个点必须是两个坐标";
            return false;
        }
        if (p[0] < -10000 || p[0] > 10000 || p[1] < -10000 || p[1] > 10000)
        {
            why = "坐标超出 [-10^4, 10^4]";
            return false;
        }
    }
    if (c.k < 1 || c.k > (int)c.points.size())
    {
        why = "k 必须在 1..点数";
        return false;
    }
    if ((int)c.expected.size() != c.k)
    {
        why = "期望结果数量应等于 k";
        return false;
    }
    // 答案唯一性：只要求"第 k 个"和"第 k+1 个"的距离不同（边界不能打平）。
    // 内部点之间距离相同没关系 —— 它们都属于最近的 k 个，集合仍然唯一。
    {
        vector<long long> ds;
        for (const auto &p : c.points)
            ds.push_back(dist2(p));
        sort(ds.begin(), ds.end());
        if (c.k < (int)ds.size() && ds[c.k - 1] == ds[c.k])
        {
            why = "第 k 和第 k+1 近的点距离相同，答案不唯一（题目保证唯一）";
            return false;
        }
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

    // 数据自检：用"排序取前 k"暴力重算
    {
        vector<vector<int>> brute = bruteKClosest(c.points, c.k);
        if (norm(brute) != norm(c.expected))
        {
            cout << "[用例数据错误] " << c.name << "\n"
                 << "       暴力排序 = " << ptsToStr(norm(brute)) << "\n"
                 << "       用例写的 = " << ptsToStr(norm(c.expected)) << endl;
            return false;
        }
    }

    vector<vector<int>> points = c.points;
    vector<vector<int>> got;
    bool threw = false;
    string err;
    try
    {
        Solution sol;
        got = sol.kClosest(points, c.k);
    }
    catch (const exception &e)
    {
        threw = true;
        err = e.what();
    }

    // 校验：① 数量 == k ② 每个返回的点都在输入里、且没有重复 ③ 排序后与期望一致
    bool okCount = ((int)got.size() == c.k);
    bool okFromInput = true;
    {
        vector<vector<int>> sortedInput = norm(c.points);
        vector<vector<int>> used;
        for (const auto &p : got)
        {
            if (!binary_search(sortedInput.begin(), sortedInput.end(), p))
            {
                okFromInput = false;
                break;
            }
            if (find(used.begin(), used.end(), p) != used.end())
            {
                okFromInput = false; // 重复使用同一个点
                break;
            }
            used.push_back(p);
        }
    }
    bool okSet = (norm(got) == norm(c.expected));

    bool pass = (!threw) && okCount && okFromInput && okSet;

    cout << (pass ? "[通过] " : "[失败] ") << c.name
         << "  " << c.points.size() << " 个点，k = " << c.k << "\n"
         << "       输入 = " << ptsToStr(c.points) << "\n"
         << "       期望 = " << ptsToStr(norm(c.expected)) << "\n";
    if (threw)
        cout << "       异常 = " << err << "\n";
    else
    {
        cout << "       实际 = " << ptsToStr(norm(got));
        if (!okCount)
            cout << "\n       ✗ 返回的点数不对：期望 " << c.k << "，实际 " << got.size();
        if (!okFromInput)
            cout << "\n       ✗ 返回了点集里不存在的点，或有重复";
        if (okCount && okFromInput && !okSet)
            cout << "\n       ✗ 选出的点不对（不是最近的 k 个）";
        cout << "\n";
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
        {"示例 1", {{1, 3}, {-2, 2}}, 1, {{-2, 2}}},
        {"示例 2", {{3, 3}, {5, -1}, {-2, 4}}, 2, {{3, 3}, {-2, 4}}},
    };

    vector<TestCase> extraCases = {
        // k = 点数（全部返回）
        {"k 等于点数", {{1, 0}, {0, 1}, {-1, 0}, {0, -1}}, 4, {{1, 0}, {0, 1}, {-1, 0}, {0, -1}}},

        // k = 1（只返回最近的一个）
        {"k=1 取最近", {{5, 5}, {1, 1}, {3, 3}}, 1, {{1, 1}}},

        // ★ 欧氏距离(平方)与曼哈顿距离会选出不同的点：
        //   (3,0) 与 (2,2)：欧氏 9 vs 8 -> 取 (2,2)；曼哈顿 3 vs 4 -> 会取 (3,0)
        {"欧氏与曼哈顿结果不同", {{3, 0}, {2, 2}}, 1, {{2, 2}}},
        // 原点本身
        {"包含原点", {{0, 0}, {1, 1}}, 1, {{0, 0}}},

        // 负数坐标
        {"全负坐标", {{-3, -4}, {-1, -1}, {-10, -10}}, 2, {{-1, -1}, {-3, -4}}},

        // 距离相等但坐标不同 —— 距离相同会让答案不唯一，这里换成分明不同的距离
        {"三个点距离各异，取最近的一个", {{1, 2}, {-2, 2}, {3, 4}}, 1, {{1, 2}}},
        // 距离平方: 5 / 8 / 25，互不相同
        // 边界坐标
        {"坐标上下限", {{10000, 10000}, {-10000, 10000}, {1, 1}}, 1, {{1, 1}}},

        // 一半一半
        {"7 个点取 3 个",
         {{0, 1}, {1, 0}, {2, 0}, {0, 3}, {5, 5}, {6, 1}, {1, 8}},
         3,
         {{0, 1}, {1, 0}, {2, 0}}},
    };

    // 生成用例：10^4 个点（上限），k = 100，期望值由"排序取前 k"算出
    {
        mt19937_64 rng(20251130);
        // 用 "距离 -> 坐标" 的 map 保证每个距离只出现一次（题目保证答案唯一）
        map<long long, vector<int>> byDist;
        while ((int)byDist.size() < 10000)
        {
            int x = (int)(rng() % 20001) - 10000;
            int y = (int)(rng() % 20001) - 10000;
            long long d = 1LL * x * x + 1LL * y * y;
            if (byDist.count(d))
                continue; // 距离重复就丢掉（否则答案不唯一）
            byDist[d] = {x, y};
        }

        TestCase c;
        c.name = "上限：10^4 个点，k = 100";
        for (const auto &kv : byDist)
            c.points.push_back(kv.second);
        shuffle(c.points.begin(), c.points.end(), rng); // ★ 打乱，避免"按距离已排好"让弱解法蒙混过关
        c.k = 100;
        c.expected = bruteKClosest(c.points, c.k);
        extraCases.push_back(c);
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
