#include <iostream>
#include <vector>
#include <windows.h>
#include <cmath>
#include <functional>
using namespace std;

using ull = unsigned long long;

// 高精度计时模板函数
template<typename Func>
double measure_time(Func func, int repeat = 10) {
    LARGE_INTEGER start, end, freq;
    QueryPerformanceFrequency(&freq);
    long long total_ticks = 0;
    for (int r = 0; r < repeat; ++r) {
        QueryPerformanceCounter(&start);
        func();
        QueryPerformanceCounter(&end);
        total_ticks += (end.QuadPart - start.QuadPart);
    }
    return (total_ticks / static_cast<double>(repeat)) * 1000.0 / freq.QuadPart;
}

// 初始化数组
vector<ull> initialize(size_t n) {
    vector<ull> a(n);
    for (size_t i = 0; i < n; ++i) a[i] = i;
    return a;
}

// 1. 平凡累加
ull normal_sum(const vector<ull>& a) {
    ull sum = 0;
    unsigned long long p=a.size();
    for (size_t i = 0; i < p; ++i) sum += a[i];
    return sum;
}

// 2. 两路累加
ull two_way_sum(const vector<ull>& a) {
    ull sum1 = 0, sum2 = 0;
    size_t i = 0;
    unsigned long long p=a.size();
    for (; i < p ; i += 2) {
        sum1 += a[i];
        sum2 += a[i + 1];
    }
    for (; i <p; ++i) sum1 += a[i];
    return sum1 + sum2;
}



// 3. 递归归约
ull rec_sum(const vector<ull>& a, size_t l, size_t r) {
    if (l == r) return a[l];
    size_t mid = (l + r) / 2;
    return rec_sum(a, l, mid) + rec_sum(a, mid + 1, r);
}




// 验证结果（返回结果，确保计算结果被使用）
void verify_results(const vector<ull>& a) {
    ull r1 = normal_sum(a);
    ull r2 = two_way_sum(a);
    int p=a.size()-1;
    ull r3 = rec_sum(a,0,p);

    cout << "验证结果: " << r1 << " (平凡)  vs " << r2 << " (两路)  vs "
        << r3 << " (递归) \n";
    if (r1 == r2 && r1 == r3 )
        cout << "验证通过\n";
    else
        cout << "验证失败\n";
}

int main() {
    int exp;
    cout << "请输入2的指数（如 24 表示数组大小=2^24，输入0退出）：";
    while (cin >> exp && exp > 0) {
        size_t N = static_cast<size_t>(1) << exp;
        cout << "\n===== 测试规模 N = " << N << " (2^" << exp << ") =====" << endl;

        vector<ull> arr = initialize(N);

        // 定义测试函数（需要返回结果，防止优化）
        auto test_normal = [&]() { volatile ull v = normal_sum(arr); (void)v; };
        auto test_two_way = [&]() { volatile ull v = two_way_sum(arr); (void)v; };
        int p=arr.size()-1;
        auto test_recursive = [&]() { volatile ull v = rec_sum(arr,0,p); (void)v; };


        double t_normal = measure_time(test_normal, 10);
        double t_two    = measure_time(test_two_way, 10);

        double t_rec    = measure_time(test_recursive, 10);


        cout << "平凡累加   : " << t_normal << " ms\n";
        cout << "两路累加   : " << t_two << " ms (加速比 " << t_normal / t_two << "x)\n";

        cout << "递归归约   : " << t_rec << " ms (加速比 " << t_normal / t_rec << "x)\n";

        verify_results(arr);   // 同时验证正确性

        cout << "\n请输入下一个指数（输入0退出）：";
    }
    return 0;
}
