#ifndef IOHWAB_H
#define IOHWAB_H

#include "common/Logger.h"
#include "drivers/Port.h"
#include "drivers/Dio.h"

class IoHwAb {
public:
    static IoHwAb& getInstance();
    
    void init();
    bool ReadButton();
    void WriteLed(bool value);

private:
    IoHwAb();
    IoHwAb(const IoHwAb&) = delete;
    IoHwAb& operator=(const IoHwAb&) = delete;
    
    static constexpr uint8_t BUTTON_PIN = 0;
    static constexpr uint8_t LED_PIN = 1;
    
    Logger& logger;
    Port& port;
    Dio& dio;
};

#endif // IOHWAB_H