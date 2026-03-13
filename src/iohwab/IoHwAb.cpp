#include "iohwab/IoHwAb.h"

IoHwAb::IoHwAb() : 
    logger(Logger::getInstance()),
    port(Port::getInstance()),
    dio(Dio::getInstance()) {
}

IoHwAb& IoHwAb::getInstance() {
    static IoHwAb instance;
    return instance;
}

void IoHwAb::init() {
    logger.info("IoHwAb", "Initializing IoHwAb");
    
    // 配置按钮引脚为输入
    port.setDirection(BUTTON_PIN, Port::Direction::INPUT);
    port.setMode(BUTTON_PIN, Port::Mode::GPIO);
    
    // 配置LED引脚为输出
    port.setDirection(LED_PIN, Port::Direction::OUTPUT);
    port.setMode(LED_PIN, Port::Mode::GPIO);
    
    // 初始化LED为关闭状态
    dio.write(LED_PIN, false);
    
    logger.info("IoHwAb", "IoHwAb initialized successfully");
}

bool IoHwAb::ReadButton() {
    bool value = dio.read(BUTTON_PIN);
    logger.debug("IoHwAb", "Read button: " + std::to_string(value));
    return value;
}

void IoHwAb::WriteLed(bool value) {
    dio.write(LED_PIN, value);
    logger.debug("IoHwAb", "Write LED: " + std::to_string(value));
}