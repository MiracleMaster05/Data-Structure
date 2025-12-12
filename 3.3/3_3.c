#include <stdio.h>

void matrix_clockwise(int n, int m, int *A) {
    //边界
    int top = 0, bottom = n - 1;
    int left = 0, right = m - 1; 
    
    printf("Clockwise:\n");
    // 边界有效时遍历
    while (top <= bottom && left <= right) {
        // 从左到右遍历顶部行
        for (int j = left; j <= right; j++) {
            printf("%d ", A[top * m + j]);
        }
        top++;
        
        // 从上到下遍历右侧列
        for (int i = top; i <= bottom; i++) {
            printf("%d ", A[i * m + right]);
        }
        right--;

        // 如果还有行可以遍历
        if (top <= bottom) {
            // 从右到左遍历底部行
            for (int j = right; j >= left; j--) {
                printf("%d ", A[bottom * m + j]);
            }
            bottom--;
        }
        
        // 如果还有列可以遍历
        if (left <= right) {
            // 从下到上遍历左侧列
            for (int i = bottom; i >= top; i--) {
                printf("%d ", A[i * m + left]);
            }
            left++;
        }
    }
    printf("\n");
}

void matrix_counterclockwise(int n, int m, int *A) {
    //边界
    int top = 0, bottom = n - 1;
    int left = 0, right = m - 1; 
    
    printf("Counterclockwise:\n");
    // 边界有效时遍历
    while (top <= bottom && left <= right) {
        // 从上到下遍历左侧列
        for (int i = top; i <= bottom; i++) {
            printf("%d ", A[i * m + left]);
        }
        left++;
        
        // 从左到右遍历底部行
        if (left <= right){
            for (int j = left; j <= right; j++) {
                printf("%d ", A[bottom * m + j]);
            }
            bottom--;
        }

        // 如果还有行可以遍历
        if (top <= bottom) {
            // 从下到上遍历右侧列
            for (int i = bottom; i >= top; i--) {
                printf("%d ", A[i * m + right]);
            }
            right--;
        }
        
        // 如果还有列可以遍历
        if (left <= right) {
            // 从右到左遍历顶部行
            for (int j = right; j >= left; j--) {
                printf("%d ", A[top * m + j]);
            }
            top++;
        }
    }
    printf("\n");
}

int main() {
    // int n = 3, m = 3;
    int A[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    int B[4][4] = {
        {1, 2, 3, 4},
        {5, 6, 7, 8},
        {9, 10, 11, 12},
        {13, 14, 15, 16}
    };
    // matrix_clockwise(3, 3, (int *)A);
    matrix_clockwise(4, 4, (int *)B);
    matrix_counterclockwise(4, 4, (int *)B);
    return 0;
}