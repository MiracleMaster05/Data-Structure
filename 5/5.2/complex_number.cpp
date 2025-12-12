#include <iostream>
#include <stdexcept>
#include <cmath>

class Complex {
private:
    double real;
    double imag;
public:
    // 1) 默认构造函数
    Complex() : real(0.0), imag(0.0) {}

    // 2) 将双精度数赋值给实部，虚部为 0
    Complex(double r) : real(r), imag(0.0) {}

    // 3) 将两个双精度数分别赋给实部和虚部
    Complex(double r, double i) : real(r), imag(i) {}

    // 获取与修改实部和虚部
    double getReal() const { return real; }
    double getImag() const { return imag; }
    void setReal(double r) { real = r; }
    void setImag(double i) { imag = i; }

    // 运算符重载：+ - * /
    Complex operator+(const Complex& c) const {
        return Complex(real + c.real, imag + c.imag);
    }

    Complex operator-(const Complex& c) const {
        return Complex(real - c.real, imag - c.imag);
    }

    Complex operator*(const Complex& c) const {
        return Complex(real * c.real - imag * c.imag,
                       real * c.imag + imag * c.real);
    }

    Complex operator/(const Complex& c) const {
        double quadratic_sum = c.real * c.real + c.imag * c.imag;
        if (abs(quadratic_sum) - 0.0 <= 1e-14) 
            throw std::runtime_error("division by zero complex");
        return Complex((real * c.real + imag * c.imag) / quadratic_sum,
                       (imag * c.real - real * c.imag) / quadratic_sum);
    }

    // 流输出重载
    friend std::ostream& operator<<(std::ostream& os, const Complex& c) {
        os << c.real;
        if (c.imag == 0) return os;
        else if (c.imag > 0) os << " + " << c.imag << "i";
        else os << " - " << -c.imag << "i";
        return os;
    }
};
int main(){
    Complex c1;               // 0 + 0i
    Complex c2(3.0);          // 3 + 0i
    Complex c3(2.0, 4.0);     // 2 + 4i

    Complex sum = c2 + c3;    // 5 + 4i
    Complex sub = c2 - c3;   // 1 - 4i
    Complex mul = c2 * c3;   // 6 + 12i
    Complex div = c2 / c3;   // 0.3 - 0.6i

    std::cout << "c1: " << c1 << std::endl;
    std::cout << "c2: " << c2 << std::endl;
    std::cout << "c3: " << c3 << std::endl;
    std::cout << "sum: " << sum << std::endl;
    std::cout << "sub: " << sub << std::endl;
    std::cout << "mul: " << mul << std::endl;
    std::cout << "div: " << div << std::endl;
 
    return 0;
}