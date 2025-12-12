#include <stdio.h>

// 计算前缀和，存储在sum数组中
void computePrefixSum(int *a, int *sum, int n) {
    sum[0] = a[0]; // 第一个前缀和
    for (int i = 1; i < n; i++) {
        sum[i] = sum[i - 1] + a[i];
    }
}

int main() {
    int a[100],i ,n = 100, muti_sum=0;
    for (i = 0; i < 100; i++) {
        a[i] = i + 1;
    }
    int sum[100]; // 存储前缀和的数组
    computePrefixSum(a, sum, n); // 计算前缀和
    // 输出结果
    for (int i = 0; i < n; i++) {
        printf("%d ", sum[i]);
        muti_sum += sum[i];
    }
    printf("\n");
    printf("muti_sum = %d", muti_sum);
    return 0;
}