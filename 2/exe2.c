// float float_array[1000] = {1.0f}; // 初始化为非零，存储在 .data 段
// double double_array[1000] = {1.0}; // 初始化为非零，存储在 .data 段

// int int_array[1000]; // 未初始化，存储在 .bss 段
#include <stdio.h>
int my_custom_function(int x) {
    return x * x;
}

int main() {
    printf("Result: %d\n", my_custom_function(5));
    return 0;
}

/*
之后的指令：
gcc -c 2.c -o 2.o
gcc .\2.o -o 2.exe
nm 2.o 或 nm 2.exe
*/