#include "drivers/Port.h"

Port::Port() : logger(Logger::getInstance()) {
    // 初始化所有引脚为默认状态
    for (uint8_t i = 0; i < MAX_PINS; ++i) {
        directions[i] = Direction::INPUT;
        modes[i] = Mode::GPIO;
    }
}

Port& Port::getInstance() {
    static Port instance;
    return instance;
}

void Port::init() {
    logger.info("Port", "Initializing Port Driver");
    logger.info("Port", "Port Driver initialized successfully");
}

void Port::setDirection(uint8_t pin, Direction direction) {
    if (pin < MAX_PINS) {
        directions[pin] = direction;
        logger.debug("Port", "Set pin " + std::to_string(pin) + " direction to " + (direction == Direction::INPUT ? "INPUT" : "OUTPUT"));
    } else {
        logger.error("Port", "Invalid pin number: " + std::to_string(pin));
    }
}

void Port::setMode(uint8_t pin, Mode mode) {
    if (pin < MAX_PINS) {
        modes[pin] = mode;
        std::string modeStr;
        switch (mode) {
            case Mode::GPIO: modeStr = "GPIO";
                break;
            case Mode::ALTERNATE: modeStr = "ALTERNATE";
                break;
            case Mode::ANALOG: modeStr = "ANALOG";
                break;
        }
        logger.debug("Port", "Set pin " + std::to_string(pin) + " mode to " + modeStr);
    } else {
        logger.error("Port", "Invalid pin number: " + std::to_string(pin));
    }
}

Port::Direction Port::getDirection(uint8_t pin) const {
    if (pin < MAX_PINS) {
        return directions[pin];
    } else {
        logger.error("Port", "Invalid pin number: " + std::to_string(pin));
        return Direction::INPUT;
    }
}

Port::Mode Port::getMode(uint8_t pin) const {
    if (pin < MAX_PINS) {
        return modes[pin];
    } else {
        logger.error("Port", "Invalid pin number: " + std::to_string(pin));
        return Mode::GPIO;
    }
}