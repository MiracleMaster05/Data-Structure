#include <stdio.h>
#include <stdlib.h>

typedef struct {
    long long n;       // 参数
    long long saved_n; // 递归前保存的乘数
    int ret;           // 返回地址（子过程返回后跳到哪里）
} Frame;

long long fact_nonrec(int n) {
    if (n < 0) { // 负数阶乘未定义
        printf("invalid input: n < 0.\n");
        return 0;
    }

    // 简单起见，给出安全栈容量   
    const int MAXN = 1 << 20;
    Frame *S = (Frame*)malloc(sizeof(Frame) * MAXN);
    if (!S) exit(1);

    int sp = 0;          // 指向“下一个可用位置”的栈指针
    long long R = 0;     // 被调过程返回值放在通用寄存器 R 中

    // 非递归入口：模拟“调用 fact(n)”
    // 顶层调用的 ret 指向出口 L3
    S[sp++] = (Frame){ .n = n, .saved_n = 0, .ret = 3 };

    while (1) {
        // 相当于函数体入口：检查当前活动帧的参数
        if (S[sp - 1].n <= 1) {
            // 命中基线：返回 1
            R = 1;
            goto L2;
        } else {
            // 在“调用子过程”前保存现场
            S[sp - 1].saved_n = S[sp - 1].n;

            // 压入子帧，子帧返回后应当跳到 L1（做乘法）
            S[sp++] = (Frame){ .n = S[sp - 2].n - 1, .saved_n = 0, .ret = 1 };

            // 继续处理新的栈顶（子调用的函数体）
            continue;
        }
L1:
        // 子过程的结果在 R 中；调用者帧在栈顶
        R = R * S[sp - 1].saved_n;
        // 做完乘法，相当于“return R;”——走统一返回
        goto L2;

        // 统一返回点（t+1）
L2: 
        int k = S[sp - 1].ret; // 取出当前“被调帧”的返回地址
        // 由调用者清栈：弹出被调帧，使调用者成为新栈顶
        --sp;

        switch (k) {
            case 1:  // 回到递归位点 #1 的续执行点
                goto L1;
            case 3:  // 顶层调用返回 → 退出
                goto L3;
            default: // 非法返回地址
                goto L3;
        }
    }

    // 最终出口（t+2）
L3:
    free(S);
    return R;
}
int main() {
    int n = 5;
    long long result = fact_nonrec(n);
    printf("Factorial result: %lld\n", result);
    return 0;
}