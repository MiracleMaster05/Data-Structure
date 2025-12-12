#include <cstring>
#include <vector>
#include <iostream>
using namespace std;

// next[-1] 思路构建
static vector<int> buildNext(const char* p) {
    int m = (int)strlen(p);
    vector<int> next(max(1, m), -1); // 至少分配1，防空串
    if (m == 0) 
        return next;

    next[0] = -1;
    for (int j = 1; j < m; ++j) {
        int k = next[j - 1]; // 已知到 j-1 位置的最长回退位置
        // 沿 next 链回退，直到能把匹配扩一位
        while (k >= 0 && p[k] != p[j - 1]) {
            k = next[k];
        }
        // 扩展一位后得到 next[j]
        next[j] = k + 1;
    }
    return next;
}

// KMP 主过程
int kmpMatch(const char* P, const char* T) {
    int n = (int)strlen(T);
    int m = (int)strlen(P);
    if (m == 0) return 0;       // 空模置 0
    vector<int> next = buildNext(P);

    int i = 0, j = 0;           // i 扫描文本，j 扫描模式
    while (i < n && j < m) {
        // 推进/回退逻辑
        if (j < 0 || T[i] == P[j]) { 
            ++i; ++j; 
        }
        else { j = next[j]; }  // 失配时按 next 回退 j 而 i 不变
    }
    return (j == m) ? (i - j) : -1;  // 找到则返回起始下标，否则 -1
}

int main() {
    const char* T = "ababcabcacb";
    const char* P = "abcac";
    cout << "文本：" << T << endl;
    cout << "模式：" << P << endl;
    cout << "在第" << kmpMatch(P, T)+1 << "个字符处匹配成功" << endl; 
    return 0;
}
