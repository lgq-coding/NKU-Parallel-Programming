#include <iostream>
#include <vector>
#include <windows.h>
#include <cassert>
using namespace std;

// 全局计时
LARGE_INTEGER freq;

// 初始化
void initialize(vector<int>& a, vector<vector<int>>& b, int n) {
    for (int i = 0; i < n; ++i) {
        a[i] = i;
        for (int j = 0; j < n; ++j) {
            b[i][j] = i + j;
        }
    }
}

// 平凡算法
void normal(const vector<int>& a, const vector<vector<int>>& b, vector<int>& sum, int n) {
    for (int j = 0; j < n; ++j) {
        int s = 0;
        for (int i = 0; i < n; ++i) {
            s += b[i][j] * a[i];
        }
        sum[j] = s;
    }
}

// cache 优化算法
void cache_optimization(const vector<int>& a, const vector<vector<int>>& b, vector<int>& sum, int n) {
    fill(sum.begin(), sum.end(), 0);
    for (int i = 0; i < n; ++i) {
        const vector<int>& row = b[i];
        for (int j = 0; j < n; ++j) {
            sum[j] += row[j] * a[i];
        }
    }
}

// 循环展开优化：在行优先基础上展开内层循环
void unroll(const vector<int>& a, const vector<vector<int>>& b, vector<int>& sum, int n) {
    fill(sum.begin(), sum.end(), 0);
    for (int i = 0; i < n; ++i) {
        int ai = a[i];
        const vector<int>& row = b[i];
        int j = 0;
        // 每次处理5个元素，减少循环开销
        for (; j + 4 < n; j += 5) {
            sum[j]   += row[j]   * ai;
            sum[j+1] += row[j+1] * ai;
            sum[j+2] += row[j+2] * ai;
            sum[j+3] += row[j+3] * ai;
            sum[j+4] += row[j+4] * ai;
        }
        // 处理剩余元素
        for (; j < n; ++j) {
            sum[j] += row[j] * ai;
        }
    }
}

// 计时模板函数
template<typename Func>
double measure_time(Func func, int n, const vector<int>& a, const vector<vector<int>>& b, vector<int>& sum, int repeat = 10) {
    LARGE_INTEGER start, end;
    long long total_ticks = 0;

    for (int r = 0; r < repeat; ++r) {
        QueryPerformanceCounter(&start);
        func(a, b, sum, n);
        QueryPerformanceCounter(&end);
        total_ticks += (end.QuadPart - start.QuadPart);
    }
    // 返回平均时间（毫秒）
    return (total_ticks / static_cast<double>(repeat)) * 1000.0 / freq.QuadPart;
}

// 验证结果是否一致
bool verify_results(const vector<int>& sum1, const vector<int>& sum2, const vector<int>& sum3, int n) {
    for (int i = 0; i < n; ++i) {
        if (sum1[i] != sum2[i] || sum1[i] != sum3[i]) {
            cout << "验证失败：位置 " << i << " 结果不一致 ("
                 << sum1[i] << ", " << sum2[i] << ", " << sum3[i] << ")" << endl;
            return false;
        }
    }
    cout << "验证通过：三个算法计算结果完全相同。" << endl;
    return true;
}

int main() {
    QueryPerformanceFrequency(&freq);
    if (freq.QuadPart == 0) {
        cerr << "计时器不可用" << endl;
        return 1;
    }

    int n;
    cout << "请输入矩阵大小 n（输入0退出）: ";
    while (cin >> n && n > 0) {
        vector<int> a(n);
        vector<vector<int>> b(n, vector<int>(n));
        vector<int> sum_normal(n), sum_opt(n), sum_unroll(n);

        initialize(a, b, n);

        // 测量三种算法的执行时间（重复10次取平均）
        double time_normal = measure_time(normal, n, a, b, sum_normal, 10);
        double time_opt    = measure_time(cache_optimization, n, a, b, sum_opt, 10);
        double time_unroll = measure_time(unroll, n, a, b, sum_unroll, 10);

        // 输出结果
        cout << "\n==================== n = " << n << " ====================\n";
        cout << "平凡算法  : " << time_normal << " ms\n";
        cout << "缓存优化  : " << time_opt << " ms\n";
        cout << "循环展开  : " << time_unroll << " ms\n";
        cout << "加速比 (平凡 vs 缓存优化): " << time_normal / time_opt << "x\n";
        cout << "加速比 (平凡 vs 循环展开): " << time_normal / time_unroll << "x\n";

        verify_results(sum_normal, sum_opt, sum_unroll, n);

        cout << "请输入下一个矩阵大小 n（输入0退出）: ";
    }

    return 0;
}
