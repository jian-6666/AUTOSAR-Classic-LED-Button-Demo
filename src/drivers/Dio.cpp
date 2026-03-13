#include "drivers/Dio.h"

Dio::Dio() : logger(Logger::getInstance()) {
    // 初始化所有引脚状态为false
    for (uint8_t i = 0; i < MAX_PINS; ++i) {
        states[i] = false;
    }
}

Dio& Dio::getInstance() {
    static Dio instance;
    return instance;
}

void Dio::init() {
    logger.info("Dio", "Initializing Dio Driver");
    logger.info("Dio", "Dio Driver initialized successfully");
}

void Dio::write(uint8_t pin, bool value) {
    if (pin < MAX_PINS) {
        states[pin] = value;
        logger.debug("Dio", "Write pin " + std::to_string(pin) + " = " + (value ? "TRUE" : "FALSE"));
    } else {
        logger.error("Dio", "Invalid pin number: " + std::to_string(pin));
    }
}

bool Dio::read(uint8_t pin) const {
    if (pin < MAX_PINS) {
        bool value = states[pin];
        logger.debug("Dio", "Read pin " + std::to_string(pin) + " = " + (value ? "TRUE" : "FALSE"));
        return value;
    } else {
        logger.error("Dio", "Invalid pin number: " + std::to_string(pin));
        return false;
    }
}

void Dio::toggle(uint8_t pin) {
    if (pin < MAX_PINS) {
        states[pin] = !states[pin];
        logger.debug("Dio", "Toggle pin " + std::to_string(pin) + " to " + (states[pin] ? "TRUE" : "FALSE"));
    } else {
        logger.error("Dio", "Invalid pin number: " + std::to_string(pin));
    }
}

bool Dio::getState(uint8_t pin) const {
    if (pin < MAX_PINS) {
        return states[pin];
    } else {
        logger.error("Dio", "Invalid pin number: " + std::to_string(pin));
        return false;
    }
}