#include <iostream>
#include <cmath>

/*
备注
double (*f)(double) 是一个函数指针参数：

f 是一个指向函数的指针变量名
被指向的函数需要接受一个 double 类型的参数，并需要返回一个 double 类型的值
*/

using namespace std;

// 高斯积分函数：计算f在[0,1]上的积分，使用10点Gauss-Legendre求积
double gauss_integral(double (*f)(double)) {
    const int n = 10;
    // Gauss积分点坐标
    double nodes[10] = {
        -0.1488743389816312, 0.1488743389816312,
        -0.4333953941292472, 0.4333953941292472,
        -0.6794095682990244, 0.6794095682990244,
        -0.8650633666889845, 0.8650633666889845,
        -0.9739065285171717, 0.9739065285171717
    };
    // 对应权重
    double weights[10] = {
        0.2955242247147529, 0.2955242247147529,
        0.2692667193099963, 0.2692667193099963,
        0.2190863625159820, 0.2190863625159820,
        0.1494513491505806, 0.1494513491505806,
        0.0666713443086881, 0.0666713443086881
    };

    double sum = 0.0;
    for (int i = 0; i < n; ++i) {
        double x = (nodes[i] + 1.0) / 2.0;  // 变换到[0,1]
        sum += weights[i] * f(x);
    }
    return sum / 2.0;  // 缩放因子为0.5
}

// 函数：y = sin(x)，似乎多此一举
// double sin_func(double x) {
//     return sin(x);
// }

int main() {
    double result = gauss_integral(sin);
    cout << "The integral of sin(x) from 0 to 1 is approximately: " << result << endl;
    return 0;
}