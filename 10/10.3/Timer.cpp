#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <map>
#include <vector>
#include <algorithm>
#include <chrono>

using namespace std;

// 观察者接口
// 任何想接收“定时器超时”通知的类，都要实现这个接口
class ITimerObserver {
public:
    virtual ~ITimerObserver() = default;

    // 当某个定时器触发时被调用
    virtual void onTimeout(int timerId) = 0;
};

// 被观察者基类（Subject）
class TimerSubject {
public:
    // 注册观察者
    void addObserver(ITimerObserver *obs) {
        lock_guard<mutex> lock(observerMutex_);
        observers_.push_back(obs);
    }

    // 取消注册
    void removeObserver(ITimerObserver *obs) {
        lock_guard<mutex> lock(observerMutex_);
        observers_.erase(
            remove(observers_.begin(), observers_.end(), obs),
            observers_.end()
        );
    }

protected:
    // 通知所有观察者：某个定时器触发了
    void notifyTimeout(int timerId) {
        vector<ITimerObserver*> copy;
        {
            lock_guard<mutex> lock(observerMutex_);
            copy = observers_; // 拷贝一份，避免回调内部修改 observers_
        }
        for (auto *obs : copy) {
            if (obs) {
                obs->onTimeout(timerId);
            }
        }
    }

private:
    vector<ITimerObserver*> observers_;
    mutex observerMutex_;
};

// 定时任务数据结构
enum class TimerType {
    OneShot,   // 非周期，只触发一次
    Periodic   // 周期性触发
};

struct TimerTask {
    int id;                         // 定时器编号
    TimerType type;                 // 类型：一次性 or 周期性
    chrono::milliseconds interval;  // 周期 / 延时
    chrono::steady_clock::time_point nextExpire; // 下一次触发时间点
};

// 定时器管理类（多线程 + 观察者）
class TimerManager : public TimerSubject {
public:
    TimerManager()
        : stopping_(false), nextId_(1),
          worker_(&TimerManager::threadFunc, this) // 启动工作线程
    {}

    ~TimerManager() {
        {
            // 设置停止标记，并唤醒线程
            lock_guard<mutex> lock(mutex_);
            stopping_ = true;
            cv_.notify_all();
        }
        if (worker_.joinable()) {
            worker_.join(); // 等待工作线程退出
        }
    }
    // 启动一个定时器：interval 毫秒后触发；
    // 若为周期定时器，则之后每隔 interval 触发
    int startTimer(chrono::milliseconds interval, TimerType type) {
        lock_guard<mutex> lock(mutex_);
        int id = nextId_++;

        TimerTask task;
        task.id = id;
        task.type = type;
        task.interval = interval;
        task.nextExpire = chrono::steady_clock::now() + interval;

        tasks_[id] = task;

        // 新任务加入，唤醒工作线程，让它重新计算等待时间
        cv_.notify_all();

        return id;
    }

    // 停止一个定时器
    void stopTimer(int id) {
        lock_guard<mutex> lock(mutex_);
        auto it = tasks_.find(id);
        if (it != tasks_.end()) {
            tasks_.erase(it); // 直接从任务集合中删除
            cv_.notify_all(); // 唤醒线程，重新计算最近一次触发时间
        }
    }

private:
    // 工作线程函数：循环寻找最近要触发的定时器，等待并在时间到时通知
    void threadFunc() {
        unique_lock<mutex> lock(mutex_);

        while (!stopping_) {
            if (tasks_.empty()) {
                // 没有定时任务，就一直等到有任务或者停止
                cv_.wait(lock, [this] {
                    return stopping_ || !tasks_.empty();
                });
                continue;
            }

            // 找到最近要触发的定时器任务
            auto nextIter = min_element(
                tasks_.begin(), tasks_.end(),
                [](const pair<const int, TimerTask> &a,
                   const pair<const int, TimerTask> &b) {
                    return a.second.nextExpire < b.second.nextExpire;
                }
            );

            auto now = chrono::steady_clock::now();
            auto nextExpire = nextIter->second.nextExpire;

            if (nextExpire <= now) {
                // 已经到时间了，取出任务副本
                TimerTask task = nextIter->second;

                if (task.type == TimerType::OneShot) {
                    // 一次性定时器：删掉任务
                    tasks_.erase(nextIter);
                } else {
                    // 周期定时器：更新下一次触发时间
                    nextIter->second.nextExpire = now + task.interval;
                }

                // 通知前先解锁，避免回调执行时间过长影响其它操作
                lock.unlock();

                // 通知所有观察者：这个定时器触发了
                notifyTimeout(task.id);

                // 再次加锁，回到循环
                lock.lock();
            } else {
                // 还没到时间，等待到最近的触发时间点或被唤醒（有新任务 / 停止等）
                cv_.wait_until(lock, nextExpire);
                // 被唤醒后会重新进入 while 开头，重新判断 stopping_ / tasks_
            }
        }
    }

private:
    bool stopping_;                       // 是否停止标记
    int nextId_;                          // 定时器 ID 分配
    map<int, TimerTask> tasks_;           // 当前所有定时任务

    mutex mutex_;                         // 保护 tasks_ 等数据
    condition_variable cv_;               // 用于线程等待/唤醒
    thread worker_;                       // 工作线程
};

// 一个简单的观察者实现
class MyTimerObserver : public ITimerObserver {
public:
    void onTimeout(int timerId) override {
        cout << "[观察者] 计时器 " << timerId
             << " 超时, 线程 id = " << this_thread::get_id()
             << endl;
    }
};

// 测试函数
int main() {
    cout << "主线程 id: " << this_thread::get_id() << endl;

    TimerManager manager;
    MyTimerObserver observer;

    // 注册观察者
    manager.addObserver(&observer);

    // 创建一个非周期定时器：1 秒后触发一次
    int t1 = manager.startTimer(chrono::milliseconds(1000),
                                TimerType::OneShot);
    cout << "非周期定时器开始计时, id = " << t1 << endl;

    // 创建一个周期定时器：每 500ms 触发一次
    int t2 = manager.startTimer(chrono::milliseconds(500),
                                TimerType::Periodic);
    cout << "500ms 周期定时器开始计时, id = " << t2 << endl;

    // 主线程先睡 3 秒，期间可以看到周期定时器多次触发
    this_thread::sleep_for(chrono::seconds(3));
    cout << "主线程睡 3 秒后, 500ms 周期定时器触发 "
         << (3 * 2) << " 次" << endl;
    // 停止周期定时器
    cout << "定时器停止计时, id = " << t2 << endl;
    manager.stopTimer(t2);

    // 再等 2 秒，观察是否还有 t2 的输出（应该没有）
    this_thread::sleep_for(chrono::seconds(2));
    cout << "主线程等待2秒"<< endl;
    cout << "程序结束。" << endl;
    return 0;
}
