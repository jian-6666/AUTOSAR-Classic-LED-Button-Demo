#ifndef PORT_H
#define PORT_H

#include <cstdint>
#include "common/Logger.h"

class Port {
public:
    enum class Direction {
        INPUT,
        OUTPUT
    };

    enum class Mode {
        GPIO,
        ALTERNATE,
        ANALOG
    };

    static Port& getInstance();
    
    void init();
    void setDirection(uint8_t pin, Direction direction);
    void setMode(uint8_t pin, Mode mode);
    Direction getDirection(uint8_t pin) const;
    Mode getMode(uint8_t pin) const;

private:
    Port();
    Port(const Port&) = delete;
    Port& operator=(const Port&) = delete;
    
    static constexpr uint8_t MAX_PINS = 16;
    Direction directions[MAX_PINS];
    Mode modes[MAX_PINS];
    Logger& logger;
};

#endif // PORT_H