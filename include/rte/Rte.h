#ifndef RTE_H
#define RTE_H

#include "common/Logger.h"
#include "iohwab/IoHwAb.h"

class Rte {
public:
    static Rte& getInstance();
    
    void init();
    bool Rte_Read_ButtonState(bool& state);
    bool Rte_Write_LedCommand(bool command);

private:
    Rte();
    Rte(const Rte&) = delete;
    Rte& operator=(const Rte&) = delete;
    
    Logger& logger;
    IoHwAb& ioHwAb;
};

#endif // RTE_H