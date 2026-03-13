#include "rte/Rte.h"

Rte::Rte() : 
    logger(Logger::getInstance()),
    ioHwAb(IoHwAb::getInstance()) {
}

Rte& Rte::getInstance() {
    static Rte instance;
    return instance;
}

void Rte::init() {
    logger.info("RTE", "Initializing RTE");
    logger.info("RTE", "RTE initialized successfully");
}

bool Rte::Rte_Read_ButtonState(bool& state) {
    state = ioHwAb.ReadButton();
    logger.debug("RTE", "Read ButtonState: " + std::to_string(state));
    return true;
}

bool Rte::Rte_Write_LedCommand(bool command) {
    ioHwAb.WriteLed(command);
    logger.debug("RTE", "Write LedCommand: " + std::to_string(command));
    return true;
}