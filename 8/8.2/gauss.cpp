#include <array>
#include <cmath>
#include <chrono>
#include <iostream>
#include <utility>

//Gauss-Legendre 节点表（constexpr）
// N=10 与 N=16
template <int N> struct GLTable;

template<> struct GLTable<10> {
    static constexpr std::array<double,10> x = {
        -0.9739065285171717, -0.8650633666889845, -0.6794095682990244,
        -0.4333953941292472, -0.1488743389816312,  0.1488743389816312,
         0.4333953941292472,  0.6794095682990244,  0.8650633666889845,
         0.9739065285171717
    };
    static constexpr std::array<double,10> w = {
        0.0666713443086881, 0.1494513491505806, 0.2190863625159820,
        0.2692667193099963, 0.2955242247147529, 0.2955242247147529,
        0.2692667193099963, 0.2190863625159820, 0.1494513491505806,
        0.0666713443086881
    };
};

template<> struct GLTable<16> {
    static constexpr std::array<double,16> x = {
        -0.9894009349916499, -0.9445750230732326, -0.8656312023878318, -0.7554044083550030,
        -0.6178762444026438, -0.4580167776572274, -0.2816035507792589, -0.0950125098376374,
         0.0950125098376374,  0.2816035507792589,  0.4580167776572274,  0.6178762444026438,
         0.7554044083550030,  0.8656312023878318,  0.9445750230732326,  0.9894009349916499
    };
    static constexpr std::array<double,16> w = {
        0.0271524594117541, 0.0622535239386479, 0.0951585116824928, 0.1246289712555339,
        0.1495959888165767, 0.1691565193950025, 0.1826034150449236, 0.1894506104550685,
        0.1894506104550685, 0.1826034150449236, 0.1691565193950025, 0.1495959888165767,
        0.1246289712555339, 0.0951585116824928, 0.0622535239386479, 0.0271524594117541
    };
};

// 线性区间映射
inline std::pair<double,double> affine(double a, double b) {
    return { (b - a) / 2.0, (b + a) / 2.0 }; // scale, shift
}

// 面向对象
// 1) 封装参数；2) 抽象被积函数接口；3) 积分器类（使用虚函数调用）

struct Params {
    double a{1.0}, b{1.0}, c{0.0}; // 可按需扩展更多参数
};

// 被积函数抽象基类
struct IFunction {
    virtual double operator()(double x) const = 0;
    virtual ~IFunction() = default;
};

// 示例被积函数：f(x) = a*exp(-b*x) + c*x^2
class PolyExp : public IFunction {
    Params p_;
public:
    explicit PolyExp(Params p) : p_(p) {}
    double operator()(double x) const override {
        return p_.a * std::exp(-p_.b * x) + p_.c * x * x;
    }
};

// OOP 积分器，模板参数控制阶数 N；被积函数以多态接口传入
template<int N>
struct IntegratorOOP {
    static double integrate(const IFunction& f, double a, double b) {
        const auto& X = GLTable<N>::x;
        const auto& W = GLTable<N>::w;
        auto [s, t] = affine(a, b);
        double sum = 0.0;
        for (int i = 0; i < N; ++i) {
            double x = s * X[i] + t;
            sum += W[i] * f(x); // 虚调用
        }
        return s * sum;
    }
};

// 模板/泛型（无虚函数）
// 以任意可调用对象 F 作为被积函数（λ/函数对象/函数指针均可）
template<int N, class F>
inline double gauss_legendre_integrate(F&& f, double a, double b) {
    const auto& X = GLTable<N>::x;
    const auto& W = GLTable<N>::w;
    auto [s, t] = affine(a, b);
    double sum = 0.0;
    for (int i = 0; i < N; ++i) {
        double x = s * X[i] + t;
        sum += W[i] * f(x); // 可内联/去虚拟化
    }
    return s * sum;
}

// 模板函数对象
struct PolyExpT {
    double a{1.0}, b{1.0}, c{0.0};
    inline double operator()(double x) const {
        return a * std::exp(-b * x) + c * x * x;
    }
};

// 微基准测试代码 
template<class Fn>
static double timeit_ms(Fn&& fn, int repeateat = 1000) {
    using namespace std::chrono;
    auto t0 = high_resolution_clock::now();
    volatile double sink = 0.0; // 防止被过度优化
    for (int i = 0; i < repeateat; ++i) sink += fn();
    auto t1 = high_resolution_clock::now();
    (void)sink;
    return duration<double, std::milli>(t1 - t0).count();
}

int main() {
    // 积分区间与参数
    const double L = 0.0, R = 1.0;
    Params p{ 2.0, 3.0, 0.5 }; // a=2, b=3, c=0.5

    // OOP
    PolyExp f_obj{p};
    auto oop10 = [&](){ return IntegratorOOP<10>::integrate(f_obj, L, R); };
    auto oop16 = [&](){ return IntegratorOOP<16>::integrate(f_obj, L, R); };

    // 模板
    PolyExpT f_t{p.a, p.b, p.c};
    auto tpl10 = [&](){ return gauss_legendre_integrate<10>(f_t, L, R); };
    auto tpl16 = [&](){ return gauss_legendre_integrate<16>(f_t, L, R); };

    // 给一个参考输出
    std::cout.setf(std::ios::fixed); std::cout.precision(12);
    std::cout << "[Value] OOP N=10 : " << oop10() << "\n";
    std::cout << "[Value] TPL N=10 : " << tpl10() << "\n";
    std::cout << "[Value] OOP N=16 : " << oop16() << "\n";
    std::cout << "[Value] TPL N=16 : " << tpl16() << "\n";

    // 测试速度：重复次数越大差异越明显
    const int repeat = 2e6;
    double t_oop10 = timeit_ms(oop10, repeat);
    double t_tpl10 = timeit_ms(tpl10, repeat);
    double t_oop16 = timeit_ms(oop16, repeat);
    double t_tpl16 = timeit_ms(tpl16, repeat);

    std::cout << "\n[Time ms] repeat=" << repeat << "\n";
    std::cout << "  OOP  N=10 : " << t_oop10 << "\n";
    std::cout << "  TPL  N=10 : " << t_tpl10 << "\n";
    std::cout << "  OOP  N=16 : " << t_oop16 << "\n";
    std::cout << "  TPL  N=16 : " << t_tpl16 << "\n";

    return 0;
}
