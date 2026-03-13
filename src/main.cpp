#include "common/Logger.h"
#include "drivers/Port.h"
#include "drivers/Dio.h"
#include "iohwab/IoHwAb.h"
#include "services/Scheduler.h"
#include "rte/Rte.h"
#include "app/ButtonLedController.h"

int main() {
    Logger& logger = Logger::getInstance();
    logger.info("Main", "Starting AUTOSAR Classic LED Button Demo");
    
    // 初始化模块
    logger.info("Main", "Initializing modules");
    
    // 初始化Drivers
    Port::getInstance().init();
    Dio::getInstance().init();
    
    // 初始化IoHwAb
    IoHwAb::getInstance().init();
    
    // 初始化RTE
    Rte::getInstance().init();
    
    // 初始化Application
    ButtonLedController::getInstance().init();
    
    // 初始化Scheduler
    Scheduler& scheduler = Scheduler::getInstance();
    scheduler.init();
    
    // 注册周期性任务
    scheduler.registerPeriodicTask([]() {
        ButtonLedController::getInstance().run();
    });
    
    // 启动Scheduler
    scheduler.start();
    
    // 模拟100ms tick事件，运行10个完整周期
    // 每个周期包含10个按钮状态，每个状态需要一个tick
    logger.info("Main", "Running simulation");
    
    // 运行10个周期，每个周期10个状态，每个状态需要100个tick
    // 总共需要10 * 10 * 100 = 10000个tick
    for (int i = 0; i < 10000; ++i) {
        scheduler.tick();
        // 模拟1ms延迟
        // 在实际系统中，这会由硬件定时器中断触发
    }
    
    // 停止Scheduler
    scheduler.stop();
    
    logger.info("Main", "AUTOSAR Classic LED Button Demo completed");
    
    return 0;
}