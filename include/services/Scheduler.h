#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "common/Logger.h"
#include <functional>

class Scheduler {
public:
    using TaskFunction = std::function<void()>;
    
    static Scheduler& getInstance();
    
    void init();
    void start();
    void stop();
    void tick();
    void registerPeriodicTask(TaskFunction task);

private:
    Scheduler();
    Scheduler(const Scheduler&) = delete;
    Scheduler& operator=(const Scheduler&) = delete;
    
    static constexpr uint32_t TASK_PERIOD_MS = 100;
    
    Logger& logger;
    TaskFunction periodicTask;
    bool running;
    uint32_t tickCount;
};

#endif // SCHEDULER_H