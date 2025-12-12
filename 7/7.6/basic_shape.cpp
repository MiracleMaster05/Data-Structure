#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

const double PI = 3.14159265358979323846;

struct Point {  // 坐标点
    double x, y;
    Point(double xx=0, double yy=0): x(xx), y(yy) {}
};

//  计算两点间距离
static double dist(const Point& a, const Point& b) {
    double dx = a.x - b.x, dy = a.y - b.y;
    return std::sqrt(dx*dx + dy*dy);
}

// 三角形
class Triangle {
private:
    Point p1, p2, p3;
public:
    Triangle(const Point& a, const Point& b, const Point& c): p1(a), p2(b), p3(c) {}

    void print() const {
        cout << "Triangle："
             << "A(" << p1.x << ", " << p1.y << "), \n"
             << "B(" << p2.x << ", " << p2.y << "), \n"
             << "C(" << p3.x << ", " << p3.y << ")\n";
    }
    double perimeter() const {
        return dist(p1,p2) + dist(p2,p3) + dist(p3,p1);
    }
    double area() const {
        // 鞋带公式的绝对值一半
        double s = p1.x*p2.y + p2.x*p3.y + p3.x*p1.y
                 - p1.y*p2.x - p2.y*p3.x - p3.y*p1.x;
        return std::fabs(s) * 0.5;
    }
};

// 矩形
class Rectangle {
private:
    Point p1, p2, p3, p4; // 逆时针顺序的四个顶点
public:
    Rectangle(const Point& a, const Point& b, const Point& c, const Point& d) {
        p1 = a;
        p2 = b;
        p3 = c;
        p4 = d;
    }
    void print() const {
        cout << "Rectangle："
             << "A(" << p1.x << ", " << p1.y << "), \n"
             << "B(" << p2.x << ", " << p2.y << "), \n"
             << "C(" << p3.x << ", " << p3.y << "), \n"
             << "D(" << p4.x << ", " << p4.y << "), \n"
             << "A(" << p1.x << ", " << p1.y << ")\n";
    }
    double perimeter() const {
        return dist(p1,p2) + dist(p2,p3) + dist(p3,p4) + dist(p4,p1);
    }
    double area() const {
        return dist(p1,p2) * dist(p2,p3);
    }
};

// 正方形
class Square {
private:
    Point p1, p2, p3, p4; // 逆时针顺序的四个顶点
public:
    Square(const Point& a, const Point& b, const Point& c, const Point& d) {
        p1 = a;
        p2 = b;
        p3 = c;
        p4 = d;
    }
    void print() const {
        cout << "Square："
             << "A(" << p1.x << ", " << p1.y << "), \n" 
             << "B(" << p2.x << ", " << p2.y << "), \n"
             << "C(" << p3.x << ", " << p3.y << "), \n"
             << "D(" << p4.x << ", " << p4.y << "), \n"
             << "A(" << p1.x << ", " << p1.y << ")\n";
    }
    double perimeter() const {
        return 4.0 * dist(p1,p2); // 四边相等
    }
    double area() const {
        double side = dist(p1,p2);
        return side * side;
    }
};

// 圆
class Circle {
private:
    Point center;
    double r; // 半径 >= 0
public:
    Circle(double cx, double cy, double radius): center(cx,cy), r(radius) {}
    void print() const {
        cout << "Circle："
             << "O(" << center.x << ", " << center.y << "), "
             << "r = " << r << "\n";
    }
    double perimeter() const { return 2.0 * PI * std::fabs(r); } // 圆周长
    double area() const { return PI * r * r; }
};

int main() {
    cout.setf(std::ios::fixed);  // 固定小数点格式
    cout << setprecision(4);     // 设置小数点后4位

    // 构造一些样例
    Triangle t1(Point(0,0), Point(3,0), Point(0,4));
    Rectangle r1(Point(1,1), Point(6,1), Point(6,3), Point(1,3));
    Square s1(Point(2,-1), Point(5,-1), Point(5,-4), Point(2,-4));
    Circle c1(3 ,3 , 2.5);

    // 打印
    t1.print();
    r1.print();
    s1.print();
    c1.print();

    // 分别计算
    cout << "\n单个图形的周长与面积:\n";
    cout << "Triangle: P=" << t1.perimeter() << ", S=" << t1.area() << "\n";
    cout << "Rectangle: P=" << r1.perimeter() << ", S=" << r1.area() << "\n";
    cout << "Square: P=" << s1.perimeter() << ", S=" << s1.area() << "\n";
    cout << "Circle: P=" << c1.perimeter() << ", S=" << c1.area() << "\n";

    // // 统计总和
    // double totalP = t1.perimeter() + r1.perimeter() + s1.perimeter() + c1.perimeter();
    // double totalS = t1.area() + r1.area() + s1.area() + c1.area();

    // cout << "\n总周长与总面积:\n";
    // cout << "Total Perimeter = " << totalP << "\n";
    // cout << "Total Area      = " << totalS << "\n" << endl;

    return 0;
}
