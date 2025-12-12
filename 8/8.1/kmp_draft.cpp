// #include <cstring>
#include <iostream>
#include <vector>
#include <cstring>
using namespace std;

// int match(char *P, char *T){
//     int *next=  buildNext(P);  // build next array
//     int n = (int)strlen(T);    // pointer to Text
//     int m = (int)strlen(P);    // pointer to Pattern
//     int i = 0, j = 0;
//     while (i < n && j < m){    // left to right
//         if (j < 0 || T[i] == P[j]){  // match
//             i++;
//             j++;
//         }
//         else{
//             j = next[j];
//         }
//     }
//     delete[] next;
//     if (j >= m){
//         return i - j;
//     }
//     else{
//         return -1;
//     }
// }



// int *buildNext(char *p){
//     size_t m = strlen(p);
//     j=0;
//     int t =N[0] = -1;
//     while (j < m - 1){
//         if (t < 0 || p[j] == p[t]){
//             N[++j] = ++t;
//         }
//         else{
//             t = N[t];
//         }
//     }
//     return N;
// }


// 二重循环构建 LPS（最长真前后缀），再转换为 next[]（-1 风格）
static vector<int> buildNext(const char* p) {
    int m = (int)strlen(p);
    vector<int> next(max(1, m), -1);  // 至少分配1，避免空串越界
    if (m == 0) return next;

    // 二重循环求 lps[0..m-1]
    vector<int> lps(m, 0);
    for (int k = 0; k < m; ++k) {
        int best = 0; // lps[k] 
        // 尝试 len（真前后缀最大只能到 k）
        for (int len = k; len >= 1; --len) {
            // 判断 p[0..len-1] 是否等于 p[k-len+1..k]
            bool equal = true;
            for (int t = 0; t < len; ++t) {
                if (p[t] != p[k - len + 1 + t]) {
                    equal = false; 
                    break; 
                }
            }
            if (equal) {
                best = len; 
                break; 
            } // 找到最长的后 break
        }
        lps[k] = best;
    }

    // 2) 由 lps 转换为 next（-1 风格）
    // 关系：发生失配于模式位 j（与 P[j] 比较失败）时，新 j = next[j]。
    // 与 lps 的对应：next[0] = -1；对 j>=1，next[j] = lps[j-1]
    next[0] = -1;
    for (int j = 1; j < m; ++j) {
        // TODO:
        // next[j] = lps[j - 1];
    }
    return next;
}