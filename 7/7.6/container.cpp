#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

const double PI = 3.14159265358979323846;

struct Point {
    double x, y;
    Point(double xx=0, double yy=0): x(xx), y(yy) {}
};

static double dist(const Point& a, const Point& b) {
    double dx = a.x - b.x, dy = a.y - b.y;
    return std::sqrt(dx*dx + dy*dy);
}

// 抽象基类
class Shape2D {
public:
    virtual ~Shape2D() {}
    virtual double area() const = 0;
    virtual double perimeter() const = 0;
    virtual void print() const = 0;
    // clone：用于“面向接口编程”的多态复制
    virtual Shape2D* clone() const = 0;
};

// 三角形
class Triangle : public Shape2D {
private:
    Point p1, p2, p3;
public:
    Triangle(const Point& a, const Point& b, const Point& c): p1(a), p2(b), p3(c) {}
    // 复制构造函数
    Triangle(const Triangle& other): p1(other.p1), p2(other.p2), p3(other.p3) {}

    virtual double area() const {
        double s = p1.x*p2.y + p2.x*p3.y + p3.x*p1.y
                 - p1.y*p2.x - p2.y*p3.x - p3.y*p1.x;
        return std::fabs(s) * 0.5;
    }
    virtual double perimeter() const {
        return dist(p1,p2) + dist(p2,p3) + dist(p3,p1);
    }
    virtual void print() const {
        cout << "[Triangle] "
             << "A(" << p1.x << ", " << p1.y << "), "
             << "B(" << p2.x << ", " << p2.y << "), "
             << "C(" << p3.x << ", " << p3.y << ")\n";
    }
    virtual Shape2D* clone() const { return new Triangle(*this); }
};

// 矩形（轴对齐）
class Rectangle : public Shape2D {
private:
    Point leftBottom;
    double width, height;
public:
    Rectangle(double x=0, double y=0, double w=0, double h=0)
        : leftBottom(x,y), width(w), height(h) {}
    Rectangle(const Rectangle& r)
        : leftBottom(r.leftBottom), width(r.width), height(r.height) {}

    virtual double area()
        const { return std::fabs(width) * std::fabs(height); }
    virtual double perimeter() 
        const { return 2.0*(std::fabs(width)+std::fabs(height)); }
    virtual void print() const {
        Point A = leftBottom;
        Point B(leftBottom.x + width, leftBottom.y);
        Point C(leftBottom.x + width, leftBottom.y + height);
        Point D(leftBottom.x, leftBottom.y + height);
        cout << "[Rectangle] "
             << "A(" << A.x << ", " << A.y << "), "
             << "B(" << B.x << ", " << B.y << "), "
             << "C(" << C.x << ", " << C.y << "), "
             << "D(" << D.x << ", " << D.y << ")\n";
    }
    virtual Shape2D* clone() const { return new Rectangle(*this); }
};

// 正方形（轴对齐）
class Square : public Shape2D {
private:
    Point leftBottom;
    double side;
public:
    Square(double x=0, double y=0, double s=0): leftBottom(x,y), side(s) {}
    Square(const Square& s): leftBottom(s.leftBottom), side(s.side) {}

    virtual double area() const { return std::fabs(side)*std::fabs(side); }
    virtual double perimeter() const { return 4.0*std::fabs(side); }
    virtual void print() const {
        Point A = leftBottom;
        Point B(leftBottom.x + side, leftBottom.y);
        Point C(leftBottom.x + side, leftBottom.y + side);
        Point D(leftBottom.x, leftBottom.y + side);
        cout << "[Square] "
             << "A(" << A.x << ", " << A.y << "), "
             << "B(" << B.x << ", " << B.y << "), "
             << "C(" << C.x << ", " << C.y << "), "
             << "D(" << D.x << ", " << D.y << ")\n";
    }
    virtual Shape2D* clone() const { return new Square(*this); }
};

// 任意封闭多边形
class Polygon : public Shape2D {
protected:
    Point* pts; // 顶点数组（按顺序封闭：0..n-1）
    int n;

    void allocAndCopy(const Point* arr, int m) {
        n = m;
        if (n > 0) {
            pts = new Point[n];
            for (int i=0; i<n; ++i) pts[i] = arr[i];
        } else {
            pts = 0;
        }
    }
    // 供派生类使用的打印工具：自定义标签
    void printWithTag(const char* tag) const {
        cout << tag;
        for (int i=0; i<n; ++i) {
            cout << (i==0 ? "" : " ")
                 << (char)('A'+ (i%26)) << "(" << pts[i].x << ", " << pts[i].y << ")";
            if (i+1<n) cout << ", ";
        }
        cout << "\n";
    }

public:
    Polygon(): pts(0), n(0) {}
    Polygon(const Point* arr, int m) : pts(0), n(0) { allocAndCopy(arr, m); }
    Polygon(const Polygon& other) : pts(0), n(0) { allocAndCopy(other.pts, other.n); }
    Polygon& operator=(const Polygon& other) {
        if (this == &other) return *this;
        delete [] pts;
        allocAndCopy(other.pts, other.n);
        return *this;
    }
    virtual ~Polygon() { delete [] pts; }

    virtual double area() const {
        // 鞋带公式
        if (n < 3) return 0.0;
        double s = 0.0;
        for (int i=0; i<n; ++i) {
            int j = (i + 1) % n;
            s += pts[i].x * pts[j].y - pts[i].y * pts[j].x;
        }
        return std::fabs(s) * 0.5;
    }
    virtual double perimeter() const {
        if (n < 2) return 0.0;
        double p = 0.0;
        for (int i=0; i<n; ++i) {
            int j = (i + 1) % n;
            p += dist(pts[i], pts[j]);
        }
        return p;
    }
    virtual void print() const {
        printWithTag("[Polygon] ");
    }
    virtual Shape2D* clone() const { return new Polygon(*this); }
};

// 任意四边形
class Quadrilateral : public Polygon {
public:
    Quadrilateral(const Point& a, const Point& b, const Point& c, const Point& d) {
        Point arr[4] = {a,b,c,d};
        allocAndCopy(arr, 4);
    }
    Quadrilateral(const Quadrilateral& q): Polygon(q) {}

    virtual void print() const {
        printWithTag("[Quadrilateral] ");
    }
    virtual Shape2D* clone() const { return new Quadrilateral(*this); }
};

// 圆
class Circle : public Shape2D {
private:
    Point center;
    double r;
public:
    Circle(double cx=0, double cy=0, double radius=0): center(cx,cy), r(radius) {}
    Circle(const Circle& c): center(c.center), r(c.r) {}

    virtual double area() const { return PI * r * r; }
    virtual double perimeter() const { return 2.0 * PI * std::fabs(r); }
    virtual void print() const {
        cout << "[Circle] "
             << "O(" << center.x << ", " << center.y << "), "
             << "r = " << r << "\n";
    }
    virtual Shape2D* clone() const { return new Circle(*this); }
};

// 形状容器（动态数组，深拷贝）
class ShapeBag {
private:
    Shape2D** data;   // 基类指针数组
    int sz;     // 当前元素数量
    int cap;    // 数组容量

    void ensure(int need) {   // 确保容量至少为 need
        if (need <= cap) return;
        int newCap = cap == 0 ? 8 : cap;
        while (newCap < need) newCap <<= 1;  // 翻倍扩容
        Shape2D** nd = new Shape2D*[newCap];
        // 拷贝旧指针
        for (int i=0;i<sz;++i) nd[i] = data[i];
        // 释放旧数组（不释放元素本体）
        delete [] data;
        data = nd;
        cap = newCap;
    }
    void freeAll() {   // 释放所有元素（不包括数组本体）
        for (int i=0;i<sz;++i) {
            delete data[i];
        }
        delete [] data;
        data = 0;
        sz = 0;
        cap = 0;
    }

public:
    ShapeBag(): data(0), sz(0), cap(0) {}

    // 构造函数
    // 传入一组已有的基类指针，容器内部按实际类型完成“拷贝构造”
    ShapeBag(Shape2D** arr, int n): data(0), sz(0), cap(0) {
        ensure(n);
        for (int i=0;i<n;++i) {
            if (Triangle* t = dynamic_cast<Triangle*>(arr[i])) {
                data[sz++] = new Triangle(*t);
            } else if (Rectangle* r = dynamic_cast<Rectangle*>(arr[i])) {
                data[sz++] = new Rectangle(*r);
            } else if (Square* s = dynamic_cast<Square*>(arr[i])) {
                data[sz++] = new Square(*s);
            } else if (Circle* c = dynamic_cast<Circle*>(arr[i])) {
                data[sz++] = new Circle(*c);
            } else if (Quadrilateral* q = dynamic_cast<Quadrilateral*>(arr[i])) {
                data[sz++] = new Quadrilateral(*q);
            } else if (Polygon* pg = dynamic_cast<Polygon*>(arr[i])) {
                data[sz++] = new Polygon(*pg);
            } else {
                // 如果出现未知派生类，退回到虚复制
                data[sz++] = arr[i]->clone();
            }
        }
    }

    // 拷贝构造
    ShapeBag(const ShapeBag& other): data(0), sz(0), cap(0) {
        ensure(other.sz);
        for (int i=0;i<other.sz;++i) {
            data[sz++] = other.data[i]->clone();
        }
    }

    // 赋值运算符
    ShapeBag& operator=(const ShapeBag& other) {
        if (this == &other) return *this;
        // 先清空自身，再复制
        this->freeAll();
        ensure(other.sz);
        for (int i=0;i<other.sz;++i) {
            data[sz++] = other.data[i]->clone();
        }
        return *this;
    }

    ~ShapeBag() { freeAll(); }

    int size() const { return sz; }

    // 添加元素
        void add(const Shape2D& s) {
        ensure(sz+1);
        data[sz++] = s.clone();
    }
    // 多重重载：添加具体类型
    void add(const Triangle& t)   { ensure(sz+1); data[sz++] = new Triangle(t); }
    void add(const Rectangle& r)  { ensure(sz+1); data[sz++] = new Rectangle(r); }
    void add(const Square& s)     { ensure(sz+1); data[sz++] = new Square(s); }
    void add(const Circle& c)     { ensure(sz+1); data[sz++] = new Circle(c); }
    void add(const Polygon& p)       { ensure(sz+1); data[sz++] = new Polygon(p); }
    void add(const Quadrilateral& q) { ensure(sz+1); data[sz++] = new Quadrilateral(q); }
    double totalArea() const {
        double sum = 0;
        for (int i=0;i<sz;++i) sum += data[i]->area();
        return sum;
    }
    double totalPerimeter() const {
        double sum = 0;
        for (int i=0;i<sz;++i) sum += data[i]->perimeter();
        return sum;
    }
    void printAll() const {
        for (int i=0;i<sz;++i) {
            cout << "#" << (i+1) << " ";
            data[i]->print();
        }
    }
};

int main() {
    cout.setf(std::ios::fixed);
    cout << setprecision(4);

    // 一些样例对象
    Triangle t(Point(0,0), Point(3,0), Point(0,4));
    Rectangle r(1, 1, 5, 2);
    Square s(2, -1, 3);
    Circle c(0, 0, 2.5);
    Quadrilateral q(
        Point(0,0), Point(4,0), Point(3,2), Point(0,3)
    );
    Point pent[5] = { Point(0,0), Point(2,0), Point(3,1),
                      Point(1.5,3), Point(-0.5,1) };
    Polygon pg(pent, 5);
    // 面向接口方式
    ShapeBag bag;
    bag.add(t);
    bag.add(r);
    bag.add(s);
    bag.add(c);
    bag.add(q);
    bag.add(pg);

    cout << "ShapeBag（接口编程：clone）\n";
    bag.printAll();
    cout << "Total Perimeter = " << bag.totalPerimeter() << "\n";
    cout << "Total Area      = " << bag.totalArea() << "\n\n";

    // 构造函数中使用 dynamic_cast
    Shape2D* arr[6];
    arr[0] = new Triangle(t);
    arr[1] = new Rectangle(r);
    arr[2] = new Square(s);
    arr[3] = new Circle(c);
    arr[4] = new Quadrilateral(q);
    arr[5] = new Polygon(pg);

    ShapeBag bag2(arr, 6); // 在构造中用 dynamic_cast 判型并拷贝
    cout << "ShapeBag\n";
    bag2.printAll();
    cout << "Total Perimeter = " << bag2.totalPerimeter() << "\n";
    cout << "Total Area      = " << bag2.totalArea() << "\n";

    // 清理临时数组
    for (int i=0;i<6;++i) delete arr[i];

    // 深拷贝验证
    ShapeBag bag3 = bag;       // 拷贝构造
    ShapeBag bag4; bag4 = bag; // 赋值
    cout << "\n[Check] bag3.size=" << bag3.size()
         << ", bag4.size=" << bag4.size() << "\n";

    return 0;
}
