#pragma once
#include <vector>
#include <thread>
#include <queue>
#include <functional>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <future>

class ThreadManager {
public:
    ThreadManager(size_t numThreads = 0);
    ~ThreadManager();

    // 提交任务到线程池
    template<typename Func, typename... Args>
    auto Submit(Func&& func, Args&&... args) 
        -> std::future<typename std::result_of<Func(Args...)>::type>;

    void WaitForAllTasks();
    size_t GetActiveThreadCount() const;

private:
    void WorkerThread();

    std::vector<std::thread> threads_;
    std::queue<std::function<void()>> tasks_;
    std::mutex queueMutex_;
    std::condition_variable condition_;
    std::atomic<bool> stop_;
    std::atomic<size_t> activeThreads_;
    size_t totalThreads_;
};

// 模板方法实现
template<typename Func, typename... Args>
auto ThreadManager::Submit(Func&& func, Args&&... args) 
    -> std::future<typename std::result_of<Func(Args...)>::type> {
    
    using return_type = typename std::result_of<Func(Args...)>::type;
    
    // 创建任务包
    auto task = std::make_shared<std::packaged_task<return_type()>>(
        std::bind(std::forward<Func>(func), std::forward<Args>(args)...)
    );
    
    std::future<return_type> res = task->get_future();
    
    {
        std::unique_lock<std::mutex> lock(queueMutex_);
        
        // 如果线程池已停止，不再接受新任务
        if (stop_) {
            throw std::runtime_error("ThreadManager is stopped");
        }
        
        // 将任务添加到队列
        tasks_.emplace([task]() {
            (*task)();
        });
    }
    
    // 通知一个等待的线程有新任务
    condition_.notify_one();
    
    return res;
}