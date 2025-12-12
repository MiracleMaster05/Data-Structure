#include <iostream>
#include <vector>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <memory>
#include <random>

using namespace std;

// 命令接口：抽象命令
class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void execute() = 0;   // 核心统一接口
};

// 前向声明
class TaskQueue;

// Monte Carlo 采样任务
class MonteCarloCommand : public ICommand {
public:
    MonteCarloCommand(size_t samples, atomic<long long>& globalHits)
        : m_samples(samples), m_globalHits(globalHits) {}

    void execute() override {
        // 准备随机数发生器
        thread_local mt19937_64 rng(random_device{}());
        uniform_real_distribution<double> dist(0.0, 1.0); // [0, 1) 均匀分布
        // m_samples 次：
        long long localHits = 0; // 局部命中计数
        for (size_t i = 0; i < m_samples; ++i) {
            double x = dist(rng);
            double y = dist(rng);
            if (x * x + y * y <= 1.0) {
                ++localHits;
            }
        }
        // 循环结束后将 localHits 加到 m_globalHits
        m_globalHits.fetch_add(localHits, memory_order_relaxed);
    }

private:
    size_t m_samples;                // 该命令要做多少次随机实验
    atomic<long long>& m_globalHits; // 全局命中计数器（引用）
};

// 任务队列
class TaskQueue {
public:
    using CommandPtr = shared_ptr<ICommand>;

    void push(CommandPtr cmd) {
        {
            lock_guard<mutex> lock(m_mutex);
            m_queue.push(move(cmd));
        }
        m_cv.notify_one();
    }

    // 阻塞式弹出任务，若队列为空，线程阻塞等待
    // 若队列非空，返回队头任务并弹出；
    // 若队列空且未停止，等待；
    // 若队列空且已停止，返回空指针，提示工作线程退出。
    CommandPtr pop() {
        unique_lock<mutex> lock(m_mutex);
        m_cv.wait(lock, [&] {
            return !m_queue.empty() || m_stopped;
        });// 等待条件满足或队列非空

        if (m_queue.empty()) {
            // 队列空且 m_stopped = true
            return nullptr;
        }

        auto cmd = move(m_queue.front()); // 获取队头任务
        m_queue.pop();
        return cmd;
    }

    // 通知队列停止：不再接收新的任务，并唤醒所有等待线程
    void stop() {
        {
            lock_guard<mutex> lock(m_mutex);
            m_stopped = true;
        }
        m_cv.notify_all();
    }

private:
    queue<CommandPtr> m_queue;
    mutex m_mutex;
    condition_variable m_cv;
    bool m_stopped{false};
};

// 线程池：执行命令的工作线程集合
class ThreadPool {
public:
    ThreadPool(size_t threadCount, TaskQueue& queue)
        : m_queue(queue) // 初始化任务队列引用
    {
        for (size_t i = 0; i < threadCount; ++i) {
            m_workers.emplace_back([this] { workerLoop(); });
        }
    }
    // 析构时确保所有线程都已完成工作
    ~ThreadPool() {
        join();
    }

    void join() { // 等待所有线程完成工作
        if (!m_joined) {
            for (auto& t : m_workers) {
                if (t.joinable()) {
                    t.join();
                }
            }
            m_joined = true;
        }
    }

private:
    void workerLoop() {
        for (;;) {
            auto cmd = m_queue.pop();
            if (!cmd) {
                // 收到空指针，说明队列已停止且无剩余任务
                break;
            }
            cmd->execute();
        }
    }

    TaskQueue& m_queue;
    vector<thread> m_workers;
    bool m_joined{false};
};

// 组装并计算 Pi
int main() {
    // 参数设置
    size_t totalSamples   = 10'000'000'000; // 总样本数
    size_t samplesPerTask = 1'000'000;    // 每个命令处理的样本数
    size_t threadCount    = thread::hardware_concurrency();
    if (threadCount == 0) {
        threadCount = 4; // 兜底
    }

    // 需要多少个命令对象
    size_t taskCount = (totalSamples + samplesPerTask - 1) / samplesPerTask;

    // 全局命中计数器，由所有命令共享
    atomic<long long> globalHits{0};

    // 任务队列 & 线程池
    TaskQueue queue;
    ThreadPool pool(threadCount, queue);

    // 创建命令对象并入队
    for (size_t i = 0; i < taskCount; ++i) {
        size_t thisTaskSamples = samplesPerTask;
        // 最后一个任务可能不足一个整块
        if ((i + 1) * samplesPerTask > totalSamples) {
            thisTaskSamples = totalSamples - i * samplesPerTask;
        }
        auto cmd = make_shared<MonteCarloCommand>(thisTaskSamples, globalHits);
        queue.push(move(cmd)); // 入队
    }

    // 告知任务队列任务已经全部提交
    queue.stop();

    // 等待所有线程完成工作
    pool.join();

    // 汇总结果，估计 π
    long long hits = globalHits.load(memory_order_relaxed);
    double pi = 4.0 * static_cast<double>(hits) / static_cast<double>(totalSamples);

    cout << "Total samples: " << totalSamples << "\n";
    cout << "Hits in quarter circle: " << hits << "\n";
    cout << "Estimated pi: " << pi << "\n";

    return 0;
}
