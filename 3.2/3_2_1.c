#include <stdio.h>
long long fac(int n) {
if (n <= 1) {
        return 1;
    }
    return n * fac(n - 1);
}

int main() {
    int n = 100000;
    printf("Factorial of %d is: %lld\n", n, fac(n));
    return 0;
}