#include <stdio.h>

extern int undefined_function();

int main() {
    printf("hello, world\n");
    undefined_function();  //此处链接时会报错
    return 0;
}