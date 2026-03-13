#include "app/ButtonLedController.h"
#include "drivers/Dio.h"

ButtonLedController::ButtonLedController() : 
    logger(Logger::getInstance()),
    rte(Rte::getInstance()),
    sequenceIndex(0),
    cycleCount(0) {
}

ButtonLedController& ButtonLedController::getInstance() {
    static ButtonLedController instance;
    return instance;
}

void ButtonLedController::init() {
    logger.info("ButtonLedController", "Initializing ButtonLedController");
    sequenceIndex = 0;
    cycleCount = 0;
    logger.info("ButtonLedController", "ButtonLedController initialized successfully");
}

void ButtonLedController::run() {
    if (cycleCount >= MAX_CYCLES) {
        logger.info("ButtonLedController", "Maximum cycles reached. Stopping.");
        return;
    }
    
    logger.info("ButtonLedController", "Running ButtonLedController task");
    
    // 模拟按钮按下
    simulateButtonPress();
    
    // 读取按钮状态
    bool buttonState;
    rte.Rte_Read_ButtonState(buttonState);
    
    // 处理按钮状态并控制LED
    processButtonState(buttonState);
    
    // 更新序列索引
    sequenceIndex++;
    if (sequenceIndex >= SEQUENCE_LENGTH) {
        sequenceIndex = 0;
        cycleCount++;
        logger.info("ButtonLedController", "Completed cycle " + std::to_string(cycleCount));
    }
}

void ButtonLedController::simulateButtonPress() {
    // 获取当前序列中的按钮状态
    bool buttonState = BUTTON_SEQUENCE[sequenceIndex];
    
    // 直接设置Dio的状态来模拟按钮按下
    Dio::getInstance().write(0, buttonState);
    logger.debug("ButtonLedController", "Simulated button press: " + std::to_string(buttonState));
}

void ButtonLedController::processButtonState(bool buttonState) {
    // 简单的逻辑：按钮按下时LED亮，否则LED灭
    bool ledCommand = buttonState;
    rte.Rte_Write_LedCommand(ledCommand);
    logger.info("ButtonLedController", "Processed button state: " + std::to_string(buttonState) + ", LED command: " + std::to_string(ledCommand));
}