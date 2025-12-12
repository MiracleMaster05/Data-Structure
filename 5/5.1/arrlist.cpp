#include <algorithm>  // for std::copy
#include <cstddef>    // for size_t
#include <iostream>
#include <stdexcept>  // for out of range
#include <iomanip>

template <typename T>
class ArrList {
public:
    ArrList(size_t initial_capacity = 10,   // 默认初始容量
            bool use_doubling = true,       // 是否使用翻倍策略
            size_t fixed_increment = 10);   // 固定增量值
    ~ArrList();
    void append(const T& value);
    size_t get_size() const { return size_; }
    size_t get_capacity() const { return capacity_; }
    size_t get_assignment_count() const { return assignment_count_; }

    const T& operator[](size_t index) const;

private:
    T* data;              // 动态数组指针
    size_t size_;
    size_t capacity_;
    bool use_doubling_;
    size_t fixed_increment_;
    size_t assignment_count_;

    void resize();
};

// 实现部分
template <typename T>
ArrList<T>::ArrList(size_t initial_capacity,
                    bool use_doubling,
                    size_t fixed_increment):
    size_(0),              //成员初始化的列表写法
    capacity_(initial_capacity), 
    use_doubling_(use_doubling), 
    fixed_increment_(fixed_increment),
    assignment_count_(0) {   // 初始化计数器
    data = new T[capacity_];   //动态分配内存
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
        new_capacity = capacity_ * 2;  // 翻倍
        if (new_capacity == 0) new_capacity = 1;  // 避免初始0
    } else {
        new_capacity = capacity_ + fixed_increment_;  // 固定增量
    }

    T* new_data = new T[new_capacity];
    assignment_count_ += size_; // std::copy 进行了 size_ 次赋值操作

    std::copy(data, data + size_, new_data);  // 拷贝旧元素
    delete[] data;  // 释放旧内存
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

int main() {
    // 使用翻倍策略
    ArrList<int> list_doubling(1, true);  //初始容量1
    for (int i = 0; i < 10000; ++i) {
        list_doubling.append(i);
    }
    std::cout << "Doubling Size: " << list_doubling.get_size() << ", Capacity: " << list_doubling.get_capacity() << std::endl;

    // 使用固定增量策略
    ArrList<int> list_fixed(1, false, 5);  //初始容量1，固定增量5
    for (int i = 0; i < 10000; ++i) {
        list_fixed.append(i);
    }
    std::cout << "Fixed Size: " << list_fixed.get_size() << ", Capacity: " << list_fixed.get_capacity() << std::endl;

    return 0;
}