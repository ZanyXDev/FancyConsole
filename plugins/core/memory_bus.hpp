#pragma once

#include <cstdint>

namespace console {

class MemoryBus {
public:
    virtual ~MemoryBus() = default;
    virtual uint8_t read(uint16_t addr) = 0;
    virtual void    write(uint16_t addr, uint8_t value) = 0;
};

} // namespace console
