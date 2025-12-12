#include <stdio.h>

int main() {
    char a[1024 * 1000 * 2];  // 申请较大局部数组，置于堆栈上
    a[0] = 'a';  // 访问数组以确保分配
    printf("Hello\n");
    return 0;
}