#ifndef DIO_H
#define DIO_H

#include <cstdint>
#include "common/Logger.h"

class Dio {
public:
    static Dio& getInstance();
    
    void init();
    void write(uint8_t pin, bool value);
    bool read(uint8_t pin) const;
    void toggle(uint8_t pin);
    bool getState(uint8_t pin) const;

private:
    Dio();
    Dio(const Dio&) = delete;
    Dio& operator=(const Dio&) = delete;
    
    static constexpr uint8_t MAX_PINS = 16;
    bool states[MAX_PINS];
    Logger& logger;
};

#endif // DIO_H