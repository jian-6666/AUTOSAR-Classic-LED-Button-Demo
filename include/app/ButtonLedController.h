#ifndef BUTTON_LED_CONTROLLER_H
#define BUTTON_LED_CONTROLLER_H

#include "common/Logger.h"
#include "rte/Rte.h"

class ButtonLedController {
public:
    static ButtonLedController& getInstance();
    
    void init();
    void run();

private:
    ButtonLedController();
    ButtonLedController(const ButtonLedController&) = delete;
    ButtonLedController& operator=(const ButtonLedController&) = delete;
    
    Logger& logger;
    Rte& rte;
    
    // 按钮序列：false,false,true,true,true,false,false,true,false,false
    static constexpr bool BUTTON_SEQUENCE[] = {false, false, true, true, true, false, false, true, false, false};
    static constexpr size_t SEQUENCE_LENGTH = sizeof(BUTTON_SEQUENCE) / sizeof(BUTTON_SEQUENCE[0]);
    
    size_t sequenceIndex;
    size_t cycleCount;
    static constexpr size_t MAX_CYCLES = 10;
    
    void simulateButtonPress();
    void processButtonState(bool buttonState);
};

#endif // BUTTON_LED_CONTROLLER_H