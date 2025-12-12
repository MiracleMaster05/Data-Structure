#include <stdio.h>

void recurse() {
    char a[1024];  // 每个递归调用在堆栈上申请 1 KB
    recurse();  // 无限递归
}

int main() {
    recurse();
    return 0;
}