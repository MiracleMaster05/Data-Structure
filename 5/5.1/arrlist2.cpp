#include <algorithm>  // for std::copy
#include <cstddef>    // for size_t
#include <iostream>
#include <stdexcept>  // for out of range
#include <iomanip>    // for std::fixed and std::setprecision

template <typename T>
class ArrList {
public:
    ArrList(size_t initial_capacity = 10,
            bool use_doubling = true,
            size_t fixed_increment = 10);
    ~ArrList();
    void append(const T& value);
    size_t get_size() const { return size_; }
    size_t get_capacity() const { return capacity_; }
    // 新增：获取总赋值次数的接口
    size_t get_assignment_count() const { return assignment_count_; } 
    const T& operator[](size_t index) const;

private:
    T* data;
    size_t size_;
    size_t capacity_;
    bool use_doubling_;
    size_t fixed_increment_;
    // 新增：用于计数的成员变量
    size_t assignment_count_; 

    void resize();
};

// --- 实现部分 ---

// 在构造函数中初始化计数器
template <typename T>
ArrList<T>::ArrList(size_t initial_capacity,
                    bool use_doubling,
                    size_t fixed_increment):
    size_(0),
    capacity_(initial_capacity), 
    use_doubling_(use_doubling), 
    fixed_increment_(fixed_increment),
    assignment_count_(0) { // 初始化计数器为0
    data = new T[capacity_];
}

template <typename T>
ArrList<T>::~ArrList() {
    delete[] data;
}

template <typename T>
void ArrList<T>::append(const T& value) {
    if (size_ == capacity_) {
        resize();
    }
    data[size_++] = value;
    assignment_count_++; // 每次append计一次赋值
}

template <typename T>
void ArrList<T>::resize() {
    size_t new_capacity;
    if (use_doubling_) {
        new_capacity = capacity_ * 2;
        if (new_capacity == 0) new_capacity = 1;
    } else {
        new_capacity = capacity_ + fixed_increment_;
    }

    T* new_data = new T[new_capacity];
    
    // 在拷贝前记录拷贝操作的赋值次数
    assignment_count_ += size_; // std::copy 进行了 size_ 次赋值操作
    std::copy(data, data + size_, new_data);

    delete[] data;
    data = new_data;
    capacity_ = new_capacity;
}

template <typename T>
const T& ArrList<T>::operator[](size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Index out of range");
    }
    return data[index];
}

// 显式实例化
template class ArrList<int>;

// --- main函数修改为实验验证模式 ---

void run_experiment(int n) {
    std::cout << "------------------------------------------" << std::endl;
    std::cout << "Running experiment for n = " << n << " appends\n" << std::endl;

    // 1. 翻倍策略实验
    ArrList<int> list_doubling(1, true); // 初始容量1
    for (int i = 0; i < n; ++i) {
        list_doubling.append(i);
    }
    size_t doubling_assignments = list_doubling.get_assignment_count();
    double doubling_amortized = static_cast<double>(doubling_assignments) / n;

    std::cout << "[Doubling Strategy]" << std::endl;
    std::cout << "Final Size: " << list_doubling.get_size() 
              << ", Final Capacity: " << list_doubling.get_capacity() << std::endl;
    std::cout << "Total assignments: " << doubling_assignments << std::endl;
    std::cout << "Amortized assignments per append: " << std::fixed << std::setprecision(2) << doubling_amortized << std::endl;
    std::cout << std::endl;

    // 2. 固定增量策略实验
    // 设置一个相对合理的固定增量，比如n的1%或者一个固定值100
    size_t fixed_increment_value = (n / 100 >= 10) ? (n / 100) : 10; 
    ArrList<int> list_fixed(1, false, fixed_increment_value); // 初始容量1
    for (int i = 0; i < n; ++i) {
        list_fixed.append(i);
    }
    size_t fixed_assignments = list_fixed.get_assignment_count();
    double fixed_amortized = static_cast<double>(fixed_assignments) / n;

    std::cout << "[Fixed Increment Strategy (increment=" << fixed_increment_value << ")]" << std::endl;
    std::cout << "Final Size: " << list_fixed.get_size() 
              << ", Final Capacity: " << list_fixed.get_capacity() << std::endl;
    std::cout << "Total assignments: " << fixed_assignments << std::endl;
    std::cout << "Amortized assignments per append: " << std::fixed << std::setprecision(2) << fixed_amortized << std::endl;
}


int main() {
    run_experiment(100);
    run_experiment(1000);
    run_experiment(10000);
    run_experiment(100000); // 尝试一个更大的n值

    return 0;
}