#include "services/Scheduler.h"

Scheduler::Scheduler() : 
    logger(Logger::getInstance()),
    running(false),
    tickCount(0) {
}

Scheduler& Scheduler::getInstance() {
    static Scheduler instance;
    return instance;
}

void Scheduler::init() {
    logger.info("Scheduler", "Initializing Scheduler");
    logger.info("Scheduler", "Scheduler initialized successfully");
}

void Scheduler::start() {
    logger.info("Scheduler", "Starting Scheduler");
    running = true;
    tickCount = 0;
}

void Scheduler::stop() {
    logger.info("Scheduler", "Stopping Scheduler");
    running = false;
}

void Scheduler::tick() {
    if (!running) {
        return;
    }
    
    tickCount++;
    
    // 每100ms执行一次周期性任务
    if (tickCount % TASK_PERIOD_MS == 0) {
        logger.debug("Scheduler", "Executing periodic task");
        if (periodicTask) {
            periodicTask();
        }
    }
}

void Scheduler::registerPeriodicTask(TaskFunction task) {
    periodicTask = task;
    logger.info("Scheduler", "Periodic task registered");
}