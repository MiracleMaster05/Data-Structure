#include <stdio.h>

long long tail_fac(int n, long long acc) {
    if (n <= 1) {
        return acc;
    }
    return tail_fac(n - 1, n * acc);
}

int main() {
    int n = 100000;
    printf("Tail factorial of %d is: %lld\n", n, tail_fac(n, 1));
    return 0;
}